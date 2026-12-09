#!/usr/bin/env python3
"""Split the ROM according to config/<name>.toml.

Writes:
  build/bin/<segment>.o        ELF object wrapping the raw bytes of every `bin` segment
                               (`bss` segments get a NOLOAD output section and no object)
  asm/nonmatchings/...         one .s per function of every `functions` segment (tools/gen_asm.py)
  build/<name>.ld              linker script placing every segment at its address
  build/<name>.objs            list of object files the link needs (one per line)
  build/expected/<file>.s      .include list of a game file's original asm (asm-differ target, `make expected`)

Usage: split.py config/1st_read.toml
"""
import hashlib
import os
import subprocess
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import bin2elf  # noqa: E402
import gen_asm  # noqa: E402

try:
    import tomllib
except ImportError:  # Python < 3.11
    sys.exit("split.py needs Python 3.11+ (tomllib)")


def disassembly_listing(rom, vram, start, stop, name):
    """SDK objdump listing of a code range (cached in build/), used for asm comments. None if unavailable."""
    listing = f"build/{name}.dis"
    if os.path.exists(listing):
        return listing
    raw = f"build/{name}_raw.o"
    with open(raw, "wb") as f:
        f.write(bin2elf.build(rom[start - vram:stop - vram], ".text", f"__seg_{name}", 32))
    try:
        out = subprocess.run(["bash", "tools/dctool.sh", "objdump", "-d", raw], capture_output=True, check=True).stdout
    except (OSError, subprocess.CalledProcessError) as e:
        print(f"warning: objdump failed ({e}); asm will have no disassembly comments")
        return None
    with open(listing, "wb") as f:
        f.write(out)
    return listing


def lib_symbols(rom, katana, taken):
    """Names for SDK library functions and data (unique names only, never clashing with game functions).

    config/sdk_symbols.csv (tools/gen_sdk_symbols.py: every global of the CRI/Katana/GNU objects located in the
    binary) wins over the older .text-only scan in psx_match.dc_lib_names."""
    try:
        import psx_match
        found = psx_match.dc_lib_names(rom, katana)
    except Exception as e:  # noqa: BLE001 - names are cosmetic
        print(f"warning: no SDK library names ({e})")
        found = {}
    import gen_sdk_symbols
    for addr, nm, row in gen_sdk_symbols.read():
        if row["bind"] == "global":
            found[addr] = nm
    by_name = {}
    for addr, nm in found.items():
        by_name.setdefault(nm, set()).add(addr)
    return {next(iter(a)): nm for nm, a in by_name.items() if len(a) == 1 and nm not in taken and nm.isidentifier()}


def split_functions(rom, vram, start, stop, seg, cfg):
    """Generate asm for a `functions` segment; returns (ordered file list, {symbol: address})."""
    funcs = gen_asm.read_functions(seg["functions"])
    if funcs[0][0] != start or not all(start <= a < stop for a, _, _ in funcs):
        sys.exit(f"{seg['functions']}: functions must start at {start:#x} and stay below {stop:#x}")
    listing = disassembly_listing(rom, vram, start, stop, seg["name"])
    libs = lib_symbols(rom, cfg["binary"].get("katana", "KATANA"), {n for _, _, n in funcs})
    # Game data names (config/symbols.txt: hand-written, and imported from PSX by tools/psx_globals.py).
    # A name that is already a function or SDK symbol would be defined twice, so it is skipped.
    from symbols_file import read_symbols
    taken = {n for _, _, n in funcs} | set(libs.values())
    data_names = []
    for e in read_symbols("config/symbols.txt"):
        if e["name"] in taken:
            print(f"warning: config/symbols.txt: {e['name']} is already a function or SDK symbol; skipped")
            continue
        data_names.append((e["addr"], e["size"], e["name"]))
    files, data_syms, written = gen_asm.generate(rom, seg["functions"], listing=listing, lib_names=libs,
                                                 data_names=data_names)
    # Every name is defined for the linker, also those no asm references yet (C code may use them).
    for addr, _size, nm in data_names:
        data_syms["_" + nm] = addr
    # Target objects for asm-differ (expected/build/src/<file>.o, `make expected`): the original asm of every
    # function of the file, whatever the C currently contains.
    by_file = {}
    for _, fl, nm in funcs:
        by_file.setdefault(fl, []).append(nm)
    for fl, names in by_file.items():
        path = f"build/expected/{fl}.s"
        text = "".join(f'\t.include "asm/nonmatchings/{fl}/{nm}.s"\n' for nm in names)
        os.makedirs(os.path.dirname(path), exist_ok=True)
        if not os.path.exists(path) or open(path).read() != text:
            with open(path, "w", newline="\n") as f:
                f.write(text)
    for addr, nm in libs.items():
        data_syms["_" + nm] = addr
    print(f"{seg['name']}: {len(funcs)} functions in {len(files)} files, {written} asm files updated")
    return files, data_syms


def main():
    cfg_path = sys.argv[1]
    with open(cfg_path, "rb") as f:
        cfg = tomllib.load(f)
    b = cfg["binary"]
    rom = open(b["rom"], "rb").read()
    if len(rom) != b["size"] or hashlib.sha1(rom).hexdigest() != b["sha1"]:
        sys.exit(f"{b['rom']}: size/sha1 mismatch - wrong or modified ROM")

    vram, end = b["vram"], b["vram"] + b["size"]
    segs = cfg["segment"]
    if segs[0]["start"] != vram:
        sys.exit("first segment must start at binary vram")
    os.makedirs("build/bin", exist_ok=True)

    ld = [
        "/* generated by tools/split.py - do not edit */",
        'OUTPUT_FORMAT("elf32-shl")',
        "OUTPUT_ARCH(sh)",
        "SECTIONS",
        "{",
    ]
    objs = []
    symbols = {}
    for i, s in enumerate(segs):
        start = s["start"]
        stop = segs[i + 1]["start"] if i + 1 < len(segs) else end
        if not (vram <= start < stop <= end):
            sys.exit(f"segment {s['name']}: bad range {start:#x}-{stop:#x}")
        kind = s["kind"]
        if kind == "bin":
            obj = f"build/bin/{s['name']}.o"
            # Alignment 1: every segment has an explicit address, and library sections may start anywhere
            # (SHC packs CSG/DSG at 2- or 1-byte boundaries); any larger alignment would make ld pad.
            blob = bin2elf.build(rom[start - vram:stop - vram], s.get("section", ".data"), f"__seg_{s['name']}", 1)
            if not os.path.exists(obj) or open(obj, "rb").read() != blob:
                with open(obj, "wb") as f:
                    f.write(blob)
        elif kind == "bss":
            # No contents: reserve the range. objcopy -O binary zero-fills it, since .stack follows.
            ld.append(f"  .seg_{s['name']} 0x{start:08X} (NOLOAD) : {{ . = . + 0x{stop - start:X}; }}")
            continue
        elif kind == "asm":
            obj = f"build/asm/{s['name']}.o"
        elif kind == "c":
            obj = f"build/src/{s['name']}.o"
        elif kind == "functions":
            files, data_syms = split_functions(rom, vram, start, stop, s, cfg)
            symbols.update(data_syms)
            fobjs = [f"build/src/{fl}.o" for fl in files]
            objs += fobjs
            ld.append(f"  .seg_{s['name']} 0x{start:08X} : AT(0x{start:08X})")
            ld.append("  {")
            ld += [f"    {o}(.text)" for o in fobjs]
            ld.append("  }")
            continue
        else:
            sys.exit(f"segment {s['name']}: unknown kind {kind}")
        objs.append(obj)
        sec = s.get("section", ".text")
        ld.append(f"  .seg_{s['name']} 0x{start:08X} : AT(0x{start:08X})")
        secs = [sec] + [x for x in (".text", ".rodata", ".data") if x != sec]
        ld.append("  { " + " ".join(f"{obj}({x})" for x in secs) + " }")
    ld += ["  /DISCARD/ : { *(.comment) }", "}"]
    ld[3:3] = [f"{sym} = 0x{v:08X};" for sym, v in sorted(symbols.items(), key=lambda x: x[1])]
    name = b["name"].lower()
    with open(f"build/{name}.ld", "w", newline="\n") as f:
        f.write("\n".join(ld) + "\n")
    with open(f"build/{name}.objs", "w", newline="\n") as f:
        f.write("\n".join(objs) + "\n")
    print(f"split {len(segs)} segments -> build/{name}.ld")


if __name__ == "__main__":
    main()
