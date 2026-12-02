#!/usr/bin/env python3
"""Imports matched decomp.me scratches downloaded from the browser (data/decompme/decompme-<platform>-matched.json, or the part files decompme-<platform>-part-NNN.json
the resumable download saves as it goes)
and picks out the library functions among them.

    python3 -I tools/catalog/decompme.py        # run from the repository root

Each scratch's C is in its "source" (its "context" holds the declarations it needs). A scratch counts as a library
function when the function it defines has a library name (the catalogue's rules in tools/catalog/library_functions.py,
PsyQ names for PS1). Writes data/decompme/library-scratches.tsv (platform, library, function, compiler, flags,
instructions-free summary, slug) and, for compiling later, build/decompme/<platform>/<slug>.c with the context
before the source. Only matched scratches count (score 0, or marked as matching by hand). Nothing is compiled
or run here.

Each matched PS2 library function the collection doesn't have yet is added to src/ps2/<library>/one-game/<unit>.c
(its C with its `// cc:` compiler line), indexed in ps2-one-game-functions.csv. These rebuild one retail game's code
exactly; they haven't been checked against a second game.
"""
import csv
import gzip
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
    files = sorted(IN.glob("decompme-*-matched.json*")) + sorted(IN.glob("decompme-*-part-*.json*"))
    if not files:
        sys.exit(f"no decompme-*-matched.json or decompme-*-part-*.json in {IN}")
    rows, seen = [], set()
    for path in files:
        for s in json.loads(gzip.open(path).read() if path.suffix == ".gz" else path.read_text()):
            if not (s.get("score") == 0 or s.get("match_override")):
                continue
            platform = s.get("platform") or path.name.split("-")[1]
            if platform not in ("ps1", "psx", "ps2"):   # PSP and PS3 downloads are kept, not catalogued here
                break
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
                             "flags": s.get("flags", ""), "slug": s.get("slug", ""),
                             "target": name == s.get("name"), "source": source.strip()})
                out = BUILD / platform / f"{s.get('slug', name)}.c"
                out.parent.mkdir(parents=True, exist_ok=True)
                out.write_text(f"// cc: {s.get('compiler', '')} {s.get('flags', '')}\n"
                               f"{s.get('context') or ''}\n\n{source}\n")
    with open(IN / "library-scratches.tsv", "w", newline="") as f:
        w = csv.DictWriter(f, fieldnames=["platform", "library", "function", "compiler", "flags", "slug"],
                           delimiter="\t", lineterminator="\n", extrasaction="ignore")
        w.writeheader()
        w.writerows(sorted(rows, key=lambda r: (r["platform"], r["library"], r["function"])))
    c = Counter((r["platform"], r["library"]) for r in rows)
    for k in sorted(c):
        print(*k, c[k])
    print(f"{len(rows)} library scratches; {len({(r['platform'], r['function']) for r in rows})} distinct functions")
    add_to_collection(rows)


FOLDER = {"CRI": "cri", "Sony SDK": "sony", "libc": "sony", "libm": "sony", "libgcc": "sony", "zlib": "zlib",
          "RenderWare": "renderware"}
SONY_UNITS = [("sceCd", "libcdvd"), ("_sceVu0", "libvu0"), ("sceVu0", "libvu0"), ("sceRotMatrix", "libvu0"),
              ("sceGifPk", "libpkt"), ("sceVif1Pk", "libpkt"), ("sceMpeg", "libmpeg"), ("sceDevCons", "libdev"),
              ("scePc", "libpc"), ("sceDeci2", "deci2"), ("sif_", "sifrpc"), ("sceSif", "sifrpc"),
              ("SifLoad", "loadfile"), ("Gs", "libkernl"), ("CreateThread", "libkernl"),
              ("DeleteThread", "libkernl"), ("DeleteSema", "libkernl")]
ZLIB_UNITS = [("inflate_blocks", "infblock"), ("inflate_codes", "infcodes"), ("inflate_fast", "inffast"),
              ("inflate_trees", "inftrees"), ("inflate_flush", "infutil"), ("inflate", "inflate")]


def unit_of(library, name):
    """The file a function goes in: its module, from its name."""
    if library == "CRI":
        prefix = name.split("_")[0].lower()
        return prefix if prefix.isalnum() else "misc"
    if library == "Sony SDK":
        return next((u for p, u in SONY_UNITS if name.startswith(p)), "misc")
    if library == "zlib":
        return next((u for p, u in ZLIB_UNITS if name.startswith(p)), "misc")
    return {"RenderWare": "rw"}.get(library, library)


def add_to_collection(rows):
    have = {r["function"] for r in csv.DictReader(open(ROOT / "ps2-functions.csv"))}
    picked = {}
    for r in rows:     # one per function and compiler setting; only the function the scratch was matched on
        if r["platform"] == "ps2" and r["target"] and r["function"] not in have and r["library"] in FOLDER:
            picked.setdefault((r["function"], r["compiler"], r["flags"]), r)
    files = {}
    for r in sorted(picked.values(), key=lambda r: (r["library"], r["function"].lower(), r["compiler"], r["flags"])):
        r["folder"], r["unit"] = FOLDER[r["library"]], unit_of(r["library"], r["function"])
        files.setdefault((r["folder"], r["unit"]), []).append(r)
    out = ROOT / "src/ps2"
    for d in out.glob("*/one-game"):            # rebuilt whole each run, from the rows above
        for f in d.glob("*.c"):
            f.unlink()
    for (folder, unit), rs in files.items():
        path = out / folder / "one-game" / f"{unit}.c"
        path.parent.mkdir(parents=True, exist_ok=True)
        body = "\n\n".join(f"// cc: {r['compiler']} {r['flags']}".rstrip() + f"\n{r['source']}" for r in rs)
        path.write_text(f"/* {unit}: functions whose C rebuilds one PS2 game's code exactly. Not yet checked against\n"
                        f"   a second game. See ps2-one-game-functions.csv. */\n\n{body}\n")
    with open(ROOT / "ps2-one-game-functions.csv", "w", newline="") as f:
        w = csv.writer(f, lineterminator="\n")
        w.writerow(["library", "unit", "function", "compiler", "flags"])
        for (folder, unit), rs in sorted(files.items()):
            w.writerows([folder, f"one-game/{unit}", r["function"], r["compiler"], r["flags"]] for r in rs)
    print(f"collection: {len(picked)} one-game functions in {len(files)} files "
          f"({len({k[0] for k in picked})} distinct names)")


if __name__ == "__main__":
    main()
