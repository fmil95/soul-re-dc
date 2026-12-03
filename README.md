# Soul Reaverse Dreamcasted

<img src="https://i.imgur.com/wkzJT2S.png"/> 

## Description

***Soul Reaverse Dreamcasted*** is a project that aims to reconstruct the source code of the Dreamcast port of *Legacy of Kain: Soul Reaver*. This is done by disassembling the executable of the game and reverse-engineering the binary's SH-4 instructions back to the C language. Due to the lack of debugging symbols for this release, it's necessary to cross-reference info with the [PlayStation version](https://github.com/fmil95/soul-re).

Once its fully recreated, the source code could then be used for many different purposes, including but not limited to: porting the game to other platforms, analyzing and studying program behavior (how enemies, areas, objects, etc., work), and developing tools for it such as a level editor.

If you're looking for the decompilation of the next game in the series, check the [Soul Reaver 2 decomp](https://github.com/fmil95/soul-re2).

## Setup

> [!IMPORTANT]
This process is only doable in a **Linux** environment. If you're on **Windows**, use WSL.

Clone the repo as your first step:
```bash
git clone https://github.com/fmil95/soul-re-dc.git
```

Once that is done, place the following set of files which you must provide from your own dump of the game into the `disk` folder of the freshly-cloned repo like so:
```
Legacy of Kain - Soul Reaver.gdi*
track01.bin
track02.raw
track03.bin
track04.raw
track05.bin
```

*The GDI file doesn't have to be strictly named like that, it gets looked up by its extension instead. 

With the files in place, run `make setup` to install the required tools and also to extract the **1ST_READ.BIN** and **IP.BIN** files from the GD-ROM. Afterwards, place your own copy of the **Katana SDK R9** (which contains the libs and compiler) in the `KATANA` folder and run `make` to build the decomp. 

If the steps have been followed correctly, you should see the following message in the terminal:
```bash
build/1ST_READ.BIN: OK (sha1 92b051a490599e062a19b5cbc4ecab83f26428f3)
```

## Contact

<img src="https://i.imgur.com/j2y3iXL.png"/> 

For more discussion, join my Discord server which has a dedicated **#soul-re** channel to talk about this project and its PSX counterpart:

[![Join the Discord](https://dcbadge.limes.pink/api/server/https://discord.gg/NBFRhENhhj)](https://discord.gg/NBFRhENhhj)
