#!/usr/bin/env python3
"""Works out how each PS2 decomp compiles its library C: compiler, flags, include paths and defines.

    python3 -I tools/crossmatch/configs.py

Reads only the decomps' files (nothing is built or run) and writes data/crossmatch/build-configs.tsv, one row per
decomp that has library C in the catalogue. Columns:
  compilers  the ee-gcc builds to compile its library files with
  status     cc-lines (per-file `// cc:` lines), declared (one ee-gcc named by its build files), candidates (several
             named: each is tried), guess (none we have is named: the common ones are tried)
  evidence   the files the compilers were read from
  needs      compilers the decomp names that we don't have (SN gcc 2.95.x, ee-gcc 3.2, 991111b, Metrowerks)
  includes   include folders (relative to the decomp), defines: -D flags from its build files

Sony built its EE libraries at -O2 -G0, so library files get those flags unless a `// cc:` line says otherwise.
"""
import re
import sys
from collections import Counter
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))   # -I leaves the script's folder off the path
from common import EEGCC, GUESS, LIB_FLAGS, CONFIGS, decomp_dir, library_files, write_tsv

BUILD = re.compile(r"^(configure\.py|\w*configure\w*\.py|[Mm]akefile|GNUmakefile|.+\.mk|build\.ninja|.+\.ya?ml|"
                   r"diff_settings\.py|objdiff\.json|compilers\.json|build\.py)$")
README = re.compile(r"^README.*\.md$", re.I)
# Ports and third-party trees build with host compilers: their files say nothing about the PS2 build
SKIP = {".git", ".github", "third-party", "third_party", "thirdparty", "port", "native", "pc", "sourceport",
        "platforms", "node_modules", "build", "asm", "assets", "docs"}
# a compiler id in text -> our id; "!" marks one we don't have
COMPILER = re.compile(r"991111(?P<sfx>[-_]01|a|b)?|990721|(?<![\d.])2\.96(?!\d)|(?<![\d.])2\.95\.\d|"
                      r"ee-gcc-?3\.2|3\.2-040921|mwcps2-[\w.]+-\d{6}|mwccps2|mwcc\b")
INCLUDE = re.compile(r"-I\s*['\"]?([\w./\-]+)")
DEFINE = re.compile(r"-D\s*([A-Za-z_]\w*(?:=[\w.\-]+)?)")
# matching switches, port builds, header guards, and the compiler's own predefines (__GNUC__, _R5900...)
NOT_DEFINES = re.compile(r"NON_?MATCHING|PORT|^PC|NATIVE|SDL|WIN|DEBUG|^_?[A-Z]+_H_?$|^__|"
                         r"^_?(mips|MIPSEL|R5900|LANGUAGE_C|ee)\b", re.I)
SDK_HEADERS = ("eekernel.h", "sifrpc.h", "libgraph.h", "libdma.h", "libmc.h", "libcdvd.h")
HEADER_DIRS = {"include", "includes", "inc"}


def compiler_id(m):
    t = m.group(0)
    if t.startswith("991111"):
        sfx = (m.group("sfx") or "").replace("_", "-")
        return "!ee-gcc2.9-991111b" if sfx == "b" else f"ee-gcc2.9-991111{sfx}"
    if t == "990721":
        return "!ee-gcc2.9-990721"
    if t == "2.96":
        return "ee-gcc2.96"
    if t.startswith("2.95"):
        return "!gcc-" + t
    if "3.2" in t:
        return "!ee-gcc3.2"
    return "!" + ("metrowerks" if t.startswith("mwcc") else t)


def walk(root, depth=3):
    """Files under root to `depth` folders, skipping ports, third-party code and generated trees."""
    stack = [(root, 0)]
    while stack:
        d, n = stack.pop()
        for p in sorted(d.iterdir()):
            if p.is_dir() and not p.is_symlink():
                if n < depth and p.name.lower() not in SKIP:
                    stack.append((p, n + 1))
            elif p.is_file():
                yield p


def configure(decomp):
    root = decomp_dir(decomp)
    files = list(walk(root))
    build = [f for f in files if BUILD.match(f.name) and f.stat().st_size < 1_000_000]
    readmes = [f for f in files if README.match(f.name) and f.stat().st_size < 1_000_000]
    named, evidence, includes, defines = Counter(), [], [], []
    for f in build:
        t = f.read_text(errors="replace")
        ids = [compiler_id(m) for m in COMPILER.finditer(t)]
        if ids:
            named.update(ids)
            evidence.append(str(f.relative_to(root)))
        for inc in INCLUDE.findall(t):
            p = (root / inc.strip("./") if not inc.startswith("/") else None)
            if p and p.is_dir() and str(p.relative_to(root)) not in includes:
                includes.append(str(p.relative_to(root)))
        defines += [d for d in DEFINE.findall(t) if not NOT_DEFINES.search(d) and d not in defines]
    if not named:   # compiler-version notes in READMEs
        for f in readmes:
            ids = [compiler_id(m) for m in COMPILER.finditer(f.read_text(errors="replace"))]
            if ids:
                named.update(ids)
                evidence.append(str(f.relative_to(root)))
    ours = [c for c in EEGCC if c in named]
    needs = sorted(c[1:] for c in named if c.startswith("!"))
    cc_lines = any(f.suffix == ".c" and "// cc:" in f.read_text(errors="replace")[:400] for f in walk(root, 6))
    status = "cc-lines" if cc_lines else "declared" if len(ours) == 1 else "candidates" if ours else "guess"
    # header folders: the build files' -I, every include/ folder, and any folder holding Sony's SDK headers
    for f in walk(root, 5):
        d = str(f.parent.relative_to(root))
        if (f.parent.name.lower() in HEADER_DIRS or f.name in SDK_HEADERS) and d not in includes:
            includes.append(d)
    includes += [d for d in ("src", ".") if (root / d).is_dir() and d not in includes]
    return {"decomp": decomp, "compilers": ",".join(ours or GUESS), "flags": LIB_FLAGS, "status": status,
            "evidence": ",".join(evidence[:6]), "needs": ",".join(needs), "includes": ";".join(includes),
            "defines": " ".join(defines)}


def main():
    decomps = sorted({d for d, _ in library_files()})
    rows = [configure(d) for d in decomps]
    write_tsv(CONFIGS, rows, list(rows[0]))
    n = Counter(r["status"] for r in rows)
    print(f"build-configs: {len(rows)} decomps; " + ", ".join(f"{k} {v}" for k, v in sorted(n.items())))


if __name__ == "__main__":
    main()
