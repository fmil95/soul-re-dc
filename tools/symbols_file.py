"""config/symbols.txt: names for game data, in the PSX decomp's symbol_addrs format.

    gameTrackerX = 0x8C1D5FD0; // size:0x270 psx

One entry per line: `name = 0xADDR;`, then an optional `//` comment holding `size:0x..` (lets references inside
the variable be written as name+0xOFF) and tags. The `psx` tag marks names imported by tools/psx_globals.py;
entries without it are hand-written, and re-importing keeps them. Names are C names (the assembler adds "_").
Lines starting with `//` or `#` are comments.
"""
import os
import re

LINE = re.compile(r"^\s*([A-Za-z_][\w$]*)\s*=\s*(0x[0-9A-Fa-f]+|\d+)\s*;\s*(?://\s*(.*))?$")


def read_symbols(path):
    """[{name, addr, size, tags}] in file order."""
    out = []
    if not os.path.exists(path):
        return out
    for line in open(path):
        m = LINE.match(line)
        if not m:
            continue
        size, tags = 0, []
        for word in (m.group(3) or "").split():
            if word.startswith("size:"):
                size = int(word[5:], 0)
            else:
                tags.append(word)
        out.append({"name": m.group(1), "addr": int(m.group(2), 0), "size": size, "tags": tags})
    return out


def write_symbols(path, entries):
    head = ("// Names for game data (C names). Format as in soul-re's symbol_addrs.txt:\n"
            "//   name = 0xADDR; // size:0xSIZE [tags]\n"
            "// `psx` = imported by tools/psx_globals.py (make psx-globals); entries without it are kept on re-import.\n")
    lines = []
    for e in sorted(entries, key=lambda e: (e["addr"], e["name"])):
        comment = " ".join(([f"size:0x{e['size']:X}"] if e["size"] else []) + e["tags"])
        lines.append(f"{e['name']} = 0x{e['addr']:08X};" + (f" // {comment}" if comment else ""))
    with open(path, "w", newline="\n") as f:
        f.write(head + "\n".join(lines) + "\n")
