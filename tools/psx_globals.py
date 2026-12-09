#!/usr/bin/env python3
"""Name DC game globals after the PSX decomp's (soul-re) -> config/symbols.txt.

    psx_globals.py [--psx ../soul-re] [--out config/symbols.txt]

Every matched function pair (config/psx_match.csv, not outliers) gives two sets of globals:
  PSX  the data addresses the MIPS code forms (lui/addiu, lui + load/store offset, $gp-relative), each
       resolved to (variable, offset) with the PSX ELF's symbol table and sizes
  DC   the literal-pool words of the SH function that point into game data (.rodata .. COMMON)
A DC address is named after the (variable, offset) that appears in the PSX twin of most of the functions
using it. With offset != 0 the DC word is &var + offset (SH loads can only reach 60 bytes past a register,
so GCC folds larger field offsets into the constant), which also places var itself: DC address - offset.
Struct layouts are the PSX ones (gameTrackerX is 0x270 on both), so the PSX size is kept.

Accepted when the name is the best candidate in at least 2/3 of the functions that use the address, and
either several functions agree or the single function's PSX twin leaves no other candidate. A name that
would land on two different DC addresses is dropped.

Existing entries in --out that are not marked `psx` (hand-written names) are kept and win.
"""
import argparse
import bisect
import collections
import csv
import glob
import os
import re
import struct
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import gen_asm  # noqa: E402
from elfobj import ElfObject  # noqa: E402
from symbols_file import read_symbols, write_symbols  # noqa: E402

PSX_GP = 0x800D7598
VRAM = 0x8C010000
DC_DATA = (0x8C139AF0, 0x8C2BB770)  # game .rodata .. end of COMMON (_end)
LOADS_STORES = set(range(0x20, 0x2F)) | {0x31, 0x32, 0x39, 0x3A}  # lb..sw, lwc1/lwc2, swc1/swc2
AUTO_NAME = re.compile(r"^(D_|jtbl_|jpt_|L[0-9A-F]{8}|\.|__)")
PSX_STRINGS = {}  # PSX address of an unnamed datum -> its bytes as a C string (None if not printable)


def c_string(buf, off):
    """The NUL-terminated printable string at buf[off:], or None."""
    end = buf.find(b"\0", off)
    if end <= off or end - off > 512:
        return None
    s = buf[off:end]
    return s if all(32 <= c < 127 or c in (9, 10, 13) for c in s) else None


def psx_data_symbols(elf):
    """Sorted [(addr, size, name)] of the data variables in a linked PSX ELF (named ones and splat's D_)."""
    funcs = {v for n, v, z, i, s in elf.symbols if i & 0xF == 2}
    out = []
    for name, val, size, info, shn in elf.symbols:
        if not name or info & 0xF in (2, 3, 4) or not 0 < shn < len(elf.sections) or val in funcs:
            continue
        if elf.sections[shn].flags & 0x4:  # executable section: labels, not data
            continue
        out.append((val, size, name, elf.sections[shn].type == 8))  # 8 = SHT_NOBITS
    out.sort()
    # A sizeless symbol in .bss runs to the next symbol. Elsewhere it covers only its own address: stretching
    # it would swallow the string literals after it, which must stay separate (anonymous) candidates.
    fixed = []
    for i, (a, size, name, bss) in enumerate(out):
        if not size:
            nxt = next((b for b, *_ in out[i + 1:] if b > a), a + 4) if bss else a + 1
            size = nxt - a
        fixed.append((a, size, name))
    return fixed


def psx_refs(root):
    """{psx function name: set((variable, offset))} for every PSX ELF in soul-re/build."""
    refs = {}
    for path in sorted(glob.glob(os.path.join(root, "build", "*.elf"))):
        elf = ElfObject(path, open(path, "rb").read())
        data = psx_data_symbols(elf)
        if os.path.basename(path) != "KAIN2.elf":  # overlays also reach the main executable's data
            main = os.path.join(root, "build", "KAIN2.elf")
            data = sorted(data + psx_data_symbols(ElfObject(main, open(main, "rb").read())))
        starts = [d[0] for d in data]

        def var_at(addr):
            i = bisect.bisect_right(starts, addr) - 1
            if i >= 0:
                a, size, name = data[i]
                if a <= addr < a + size:
                    return name, addr - a
            return None

        for name, val, size, info, shn in elf.symbols:
            if info & 0xF != 2 or not size or not 0 < shn < len(elf.sections):
                continue
            sec = elf.sections[shn]
            if not sec.data or not sec.addr <= val < sec.addr + len(sec.data):
                continue
            off = val - sec.addr
            regs = {28: PSX_GP}
            found = set()
            for i in range(off, min(off + size, len(sec.data)) - 3, 4):
                (w,) = struct.unpack_from("<I", sec.data, i)
                op, rs, rt, imm = w >> 26, (w >> 21) & 31, (w >> 16) & 31, w & 0xFFFF
                simm = imm - 0x10000 if imm & 0x8000 else imm
                addr = None
                if op == 0xF:  # lui
                    regs[rt] = (imm << 16) & 0xFFFFFFFF
                    continue
                if op == 9 and rs in regs:  # addiu
                    addr = (regs[rs] + simm) & 0xFFFFFFFF
                    regs[rt] = addr
                elif op == 0xD and rs in regs:  # ori
                    addr = regs[rs] | imm
                    regs[rt] = addr
                elif op in LOADS_STORES and rs in regs:
                    addr = (regs[rs] + simm) & 0xFFFFFFFF
                    if op < 0x28 and rt != 28:
                        regs.pop(rt, None)  # loaded value replaces the register
                elif op == 0 and (w & 0x3F) in (0x21, 0x25) and rs == 0 and ((w >> 16) & 31) in regs:
                    rd = (w >> 11) & 31  # move rd, rt
                    regs[rd] = regs[(w >> 16) & 31]
                    continue
                elif rt in regs and rt not in (0, 28) and op not in LOADS_STORES:
                    regs.pop(rt, None)
                if addr is not None:
                    v = var_at(addr)
                    if v:
                        found.add(v)
                    else:
                        for s in elf.sections:
                            if s.addr and s.flags & 2 and s.data and s.addr <= addr < s.addr + len(s.data):
                                found.add(("?", addr))  # data without a symbol (string literals...)
                                PSX_STRINGS.setdefault(addr, c_string(s.data, addr - s.addr))
                                break
            refs.setdefault(name, set()).update(found)
    return refs


def dc_string(rom, addr):
    """The printable C string at a DC address, or None."""
    return c_string(rom, addr - VRAM) if VRAM <= addr < VRAM + len(rom) else None


def dc_refs(rom):
    """{dc function address: set(data addresses its literal pool holds)}."""
    funcs = gen_asm.read_functions("config/functions.csv")
    out = {}
    for i, (a, _fl, _nm) in enumerate(funcs):
        end = funcs[i + 1][0] if i + 1 < len(funcs) else gen_asm.GAME_TEXT[1]
        vals = set()
        for pc in range(a, end, 2):
            (op,) = struct.unpack_from("<H", rom, pc - VRAM)
            if op & 0xF000 == 0xD000:  # mov.l @(disp,PC),Rn
                ea = ((pc + 4) & ~3) + (op & 0xFF) * 4
                if a <= ea < end:
                    (v,) = struct.unpack_from("<I", rom, ea - VRAM)
                    if DC_DATA[0] <= v < DC_DATA[1]:
                        vals.add(v)
        out[a] = vals
    return out


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--psx", default=os.path.join("..", "soul-re"))
    ap.add_argument("--out", default="config/symbols.txt")
    ap.add_argument("--rom", default="rom/1ST_READ.BIN")
    a = ap.parse_args()
    rom = open(a.rom, "rb").read()

    psx = psx_refs(a.psx)
    sizes = {}
    for path in glob.glob(os.path.join(a.psx, "build", "*.elf")):
        for addr, size, name in psx_data_symbols(ElfObject(path, open(path, "rb").read())):
            sizes.setdefault(name, size)
    twins = {}
    for r in csv.DictReader(open("config/psx_match.csv")):
        if r["psx_name"] and r["outlier"] == "0":
            twins[int(r["dc_addr"], 16)] = r["psx_name"]
    dc = dc_refs(rom)

    # 1. which variable: DC address -> Counter(name) over the twins of the functions using it
    votes, users = collections.defaultdict(collections.Counter), collections.Counter()
    uses = collections.defaultdict(list)  # DC address -> [PSX twin's {name: set(offsets)}]
    for fa, addrs in dc.items():
        cands = psx.get(twins.get(fa), set())
        if not cands:
            continue
        offs = collections.defaultdict(set)
        for name, off in cands:
            offs[name if name != "?" else f"?{off:08X}"].add(0 if name == "?" else off)
        for addr in addrs:
            users[addr] += 1
            uses[addr].append(offs)
            for name in offs:
                votes[addr][name] += 1
    named = {}  # DC address -> variable
    for addr, cnt in votes.items():
        n = users[addr]
        (best, k), *rest = cnt.most_common(2)
        second = rest[0][1] if rest else 0
        if best.startswith("?") or AUTO_NAME.match(best) or k * 3 < n * 2 or k == second:
            continue
        if n == 1 and len(cnt) > 1:
            continue  # one function with several candidate variables: ambiguous
        named[addr] = best

    # 2. where the variable starts: a DC word is &var + one of the offsets its PSX twin uses, so every use
    # suggests bases (addr - off); the base most uses agree on wins
    # SH loads reach at most 60 bytes past a register (mov.l @(disp,Rn)), so to access var.field at offset o
    # GCC loads &var + K with o - 60 <= K <= o, and reuses that constant for nearby fields (gameTrackerX:
    # 8C1D601C serves fields 0x0-0x3C, 8C1D605C fields 0x40-..). Each use therefore bounds the base to
    # [addr - o, addr - o + 60] (and base <= addr); the 4-aligned base inside most windows wins.
    placed = {}  # name -> Counter(base)
    for addr, name in named.items():
        c = placed.setdefault(name, collections.Counter())
        for offs in uses[addr]:
            window = set()
            for off in offs.get(name, ()):
                lo = max(addr - off, DC_DATA[0])
                window.update(b for b in range((lo + 3) & ~3, min(addr - off + 60, addr) + 1, 4))
            for b in window:
                c[b] += 1
    for name, c in list(placed.items()):
        if not c:
            continue
        (base, k), *rest = c.most_common(2)
        if rest and rest[0][1] == k:
            placed[name] = collections.Counter()  # tie: unknown
            continue
        size = max(sizes.get(name, 0), 1)
        mine = [a for a, n in named.items() if n == name]
        inside = sum(1 for a in mine if base <= a < base + size)
        if inside * 2 <= len(mine):
            placed[name] = collections.Counter()  # most uses fall outside the variable: wrong base
            continue
        # (the few outside are addresses misattributed by the vote; they stay D_<addr>)
        placed[name] = collections.Counter({base: k})

    # 3. elimination: cross off what is known on both sides of every pair. A function left with one unknown DC
    # address and one unknown PSX variable pairs them; repeat until nothing new is found.
    known = {n: next(iter(c)) for n, c in placed.items() if len(c) == 1}

    def known_at(addr):
        for n, b in known.items():
            if b <= addr < b + max(sizes.get(n, 0), 1):
                return n
        return None

    rounds = 0
    while True:
        rounds += 1
        votes2 = collections.defaultdict(collections.Counter)
        for fa, addrs in dc.items():
            cands = psx.get(twins.get(fa), set())
            if not cands:
                continue
            # string literals pair up by content on both sides and are crossed off
            psx_strs = {PSX_STRINGS.get(o) for n, o in cands if n == "?"} - {None}
            dc_left = [x for x in addrs if known_at(x) is None and dc_string(rom, x) not in psx_strs]
            dc_strs = {dc_string(rom, x) for x in addrs} - {None}
            psx_left = collections.defaultdict(set)
            for n, o in cands:
                if n == "?" and PSX_STRINGS.get(o) in dc_strs:
                    continue
                if n == "?" or n not in known:
                    psx_left[n if n != "?" else f"?{o:08X}"].add(0 if n == "?" else o)
            # one unknown variable left: every unknown DC constant points into it (&var + K for its fields)
            if not dc_left or len(psx_left) != 1:
                continue
            (n, offs), = psx_left.items()
            if n.startswith("?") or AUTO_NAME.match(n):
                continue
            for x in dc_left:
                window = set()
                for off in offs:
                    lo = max(x - off, DC_DATA[0])
                    window.update(range((lo + 3) & ~3, min(x - off + 60, x) + 1, 4))
                for b in window:
                    votes2[n][b] += 1
        found = 0
        for n, c in votes2.items():
            (base, k), *rest = c.most_common(2)
            if rest and rest[0][1] == k:
                continue
            size = max(sizes.get(n, 0), 1)
            if any(b < base + size and base < b + max(sizes.get(m, 0), 1) for m, b in known.items()):
                continue  # would overlap a variable already placed
            known[n] = base
            placed[n] = collections.Counter({base: k})
            found += 1
        if not found:
            break
    print(f"elimination: {rounds} rounds, {len(known)} variables placed")

    entries = read_symbols(a.out)
    manual = {e["name"] for e in entries if "psx" not in e["tags"]}
    taken = {e["addr"] for e in entries if "psx" not in e["tags"]}
    new = [e for e in entries if "psx" not in e["tags"]]
    added = conflicts = 0
    for name, bases in sorted(placed.items()):
        if name in manual:
            continue
        if len(bases) != 1:
            conflicts += 1
            continue
        base = next(iter(bases))
        if base in taken or not DC_DATA[0] <= base < DC_DATA[1]:
            continue
        taken.add(base)
        new.append({"name": name, "addr": base, "size": sizes.get(name, 0), "tags": ["psx"]})
        added += 1
    write_symbols(a.out, new)
    print(f"{a.out}: {added} globals named from PSX ({conflicts} dropped: their uses disagree on the address), "
          f"{len(manual)} hand-written kept")


if __name__ == "__main__":
    main()
