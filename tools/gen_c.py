#!/usr/bin/env python3
"""Create src/<file>.c for every file in config/functions.csv, with one INCLUDE_ASM per function.

Each C file includes its own header, include/<file>.h. Headers imported from soul-re
(tools/import_psx_headers.py) are used as they are; a minimal header is created for files that have none
(the DC-only files).

Trivial functions get C instead of INCLUDE_ASM, since GCC reproduces them exactly:
  empty      mov.l r14,@-r15 ; mov r15,r14 ; mov.l @r15+,r14 ; rts ; nop       ->  { }
  constant   mov.l r14,@-r15 ; mov #N,r0 ; mov r15,r14 ; mov.l @r15+,r14 ; rts ; nop   ->  { return N; }
The definition uses the function's prototype from include/ when there is one, else void f(void) / int f(void).

Existing C files are never overwritten (they may contain decompiled code). By default the tool only reports
functions from the CSV that a file neither defines nor INCLUDE_ASMs. With --update it edits existing files:
missing functions are inserted in link order (after the function before them), and INCLUDE_ASM lines of
trivial functions are replaced with their C. With --fix-includes, an existing file's `#include "common.h"`
line is replaced with its own header.

Usage: gen_c.py [--functions config/functions.csv] [--src src] [--include include] [--update] [--fix-includes]
"""
import argparse
import collections
import csv
import os
import re
import struct

VRAM = 0x8C010000
GAME_TEXT_END = 0x8C12A9E0
EMPTY = [0x2FE6, 0x6EF3, 0x6EF6, 0x000B, 0x0009]
TYPE_WORDS = {"void", "char", "short", "int", "long", "float", "double", "signed", "unsigned", "const",
              "volatile", "struct", "union", "enum"}


def trivial_body(rom, addr, nxt):
    """('empty', None) / ('const', N) if the function is one GCC reproduces from a one-line body, else None."""
    hw = [struct.unpack_from("<H", rom, a - VRAM)[0] for a in range(addr, nxt, 2)]
    if len(hw) < len(EMPTY):
        return None
    if hw[:5] == EMPTY and all(h in (0x0000, 0x0009) for h in hw[5:]):
        return ("empty", None)
    if (len(hw) >= 6 and hw[0] == 0x2FE6 and hw[1] & 0xFF00 == 0xE000 and hw[2:6] == EMPTY[1:]
            and all(h in (0x0000, 0x0009) for h in hw[6:])):
        v = hw[1] & 0xFF
        return ("const", v - 0x100 if v & 0x80 else v)
    return None


def prototypes(inc_root):
    """name -> (return type, parameter list) for every one-line prototype under include/."""
    rx = re.compile(r"^\s*(?:extern\s+)?([A-Za-z_][\w\s\*]*?[\s\*])([A-Za-z_]\w*)\s*\(([^;{}]*)\)\s*;")
    out = {}
    for root, _, files in os.walk(inc_root):
        for fn in files:
            if fn.endswith(".h"):
                for line in open(os.path.join(root, fn), encoding="latin1"):
                    m = rx.match(line)
                    if m and m.group(1).strip() not in ("return", "typedef"):
                        out.setdefault(m.group(2), (m.group(1).strip(), m.group(3).strip()))
    return out


def _named_params(params):
    """Give unnamed parameters a name (a definition needs one): `Instance *` -> `Instance *arg0`."""
    if params in ("", "void"):
        return "void"
    out = []
    for i, p in enumerate(x.strip() for x in params.split(",")):
        words = re.findall(r"[A-Za-z_]\w*", p)
        tagged = len(words) >= 2 and words[-2] in ("struct", "union", "enum")
        if p == "..." or (words and not p.endswith("*") and len(words) >= 2 and words[-1] not in TYPE_WORDS
                          and not tagged):
            out.append(p)
        else:
            out.append(f"{p}{'' if p.endswith('*') else ' '}arg{i}")
    return ", ".join(out)


def stub(name, kind, value, protos):
    """C definition for a trivial function, or None when its prototype contradicts the body."""
    ret, params = protos.get(name, ("int" if kind == "const" else "void", "void"))
    if kind == "const" and ret == "void":
        return None
    head = f"{ret} {name}({_named_params(params)})"
    body = "" if kind == "empty" else f"    return {value};\n"
    return f"{head}\n{{\n{body}}}\n"


def function_text(fl, name, addr, nxt, rom, protos):
    t = trivial_body(rom, addr, nxt)
    if t:
        c = stub(name, t[0], t[1], protos)
        if c:
            return c
    return f'INCLUDE_ASM("asm/nonmatchings/{fl}", {name});\n'


def _end_of(lines, name):
    """Index of the line after `name`'s INCLUDE_ASM or C definition in `lines`, or None."""
    inc = re.compile(r"^INCLUDE_ASM\([^,]*,\s*%s\s*\);" % re.escape(name))
    dfn = re.compile(r"^[A-Za-z_].*\b%s\s*\([^;]*$" % re.escape(name))
    for i, l in enumerate(lines):
        if inc.match(l):
            return i + 1
        if dfn.match(l):
            for j in range(i + 1, len(lines)):
                if lines[j].startswith("}"):
                    return j + 1
    return None


def update_file(path, fl, funcs, rom, protos, starts):
    """Insert missing functions in link order and turn trivial INCLUDE_ASMs into C. Returns (added, stubbed)."""
    lines = open(path).read().split("\n")
    added = stubbed = 0
    for k, (addr, name) in enumerate(funcs):
        nxt = starts.get(addr, GAME_TEXT_END)
        text = function_text(fl, name, addr, nxt, rom, protos)
        inc = re.compile(r"^INCLUDE_ASM\([^,]*,\s*%s\s*\);\s*$" % re.escape(name))
        hit = [i for i, l in enumerate(lines) if inc.match(l)]
        if hit:
            if not text.startswith("INCLUDE_ASM"):
                i = hit[0]
                before = [""] if i > 0 and lines[i - 1].strip() else []
                after = [""] if i + 1 < len(lines) and lines[i + 1].strip() else []
                lines[i:i + 1] = before + text.rstrip("\n").split("\n") + after
                stubbed += 1
            continue
        if re.search(r"\b%s\b" % re.escape(name), "\n".join(lines)):
            continue  # already decompiled (or referenced some other way)
        at = None
        for prev_addr, prev in reversed(funcs[:k]):
            at = _end_of(lines, prev)
            if at is not None:
                break
        if at is None:
            at = len(lines) - 1 if lines and lines[-1] == "" else len(lines)
        new = text.rstrip("\n").split("\n")
        if not text.startswith("INCLUDE_ASM"):
            new = ([""] if at > 0 and lines[at - 1].strip() else []) + new + [""]
        elif at > 0 and lines[at - 1].startswith("}"):
            new = [""] + new
        lines[at:at] = new
        added += 1
    text = "\n".join(lines)
    text = re.sub(r"\n{3,}", "\n\n", text)
    if text != open(path).read():
        with open(path, "w", newline="\n") as f:
            f.write(text)
    return added, stubbed


def header_guard(fl):
    return "_" + re.sub(r"[^A-Za-z0-9]", "_", fl).upper() + "_H_"


def ensure_header(inc_root, fl):
    path = os.path.join(inc_root, fl + ".h")
    if os.path.exists(path):
        return False
    os.makedirs(os.path.dirname(path), exist_ok=True)
    g = header_guard(fl)
    with open(path, "w", newline="\n") as f:
        f.write(f"#ifndef {g}\n#define {g}\n\n#include \"common.h\"\n\n#endif\n")
    return True


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--functions", default="config/functions.csv")
    ap.add_argument("--src", default="src")
    ap.add_argument("--include", default="include")
    ap.add_argument("--fix-includes", action="store_true")
    ap.add_argument("--update", action="store_true", help="add missing functions / trivial stubs to existing files")
    ap.add_argument("--rom", default="rom/1ST_READ.BIN")
    a = ap.parse_args()
    rom = open(a.rom, "rb").read()
    protos = prototypes(a.include)

    by_file = collections.OrderedDict()
    psx = {}
    with open(a.functions) as f:
        for r in csv.DictReader(l for l in f if not l.startswith("#")):
            by_file.setdefault(r["file"], []).append((int(r["addr"], 16), r["name"]))
            psx.setdefault(r["file"], r["psx_file"])

    order = sorted(addr for fs in by_file.values() for addr, _ in fs)
    starts = dict(zip(order, order[1:]))  # addr -> next function's addr
    created = headers = fixed = added = stubbed = 0
    for fl, funcs in by_file.items():
        headers += ensure_header(a.include, fl)
        own = f'#include "{fl}.h"'
        path = os.path.join(a.src, fl + ".c")
        if os.path.exists(path):
            text = open(path).read()
            if a.fix_includes and '#include "common.h"' in text:
                text = text.replace('#include "common.h"', own, 1)
                with open(path, "w", newline="\n") as f:
                    f.write(text)
                fixed += 1
            if a.update:
                n_add, n_stub = update_file(path, fl, funcs, rom, protos, starts)
                added += n_add
                stubbed += n_stub
                continue
            missing = [n for _, n in funcs if not re.search(r"\b%s\b" % re.escape(n), text)]
            if missing:
                print(f"{path}: not referenced: {', '.join(missing)}")
            continue
        os.makedirs(os.path.dirname(path), exist_ok=True)
        lo = funcs[0][0]
        origin = f"PSX: src/{psx[fl]}.c" if psx[fl] else "DC-only (no PSX counterpart found)"
        lines = [f"/* DC {lo:08X}, {len(funcs)} functions. {origin} */", own, ""]
        body = [function_text(fl, n, ad, starts.get(ad, GAME_TEXT_END), rom, protos) for ad, n in funcs]
        for t in body:
            if not t.startswith("INCLUDE_ASM") and lines[-1] != "":
                lines.append("")
            lines += t.rstrip("\n").split("\n")
            if not t.startswith("INCLUDE_ASM"):
                lines.append("")
        stubbed += sum(1 for t in body if not t.startswith("INCLUDE_ASM"))
        with open(path, "w", newline="\n") as f:
            f.write("\n".join(lines) + "\n")
        created += 1
    print(f"{created} C files created, {headers} headers created, {fixed} C files switched to their own header, "
          f"{added} functions added, {stubbed} trivial functions written as C")


if __name__ == "__main__":
    main()
