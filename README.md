# Soul Reaverse Dreamcasted

<img src="https://i.imgur.com/wkzJT2S.png"/> 

## Description

***Soul Reaverse Dreamcasted*** is a project that seeks to reconstruct the source code of the Dreamcast port of the action-adventure classic *Legacy of Kain: Soul Reaver*. This is achieved by disassembling the executable of the game and reverse-engineering the binary's SH-4 instructions back to C language. Due to the lack of debugging symbols for this release, it's necessary to cross-reference with the [PlayStation version](https://github.com/fmil95/soul-re).

Once its fully overhauled, the source code could then be used for many different purposes, including but not limited to: porting the game to other platforms, analyzing and studying program behavior, and developing tools for it such as a level editor.

If you're looking for the next game in the series, check the [Soul Reaver 2 decompilation project](https://github.com/fmil95/soul-re2).

## Setup

> [!IMPORTANT]
This process is only doable in a Linux environment. If you're on Windows, you can still use WSL.

Clone the repo as your first step:
```bash
git clone https://github.com/fmil95/soul-re-dc.git
```

Once that is done, place the following set of files which you must provide from your own dump of the game into the `disk` folder of the freshly-cloned:
```
Legacy of Kain - Soul Reaver.gdi
track01.bin
track02.raw
track03.bin
track04.raw
track05.bin
```

Note: The GDI file can be named differently than in the above list and still be accepted.

When the files are in place, run `make setup` to install the required tools and also to extract the 1ST_READ.BIN file from them. Afterwards, run `make` to build the decomp.

If the process is successful, you should see the following message in the terminal:
```bash
build/1ST_READ.BIN: OK (sha1 92b051a490599e062a19b5cbc4ecab83f26428f3)
```
