#!/usr/bin/env python3
"""Imports matched decomp.me scratches downloaded from the browser (data/decompme/decompme-<platform>-matched.json)
and picks out the library functions among them.

    python3 -I tools/catalog/decompme.py        # run from the repository root

Each scratch's C is in its "source" (its "context" holds the declarations it needs). A scratch counts as a library
function when the function it defines has a library name (the catalogue's rules in tools/catalog/library_functions.py,
PsyQ names for PS1). Writes data/decompme/library-scratches.tsv (platform, library, function, compiler, flags,
instructions-free summary, slug) and, for compiling later, build/decompme/<platform>/<slug>.c with the context
before the source. Nothing is compiled or run here.
"""
import csv
import json
import re
import sys
from collections import Counter
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
from library_functions import DEF, KEYWORDS, library_of  # noqa: E402

ROOT = Path.cwd()
IN = ROOT / "data/decompme"
BUILD = ROOT / "build/decompme"


def main():
    files = sorted(IN.glob("decompme-*-matched.json"))
    if not files:
        sys.exit(f"no decompme-*-matched.json in {IN}")
    rows, seen = [], set()
    for path in files:
        for s in json.loads(path.read_text()):
            platform = s.get("platform") or path.stem.split("-")[1]
            source = s.get("source") or ""
            names = [m.group(1) for m in DEF.finditer(source) if m.group(1) not in KEYWORDS]
            group = "ps1" if platform in ("ps1", "psx") else "ps2"
            for name in names or [s.get("name", "")]:
                lib = library_of(name, "", group)
                if not lib:
                    continue
                key = (platform, name, s.get("compiler"), s.get("flags"), source.strip())
                if key in seen:            # the same scratch forked many times
                    continue
                seen.add(key)
                rows.append({"platform": platform, "library": lib, "function": name, "compiler": s.get("compiler", ""),
                             "flags": s.get("flags", ""), "slug": s.get("slug", "")})
                out = BUILD / platform / f"{s.get('slug', name)}.c"
                out.parent.mkdir(parents=True, exist_ok=True)
                out.write_text(f"// cc: {s.get('compiler', '')} {s.get('flags', '')}\n"
                               f"{s.get('context') or ''}\n\n{source}\n")
    with open(IN / "library-scratches.tsv", "w", newline="") as f:
        w = csv.DictWriter(f, fieldnames=["platform", "library", "function", "compiler", "flags", "slug"],
                           delimiter="\t", lineterminator="\n")
        w.writeheader()
        w.writerows(sorted(rows, key=lambda r: (r["platform"], r["library"], r["function"])))
    c = Counter((r["platform"], r["library"]) for r in rows)
    for k in sorted(c):
        print(*k, c[k])
    print(f"{len(rows)} library scratches; {len({(r['platform'], r['function']) for r in rows})} distinct functions")


if __name__ == "__main__":
    main()
