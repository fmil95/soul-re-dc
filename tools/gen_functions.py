#!/usr/bin/env python3
"""Assign every DC game function to a source file and a name -> config/functions.csv.

Inputs: the ROM and config/psx_match.csv (from tools/psx_match.py).

File boundaries:
  * ld pads between object files with zeros, while gas pads between functions inside one object with
    nops (0x0009). A function start preceded by 0x0000 therefore begins a new object file.
  * Where two different PSX-labelled runs meet with no zero padding (the previous object happened to end
    32-byte aligned), the file is cut at the first function of the second run.
Each resulting file takes the PSX file most of its matched functions came from; files with no PSX match
are DC-only and named dc/unk_<ADDR>.

Function names: PSX name when the function matched a PSX function of the file it was assigned to,
otherwise func_<ADDR>.

Function starts the pointer scan cannot see (never called or referenced: dead code the source still has) are
found by following the code: after a function's last `rts` and its delay slot, skip the literal pool and the
nop padding; a 32-byte aligned instruction there that no earlier branch or jump table reaches is a new function.

Usage: gen_functions.py [--rom rom/1ST_READ.BIN] [--match config/psx_match.csv] [--out config/functions.csv]
The output is meant to be edited by hand afterwards (renames, re-splits); re-running overwrites it.

       gen_functions.py --add-missing     add the unreferenced functions to the existing config/functions.csv
                                          (each joins the file of the function it was hidden in, as func_<ADDR>)
"""
import argparse
import collections
import csv
import os
import struct
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import sh4  # noqa: E402

VRAM = 0x8C010000
GAME_TEXT = (0x8C05AC20, 0x8C12A9E0)


def _table_targets(hw, rom, lo, hi):
    """Targets of the braf jump tables (mova T,r0 ; mov.[bw] @(r0,rX),rN [; extu] ; braf rN) in [lo, hi)."""
    out = set()
    for pc in range(lo, hi, 2):
        if hw(pc) & 0xF0FF != 0x0023:
            continue
        for b in range(pc - 2, max(lo, pc - 48) - 2, -2):
            i = sh4.decode(hw(b), b)
            if i is None or i.kind in ("branch", "jump") or i.delay:
                break
            if i.kind != "mova":
                continue
            ops = [hw(x) for x in range(b, pc, 2)]
            size = 2 if any(o & 0xF00F == 0x000D for o in ops) else 1
            unsigned = any(o & 0xF00F == 0x600C for o in ops)
            for k in range(256):
                ea = i.target + k * size
                v = struct.unpack_from("<h" if size == 2 else ("<B" if unsigned else "<b"), rom, ea - VRAM)[0]
                d = pc + 4 + v
                if d & 1 or not lo <= d < hi + 0x4000:
                    break
                out.add(d)
            break
    return out


def hidden_starts(rom, starts, lo=GAME_TEXT[0], hi=GAME_TEXT[1]):
    """Function starts inside the ranges between `starts` (sorted) that nothing references."""
    def hw(a):
        return struct.unpack_from("<H", rom, a - VRAM)[0]

    found = []
    bounds = sorted(set(starts) | {hi})
    for a, nxt in zip(bounds, bounds[1:]):
        if not lo <= a < hi:
            continue
        fn, pc, data, maxt, last_rts = a, a, set(), a, None
        while pc < nxt:
            if pc not in data:
                i = sh4.decode(hw(pc), pc)
                if i is not None:
                    if i.kind in ("pcrel_l", "mova"):
                        data.update((i.target, i.target + 2))
                    elif i.kind == "pcrel_w":
                        data.add(i.target)
                    elif i.kind == "branch":
                        maxt = max(maxt, i.target)
                    if i.mnem == "rts":
                        last_rts = pc
                if (pc > fn and pc % 32 == 0 and last_rts is not None and last_rts + 4 <= pc and maxt < pc
                        and all(x in data or hw(x) == 0x0009 for x in range(last_rts + 4, pc, 2))
                        and hw(pc) not in (0x0000, 0x0009) and i is not None
                        and not any(t >= pc for t in _table_targets(hw, rom, fn, pc))):
                    found.append(pc)
                    fn, data, maxt, last_rts = pc, set(), pc, None
            pc += 2
    return found


def add_missing(rom, path):
    """Insert hidden functions into an existing functions.csv, keeping everything else as it is."""
    lines = open(path).read().splitlines()
    head = [l for l in lines if l.startswith("#")]
    rows = list(csv.DictReader(l for l in lines if not l.startswith("#")))
    known = sorted(int(r["addr"], 16) for r in rows)
    new = []
    while True:  # a split-off function can hide another one after it
        more = [x for x in hidden_starts(rom, sorted(set(known) | set(new))) if x not in new and x not in known]
        if not more:
            break
        new = sorted(new + more)
    by_addr = {int(r["addr"], 16): r for r in rows}
    for a in new:
        owner = by_addr[max(k for k in known if k < a)]
        by_addr[a] = {"addr": f"{a:08X}", "file": owner["file"], "name": f"func_{a:08X}",
                      "psx_file": owner["psx_file"], "psx_hint": ""}
    cols = ["addr", "file", "name", "psx_file", "psx_hint"]
    with open(path, "w", newline="\n") as f:
        f.write("\n".join(head) + "\n" + ",".join(cols) + "\n")
        for a in sorted(by_addr):
            f.write(",".join(by_addr[a].get(c, "") or "" for c in cols) + "\n")
    print(f"{path}: added {len(new)} unreferenced functions")
    return new


def dc_path(psx_file):
    """Map a PSX source path to its DC location."""
    if psx_file.startswith("Overlays/"):
        name = psx_file.split("/")[-1].upper()
        if name == "MCARDX":
            return "Game/MCARD/MCARDX"
        if name == "CINEMAX":
            return "Game/CINEMA/CINEMAX"
        return f"Game/MONSTER/{name}"  # on DC the monster overlays are linked into MONSTER/, alphabetically
    return psx_file


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--rom", default="rom/1ST_READ.BIN")
    ap.add_argument("--match", default="config/psx_match.csv")
    ap.add_argument("--out", default="config/functions.csv")
    ap.add_argument("--add-missing", action="store_true", help="add unreferenced functions to the existing --out")
    a = ap.parse_args()
    rom = open(a.rom, "rb").read()

    def hw(addr):
        return struct.unpack_from("<H", rom, addr - VRAM)[0]

    if a.add_missing:
        add_missing(rom, a.out)
        return

    rows = {int(r["dc_addr"], 16): r for r in csv.DictReader(open(a.match))}

    # function starts the pointer scan cannot see (never called / referenced)
    starts = set(rows)
    while True:
        more = set(hidden_starts(rom, sorted(starts))) - starts
        if not more:
            break
        starts |= more
    funcs = sorted(starts)
    extra = len(funcs) - len(rows)

    label = {}
    for f in funcs:
        r = rows.get(f)
        label[f] = r["psx_file"] if r and r["psx_file"] and r["outlier"] == "0" else None

    def nearest(i, step):
        while 0 <= i < len(funcs):
            if label[funcs[i]]:
                return label[funcs[i]]
            i += step
        return None

    # 1. cut at zero padding (ld fill between objects)
    cuts = set()
    for i, f in enumerate(funcs[1:], 1):
        if hw(f - 2) == 0x0000:
            before, after = nearest(i - 1, -1), nearest(i, 1)
            if before != after or before is None:
                cuts.add(i)
    segs, cur = [], []
    for i, f in enumerate(funcs):
        if i in cuts and cur:
            segs.append(cur)
            cur = []
        cur.append(f)
    segs.append(cur)

    # 2. split segments where two well-supported PSX files meet without padding
    final = []
    for seg in segs:
        counts = collections.Counter(label[f] for f in seg if label[f])
        strong = {fl for fl, n in counts.items() if n >= 2}
        if len(strong) <= 1:
            final.append(seg)
            continue
        cur, cur_file = [], None
        for f in seg:
            fl = label[f]
            if fl in strong and fl != cur_file:
                if cur_file is not None and cur:
                    final.append(cur)
                    cur = []
                cur_file = fl
            cur.append(f)
        final.append(cur)

    # 3. name files; a PSX file split over several DC objects keeps its name on the best-supported one
    seg_file = []
    for seg in final:
        counts = collections.Counter(label[f] for f in seg if label[f])
        seg_file.append(counts.most_common(1)[0] if counts else (None, 0))
    best = {}
    for i, (fl, n) in enumerate(seg_file):
        if fl and n > best.get(fl, (-1, 0))[1]:
            best[fl] = (i, n)
    names_used = collections.Counter()
    out = []
    for i, seg in enumerate(final):
        fl, n = seg_file[i]
        if fl and best[fl][0] == i:
            path = dc_path(fl)
        elif fl:
            path = f"{dc_path(fl)}_{seg[0]:08X}"
        else:
            path = f"dc/unk_{seg[0]:08X}"
        for f in seg:
            r = rows.get(f)
            name = None
            if r and r["psx_name"] and r["outlier"] == "0" and r["psx_file"] == fl:
                name = r["psx_name"]
            if not name:
                name = f"func_{f:08X}"
            if names_used[name]:
                name = f"{name}_{f:08X}"
            names_used[name] += 1
            psx_hint = r["psx_name"] if r and r["psx_name"] and name.startswith("func_") else ""
            out.append((f, path, name, fl or "", psx_hint))

    with open(a.out, "w", newline="\n") as fh:
        fh.write("# DC game functions in link order. Edit freely: file = src/<file>.c, name = symbol.\n")
        fh.write("# psx_file: PSX file this DC file was matched to. psx_hint: weak/outlier PSX match for func_ names.\n")
        fh.write("addr,file,name,psx_file,psx_hint\n")
        for f, path, name, fl, hint in out:
            fh.write(f"{f:08X},{path},{name},{fl},{hint}\n")

    files = list(dict.fromkeys(p for _, p, *_ in out))
    named = sum(1 for o in out if not o[2].startswith("func_"))
    print(f"{len(funcs)} functions ({extra} found by following the code), {len(files)} files "
          f"({sum(1 for p in files if p.startswith('dc/'))} DC-only), {named} named from PSX -> {a.out}")


if __name__ == "__main__":
    main()
