#!/bin/bash
# Install asm-differ (pinned) and a modern SH-4 objdump for it, without root, under ~/.local/share/soul-re-dc:
#   asm-differ/       https://github.com/simonlindholm/asm-differ (diff.py)
#   venv/             its Python dependencies
#   binutils-sh4/     Ubuntu's binutils-sh4-linux-gnu, unpacked (objdump 2.42; the SDK's 1998 one is too old)
# Then: tools/asmdiff.sh <function>   (settings: diff_settings.py)
set -e
D="$HOME/.local/share/soul-re-dc"
REV="${ASM_DIFFER_REV:-0dd09af8f8008f1f880327cf0aca3b26d2562ea2}"
mkdir -p "$D"

if [ ! -x "$D/binutils-sh4/root/usr/bin/sh4-linux-gnu-objdump" ]; then
  rm -rf "$D/binutils-sh4" && mkdir -p "$D/binutils-sh4/deb"
  (cd "$D/binutils-sh4/deb" && apt-get download binutils-sh4-linux-gnu)
  dpkg -x "$D"/binutils-sh4/deb/binutils-sh4-linux-gnu_*.deb "$D/binutils-sh4/root"
fi

if [ ! -d "$D/asm-differ/.git" ]; then
  git clone -q https://github.com/simonlindholm/asm-differ.git "$D/asm-differ"
fi
git -C "$D/asm-differ" fetch -q origin
git -C "$D/asm-differ" checkout -q "$REV"

if [ ! -x "$D/venv/bin/python" ]; then
  python3 -m venv "$D/venv"
fi
"$D/venv/bin/pip" install -q colorama cxxfilt levenshtein watchdog

bash "$(dirname "$0")/sh4objdump.sh" --version | head -1
echo "asm-differ $(git -C "$D/asm-differ" rev-parse --short HEAD) ready: tools/asmdiff.sh <function>"
