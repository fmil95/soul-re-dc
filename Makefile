# Soul Reaver (Dreamcast) matching decompilation.
# Run from WSL/Linux with wine installed:  make setup && make
#
#   make setup   - extract 1ST_READ.BIN from the GDI and install the SDK toolchain for wine
#   make         - split, build build/1ST_READ.BIN and compare against the original

PYTHON   ?= python3
# Path to the .gdi; if unset, the first *.gdi in the repo root is used (the name may contain spaces).
GDI      ?=
DCTOOL   := bash tools/dctool.sh
NAME     := 1st_read
TARGET   := build/1ST_READ.BIN
CONFIG   := config/$(NAME).toml

# Game code flags: branch delay slots are never filled (3618/3631 rts have a nop), frame pointer kept.
CFLAGS   := -ml -m4-single-only -O2 -fno-delayed-branch
CPPFLAGS := -Iinclude -DTARGET_DC
ASFLAGS  := -little

.PHONY: all setup split compare clean psx-match psx-globals gen-c update-c sdk expected
all: compare

setup:
	@gdi='$(GDI)'; \
	if [ -z "$$gdi" ]; then set -- disk/*.gdi; gdi="$$1"; fi; \
	if [ ! -f "$$gdi" ]; then echo "error: no .gdi found in disk/ (or pass GDI=path)" >&2; exit 1; fi; \
	echo "$(PYTHON) tools/extract_gdi.py \"$$gdi\" rom"; \
	$(PYTHON) tools/extract_gdi.py "$$gdi" rom
	bash tools/setup_toolchain.sh

split: build/$(NAME).ld

# Also generates asm/nonmatchings/**.s from config/functions.csv.
build/$(NAME).ld build/$(NAME).objs: $(CONFIG) config/functions.csv $(wildcard config/sdk_symbols.csv config/symbols.txt) tools/split.py tools/gen_asm.py rom/1ST_READ.BIN
	$(PYTHON) tools/split.py $(CONFIG)

# Create src/**/*.c (INCLUDE_ASM stubs) for files in config/functions.csv that don't exist yet.
# `make update-c` also adds functions missing from existing files and writes trivial functions as C.
gen-c:
	$(PYTHON) tools/gen_c.py
update-c:
	$(PYTHON) tools/gen_c.py --update

# Re-derive the SDK side (needs KATANA/ and the toolchain): where each library object is
# (config/lib_objects.txt), the per-library segments in $(CONFIG), and config/sdk_symbols.csv.
sdk:
	$(PYTHON) tools/libplace.py $(CONFIG)
	$(PYTHON) tools/gen_sdk_segments.py $(CONFIG)
	$(PYTHON) tools/gen_sdk_symbols.py $(CONFIG)

.SECONDEXPANSION:
# The gcc driver (not cpp/cc1 directly) so predefines and the compiler's own <stdarg.h> match the original build.
# Each object depends only on the headers its C file includes (build/src/<file>.d, tools/cdeps.py), so after
# the first build only files whose source, headers or INCLUDE_ASM'd asm changed are recompiled.
build/src/%.o: src/%.c $$(wildcard asm/nonmatchings/$$*/*.s) | build/$(NAME).ld
	@mkdir -p $(dir $@)
	$(DCTOOL) gcc -S $(CFLAGS) $(CPPFLAGS) $< -o build/src/$*.s
	$(DCTOOL) as $(ASFLAGS) -o $@ build/src/$*.s
# The .d files are made (and remade when the C file or one of its headers changes) before anything compiles.
build/src/%.d: src/%.c
	@mkdir -p $(dir $@)
	@$(PYTHON) tools/cdeps.py $< build/src/$*.o $(filter -I%,$(CPPFLAGS)) > $@

# asm-differ targets (tools/asmdiff.sh): each game file assembled from its original asm only.
EXPECTED = $(patsubst build/src/%.o,expected/build/src/%.o,$(filter build/src/%,$(OBJS)))
expected: $$(EXPECTED)
expected/build/src/%.o: build/expected/%.s $$(wildcard asm/nonmatchings/$$*/*.s) | build/$(NAME).ld
	@mkdir -p $(dir $@)
	$(DCTOOL) as $(ASFLAGS) -o $@ $<

build/asm/%.o: asm/%.s
	@mkdir -p $(dir $@)
	$(DCTOOL) as $(ASFLAGS) -o $@ $<

# Objects are listed by the splitter; re-read after it runs.
-include build/$(NAME).deps
build/$(NAME).deps: build/$(NAME).objs
	@echo "OBJS := $$(tr '\n' ' ' < $<)" > $@
-include $(patsubst %.o,%.d,$(filter build/src/%,$(OBJS)))

build/$(NAME).elf: build/$(NAME).ld $(OBJS)
	$(DCTOOL) ld -m shlelf -T build/$(NAME).ld -o $@ $(OBJS) -Map build/$(NAME).map

$(TARGET): build/$(NAME).elf
	$(DCTOOL) objcopy -O binary $< $@

compare: $(TARGET)
	@$(PYTHON) tools/compare.py $(CONFIG) $(TARGET)

# Cross-reference with the PSX decomp (needs a built soul-re checkout: build/*.elf and build/*.map).
PSX ?= $(HOME)/soul-re
psx-match:
	$(PYTHON) tools/psx_match.py --psx "$(PSX)" --out config

# Name game globals after the PSX decomp's (config/symbols.txt; hand-written entries are kept).
psx-globals:
	$(PYTHON) tools/psx_globals.py --psx "$(PSX)"

clean:
	rm -rf build
