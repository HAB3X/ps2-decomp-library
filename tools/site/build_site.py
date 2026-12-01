#!/usr/bin/env python3
"""Builds the search page's data (docs/functions.json) from the collection's indexes.

    python3 -I tools/site/build_site.py        # run from the repository root; GitHub Pages serves docs/

One entry per function and console: its library, where its C is (a link into src/), the compiler that rebuilds it,
and how well proven it is (matches retail games, identical across decomps, or collected but not cross-matched yet).
"""
import csv
import json
import re
from collections import defaultdict
from pathlib import Path

ROOT = Path.cwd()


def libdir(name):
    return re.sub(r"[^a-z0-9_-]", "_", name.lower())


def main():
    out = {}

    def add(console, lib, fn, **kw):
        e = out.setdefault((console, fn), {"n": fn, "c": console, "l": lib, "cc": [], "src": "", "p": 0, "s": ""})
        e["cc"] += [c for c in kw.get("cc", []) if c and c not in e["cc"]]
        if kw.get("src") and not e["src"]:
            e["src"] = kw["src"]
        if kw.get("p", 0) > e["p"]:            # the strongest proof sets the label
            e["p"], e["s"] = kw["p"], kw.get("s", "")

    for r in csv.DictReader(open(ROOT / "ps2-functions.csv")):
        add("ps2", {"sony": "Sony SDK", "cri": "CRI"}.get(r["library"], r["library"]), r["function"],
            cc=[r["compiler"]], src=f"src/ps2/{r['library']}/{r['unit']}.c", p=3,
            s=f"matches retail games ({r['instructions']} instructions)")
    for r in csv.DictReader(open(ROOT / "ps2-one-game-functions.csv")):
        add("ps2", {"sony": "Sony SDK", "cri": "CRI", "zlib": "zlib", "renderware": "RenderWare"}[r["library"]],
            r["function"], cc=[f"{r['compiler']} {r['flags']}".strip()], src=f"src/ps2/{r['library']}/{r['unit']}.c",
            p=3, s="matches one retail game")
    agg = defaultdict(lambda: {"cc": set(), "agree": 0, "versions": 0, "lib": ""})
    for r in csv.DictReader(open(ROOT / "data/crossmatch/matches.tsv"), delimiter="\t"):
        a = agg[r["function"]]
        a["lib"] = r["library"]
        a["cc"].add(r["compiler_flags"])
        a["agree"] = max(a["agree"], int(r["agree"] or 0))
        a["versions"] = max(a["versions"], int(r["versions"] or 0))
    for fn, a in agg.items():
        if a["agree"] >= 2:
            add("ps2", a["lib"], fn, cc=sorted(a["cc"]), p=2,
                s=f"identical in {a['agree']} decomps, {a['versions']} version{'s' if a['versions'] != 1 else ''}")
    for r in csv.DictReader(open(ROOT / "ps1-functions.csv")):
        add("ps1", r["library"], r["function"], cc=[r["compiler"]],
            src=f"src/ps1/{libdir(r['library'])}/{r['module']}.c", p=1,
            s=f"collected, not cross-matched yet (C in {r['decomps_with_c']} decomp{'s' if r['decomps_with_c'] != '1' else ''})")
    rows = sorted(out.values(), key=lambda e: (e["c"], e["l"], e["n"].lower()))
    (ROOT / "docs").mkdir(exist_ok=True)
    (ROOT / "docs/functions.json").write_text(json.dumps(rows, separators=(",", ":")))
    print(f"{len(rows)} functions: ps2 {sum(e['c'] == 'ps2' for e in rows)}, ps1 {sum(e['c'] == 'ps1' for e in rows)}")


if __name__ == "__main__":
    main()
