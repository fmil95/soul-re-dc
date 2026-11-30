#!/bin/bash
# asm-differ for one game function: tools/asmdiff.sh PLAYER_ReSetLookAround [diff.py options]
# Useful options: -w (watch sources and rediff on save), -3 (three-way: also against the previous build),
#                 -s (show source), --no-pager. Run from the repo root.
#
# The target is expected/build/src/<file>.o (`make expected`): the original asm of every function in the file,
# whatever the C currently contains. The current object build/src/<file>.o is rebuilt with make first.
# The file comes from config/functions.csv: binutils 2.9's ld writes no symbols into the map, so asm-differ
# cannot find the object itself. Pass the C name; the assembler symbol has GCC's "_" prefix.
set -e
D="$HOME/.local/share/soul-re-dc"
[ -f "$D/asm-differ/diff.py" ] || { echo "asm-differ missing: run tools/setup_asmdiff.sh" >&2; exit 1; }
[ $# -ge 1 ] || { sed -n '2,4p' "$0" >&2; exit 1; }
name="${1#_}"; shift
file=$(awk -F, -v n="$name" '!/^#/ && $3 == n { print $2; exit }' config/functions.csv)
[ -n "$file" ] || { echo "$name: not in config/functions.csv" >&2; exit 1; }
make -s split
make -s "expected/build/src/$file.o"
exec "$D/venv/bin/python" "$D/asm-differ/diff.py" -mo --file "build/src/$file.o" "_$name" "$@"
