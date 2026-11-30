#!/usr/bin/env python3
"""asm-differ settings (https://github.com/simonlindholm/asm-differ). Use through tools/asmdiff.sh <function>.

Object mode: asm-differ finds the object that defines the function in build/1st_read.map (for example
build/src/Game/PLAYER.o), rebuilds it with make, and compares it against expected/build/src/Game/PLAYER.o,
which `make expected` assembles from the original asm of every function in that file.
"""


def apply(config, args):
    config["arch"] = "sh4el"
    config["objdump_executable"] = "tools/sh4objdump.sh"
    config["mapfile"] = "build/1st_read.map"
    config["map_format"] = "gnu"
    config["build_dir"] = "build/"
    config["expected_dir"] = "expected/"
    config["source_directories"] = ["src", "include"]
    config["make_command"] = ["make"]
    config["show_line_numbers_default"] = True
