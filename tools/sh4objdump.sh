#!/bin/bash
# Modern SH-4 objdump (unpacked by tools/setup_asmdiff.sh), with its private libraries. Used by asm-differ.
R="$HOME/.local/share/soul-re-dc/binutils-sh4/root/usr"
export LD_LIBRARY_PATH="$R/lib/x86_64-linux-gnu${LD_LIBRARY_PATH:+:$LD_LIBRARY_PATH}"
exec "$R/bin/sh4-linux-gnu-objdump" "$@"
