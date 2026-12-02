# Soul Reaverse Dreamcasted

<img src="https://i.imgur.com/wkzJT2S.png"/> 

# Description

Matching decompilation of **Legacy of Kain: Soul Reaver** for the Sega Dreamcast
(NTSC-U v1.000, product T36802N, IP.BIN date 1999-12-20).

| File | SHA-1 |
|---|---|
| `1ST_READ.BIN` | `92b051a490599e062a19b5cbc4ecab83f26428f3` |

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
