#!/usr/bin/env python3
"""Write make dependencies for one C file: the headers it includes, recursively.

    cdeps.py src/Game/INSTANCE.c build/src/Game/INSTANCE.o -Iinclude > build/src/Game/INSTANCE.d
    (run by make: build/src/%.d)

Replaces "every object depends on every header", which recompiled all files whenever any header changed.
The SDK gcc 2.9's -MD cannot choose where it writes, and a separate preprocessor run would cost one Wine start
per file, so the #include lines are followed here instead:
  - "file.h" is looked up next to the including file, then in the -I directories; <file.h> in the -I
    directories only. Headers found nowhere (the compiler's own <stdarg.h>) are not dependencies.
  - Includes inside #if/#ifdef blocks are followed too: a dependency too many costs a recompile, one too few
    a stale object.
Each header also gets an empty rule (like gcc -MP), so deleting or renaming a header does not break make.
"""
import os
import re
import sys

INCLUDE = re.compile(r'^\s*#\s*include\s*([<"])([^>"]+)[>"]', re.M)


def find(name, quote, current_dir, include_dirs):
    dirs = ([current_dir] if quote == '"' else []) + include_dirs
    for d in dirs:
        p = os.path.normpath(os.path.join(d, name))
        if os.path.isfile(p):
            return p
    return None


def headers(src, include_dirs):
    seen, todo = [], [src]
    while todo:
        path = todo.pop()
        try:
            text = open(path, encoding="latin1").read()
        except OSError:
            continue
        for quote, name in INCLUDE.findall(text):
            h = find(name, quote, os.path.dirname(path), include_dirs)
            if h and h not in seen and h != src:
                seen.append(h)
                todo.append(h)
    return sorted(seen)


def main():
    args = [a for a in sys.argv[1:] if not a.startswith("-I")]
    include_dirs = [a[2:] for a in sys.argv[1:] if a.startswith("-I")]
    src, obj = args
    deps = headers(src, include_dirs)
    dfile = os.path.splitext(obj)[0] + ".d"
    # the .d is a target too, so a changed header (which may add includes) also rescans
    out = [f"{obj} {dfile}: {src} " + " ".join(deps)] + [f"{h}:" for h in deps]
    sys.stdout.write("\n".join(out) + "\n")


if __name__ == "__main__":
    main()
