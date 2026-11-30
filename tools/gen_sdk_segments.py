#!/usr/bin/env python3
"""Split the SDK parts of the segment map into one segment per library run.

    gen_sdk_segments.py config/1st_read.toml          rewrite the config in place

Within each section the original linker laid objects out in link order, so code from different libraries is
interleaved (CRI's MW, Sofdec and ADX alternate with Sega's sound driver in PSG, for example). Using
config/lib_objects.txt (tools/libplace.py), every `bin`/`bss` segment that holds library sections is replaced
by consecutive segments, one per run of objects from the same archive, each tagged with:

    vendor   "cri" (CRI Middleware: Sofdec, ADX, MW, LSC), "katana" (Sega: Shinobi, Kamui2, sound driver,
             Audio64, startup, Hitachi SHC runtime), "gnu" (newlib libc/libm, libgcc) or "game"
    library  the archive (or object, for the startup objects)

Bytes no library object claims stay with the run before them when they are alignment padding (< 32 bytes);
larger ones become their own `unknown` segment. Segments marked `game = true` (game .rodata/.data/.bss) keep
their own name for the part that is not library data.

The generated segments sit between `# >>> gen_sdk_segments ...` / `# <<< gen_sdk_segments` markers that
record the original segment, so running the tool again regenerates them (after re-running libplace, say).
"""
import os
import re
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import libplace  # noqa: E402

try:
    import tomllib
except ImportError:
    sys.exit("gen_sdk_segments.py needs Python 3.11+")

# archive (or loose object) -> (vendor, short library name)
LIBRARIES = {
    "libsofdecfx.a": ("cri", "sofdec"),
    "libsofdec.a": ("cri", "sofdec"),
    "libsg_mw2k2.a": ("cri", "mw"),
    "libsg_mw2.a": ("cri", "mw"),
    "libsg_mw.a": ("cri", "mw"),
    "libcri_adxn.a": ("cri", "adx"),
    "libcri_adxs.a": ("cri", "adx"),
    "libcri_lsc.a": ("cri", "lsc"),
    "libmp1a_l2.a": ("cri", "mp1a"),
    "libprofiler.a": ("katana", "shinobi"),
    "libshinobi.a": ("katana", "shinobi"),
    "libkamui2.a": ("katana", "kamui2"),
    "libkamui2_d.a": ("katana", "kamui2"),
    "libsg_sd2.a": ("katana", "sound"),
    "libsg_sd.a": ("katana", "sound"),
    "libaudio64.a": ("katana", "audio64"),
    "libsh4nlfzz.a": ("katana", "shc_runtime"),
    "libc.a": ("gnu", "libc"),
    "libm.a": ("gnu", "libm"),
    "libgcc.a": ("gnu", "libgcc"),
}
STARTUP = {"strt1.obj", "strt2.obj", "strt1cpp.obj", "strt2cpp.obj"}
SECTION_TAG = {"PSG": "psg", "CSG": "csg", "DSG": "dsg", "BSG": "bsg", "DSGLH": "dsglh", "DSGLE": "dsgle",
               ".text": "text", ".rodata": "rodata", ".data": "data", ".bss": "bss"}
PAD = 32
BEGIN = "# >>> gen_sdk_segments"
END = "# <<< gen_sdk_segments"


def library_of(archive, member):
    if archive == "-":
        if member in STARTUP:
            return "katana", "startup"
        if member == "crt0.o":
            return "gnu", "crt0"
        return "katana", os.path.splitext(member)[0]
    return LIBRARIES.get(archive, ("unknown", os.path.splitext(archive)[0].removeprefix("lib")))


def runs_in(rows, lo, hi):
    """[(start, end, vendor, library, [members])] for the library rows inside [lo, hi), in address order."""
    out = []
    for a, size, arc, mem, _sec in sorted(r for r in rows if lo <= r[0] < hi):
        vendor, lib = library_of(arc, mem)
        mem = mem.removesuffix(".obj.elf").removesuffix(".o").removesuffix(".obj")
        if out and tuple(out[-1][2:4]) == (vendor, lib) and a - out[-1][1] < PAD:
            out[-1][1] = max(out[-1][1], a + size)
            out[-1][4].append(mem)
        else:
            out.append([a, a + size, vendor, lib, [mem]])
    return out


def split_segment(seg, stop, rows, rom, vram, definers):
    """Generated segment dicts covering [seg.start, stop)."""
    lo = seg["start"]
    runs = runs_in(rows, lo, stop)
    if not runs:
        return None
    tag = SECTION_TAG.get(seg.get("section", ""), seg.get("section", "").strip(".").lower())
    pieces = []  # (start, vendor, library, members)
    pos = lo
    for a, b, vendor, lib, mems in runs:
        start = a
        if a > pos:
            prev = pieces[-1] if pieces else None
            if seg.get("game"):
                pieces.append((pos, "game", None, []))
            elif prev and (a - pos < PAD or prev[1:3] == (vendor, lib)):
                pass  # padding, or bytes between two runs of one library: they stay with that library
            elif a - pos < PAD:
                start = pos  # padding at the start of the segment goes with the first run
            else:
                pieces.append((pos, "unknown", None, []))
        if pieces and pieces[-1][1:3] == (vendor, lib):
            pieces[-1][3].extend(mems)  # same library again after merged bytes
        else:
            pieces.append((start, vendor, lib, list(mems)))
        pos = max(pos, b)
    if stop > pos and seg.get("game"):
        pieces.append((pos, "game", None, []))
    elif stop - pos >= PAD:
        pieces.append((pos, "unknown", None, []))
    used = {}
    out = []
    for i, (start, vendor, lib, mems) in enumerate(pieces):
        end = pieces[i + 1][0] if i + 1 < len(pieces) else stop
        note = None
        if vendor == "unknown":
            # Symbols other library code references in here, that an SDK object defines: that object, in a
            # build that differs from the SDK's (otherwise it would have been placed).
            libs = {library_of(*d.split(":", 1)) for a, (_n, d) in definers.items() if start <= a < end}
            names = sorted(n for a, (n, _d) in definers.items() if start <= a < end)
            if len(libs) == 1:
                vendor, lib = next(iter(libs))
                note = f"bytes differ from the SDK's {lib}; attributed by the symbols referenced here: " + \
                       ", ".join(names[:3]) + (" ..." if len(names) > 3 else "")
            elif seg["kind"] == "bin" and not any(rom[start - vram:end - vram]):
                vendor, note = "padding", "zeros (alignment)"
        if vendor == "game":
            name = seg["name"]
        elif vendor == "padding":
            name = f"{tag}_padding_{start:08X}"
        else:
            name = f"{tag}_{vendor}_{lib}" if lib else f"{tag}_unknown_{start:08X}"
        used[name] = used.get(name, 0) + 1
        out.append({"name": name, "start": start, "vendor": vendor, "library": lib, "members": mems,
                    "note": note})
    for d in out:  # number repeated runs of the same library
        if used[d["name"]] > 1 and d["vendor"] != "game":
            d["name"] += f"_{d['start']:08X}"
    return out


def render(parent, pieces, stop):
    """Text for the generated block replacing `parent`."""
    spec = " ".join(f"{k}={v!r}" if isinstance(v, str) else f"{k}={v:#x}" if isinstance(v, int) and not
                    isinstance(v, bool) else f"{k}={str(v).lower()}" for k, v in parent.items())
    lines = [f"{BEGIN} {spec}"]
    for i, d in enumerate(pieces):
        end = pieces[i + 1]["start"] if i + 1 < len(pieces) else stop
        if d["vendor"] == "game":
            what = "game"
        elif d["note"]:
            what = f"{d['library'] or ''} ({d['note']})".strip()
        elif d["vendor"] == "unknown":
            what = "not claimed by any SDK library object"
        else:
            m = d["members"]
            what = f"{d['library']} ({len(m)} object{'s' if len(m) != 1 else ''}: {m[0]}" + \
                   (f" .. {m[-1]})" if len(m) > 1 else ")")
        lines += [f"# {d['start']:08X}-{end:08X} {what}", "[[segment]]", f'name    = "{d["name"]}"',
                  f"start   = 0x{d['start']:08X}", f'kind    = "{parent["kind"]}"',
                  f'section = "{parent.get("section", ".data")}"']
        if d["vendor"] == "padding":
            pass
        elif d["vendor"] != "game":
            lines.append(f'vendor  = "{d["vendor"]}"')
            if d["library"]:
                lines.append(f'library = "{d["library"]}"')
        else:
            lines.append("game    = true")
        lines.append("")
    lines[-1] = END
    return "\n".join(lines) + "\n"


def parse_spec(line):
    spec = {}
    for k, v in re.findall(r"(\w+)=('[^']*'|\S+)", line[len(BEGIN):]):
        spec[k] = v[1:-1] if v.startswith("'") else (v == "true" if v in ("true", "false") else int(v, 0))
    return spec


def main():
    path = sys.argv[1]
    text = open(path).read()
    cfg = tomllib.loads(text)
    rows, _ = libplace.read_placements(cfg["libraries"]["output"], blobs=True)
    definers = libplace.read_extern_definers(cfg["libraries"]["output"])
    rom = open(cfg["binary"]["rom"], "rb").read()
    vram = cfg["binary"]["vram"]

    # 1. undo earlier generated blocks: put each original segment back
    def restore(m):
        spec = parse_spec(m.group(1))
        body = "\n".join(f"{k:7s} = " + (f'"{v}"' if isinstance(v, str) else "true" if v is True else
                                          f"0x{v:08X}") for k, v in spec.items())
        return "[[segment]]\n" + body + "\n"
    text = re.sub(r"^(%s[^\n]*)\n.*?^%s\n" % (re.escape(BEGIN), re.escape(END)), restore, text,
                  flags=re.S | re.M)
    cfg = tomllib.loads(text)
    segs = cfg["segment"]
    end = cfg["binary"]["vram"] + cfg["binary"]["size"]

    # 2. split the segments that hold library sections
    blocks = list(re.finditer(r"^\[\[segment\]\]\n(?:[^\n\[#]+\n)*", text, flags=re.M))
    if len(blocks) != len(segs):
        sys.exit(f"{path}: found {len(blocks)} [[segment]] blocks but tomllib sees {len(segs)}")
    out, last, n = [], 0, 0
    for i, (m, seg) in enumerate(zip(blocks, segs)):
        stop = segs[i + 1]["start"] if i + 1 < len(segs) else end
        pieces = None
        if seg["kind"] in ("bin", "bss"):
            pieces = split_segment(seg, stop, rows, rom, vram, definers)
        if not pieces:
            continue
        out.append(text[last:m.start()])
        out.append(render(seg, pieces, stop))
        last = m.end()
        n += len(pieces)
    out.append(text[last:])
    new = "".join(out)
    tomllib.loads(new)  # must still parse
    with open(path, "w", newline="\n") as f:
        f.write(new)
    print(f"{path}: {n} segments generated from {cfg['libraries']['output']}")


if __name__ == "__main__":
    main()
