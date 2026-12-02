# Soul Reaverse Dreamcasted

<img src="https://i.imgur.com/wkzJT2S.png"/> 

## Description

***Soul Reaverse Dreamcasted*** is a project that seeks to reconstruct the source code of the DC port for the action-adventure classic *Legacy of Kain: Soul Reaver*. This is achieved by disassembling the executable of the game and reverse-engineering the binary's SH-4 instructions back to C language. Due to the lack of debugging symbols for this release, it's necessary to cross-reference with the [PlayStation version](https://github.com/fmil95/soul-re).

Once its fully overhauled, the source code could then be used for many different purposes, including but not limited to: porting the game to other platforms, improving its performance on console hardware, and developing tools for it such as a level editor.

If you're looking for the next game in the series, check the [Soul Reaver 2 decompilation project](https://github.com/fmil95/soul-re2).

## Setup

Building happens in **WSL/Linux with Wine** (tested: Ubuntu 24.04, wine 9.0).

1. Put the GDI set (`*.gdi`, `track*.bin`, `track*.raw`) in the repo root.
2. Put the KATANA SDK in `KATANA/` (it must contain `Utl/Dev/Gnu`).
3. Run:
   ```sh
   make setup   # extracts rom/1ST_READ.BIN and installs the toolchain to ~/.local/share/soul-re-dc/gnu
   make         # builds build/1ST_READ.BIN and checks its SHA-1
   ```

These inputs are gitignored and must never be committed.
