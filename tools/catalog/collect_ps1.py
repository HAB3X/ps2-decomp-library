#!/usr/bin/env python3
"""Collects the PS1 library functions (Sony's PsyQ libraries, libc, zlib...) that the downloaded PS1 decomps have as C,
from the decomps whose licence allows copying (CC0, MIT, Unlicense, BSD, 0BSD, Apache) or whose authors gave
permission (data/permissions.txt), into src/ps1/.

    python3 -I tools/catalog/collect_ps1.py        # run from the repository root, after tools/catalog/library_functions.py

One copy of each function: the one from the most decomps' worth of agreement first (a function several decomps define
the same way), then the most permissive licence. Each function keeps its decomp's names and gets a `// cc:` line with
the compiler that decomp builds with, where its build files name one. These are not cross-matched yet. Writes
src/ps1/<library>/<module>.c, ps1-functions.csv, data/catalog/ps1-provenance.tsv (where each came from) and
data/catalog/ps1-needs-permission.tsv (decomps with library C under a licence that doesn't allow copying, or none).
"""
import csv
import re
from collections import defaultdict
from pathlib import Path

ROOT = Path.cwd()
PS1 = ROOT / "decomps/ps1"
PERMISSIVE = ["permission", "CC0-1.0", "Unlicense", "0BSD", "MIT", "BSD-2-Clause", "BSD-3-Clause", "Apache-2.0"]
COMPILER = re.compile(r"(gcc[-_ ]?2\.[5-9][.\d]*(?:-psx)?|cc1[-_]psx[-_]?\d+|psyq[-_ ]?[\d.]+|aspsx[\d.]*|maspsx)",
                      re.I)


def function_text(source, name):
    """`name`'s definition in C source, from its header line to the closing brace, or None."""
    for m in re.finditer(rf"(?m)^[A-Za-z_][^;{{}}()\n]*\b{re.escape(name)}\s*\(", source):
        i = source.find("{", m.end())
        if i < 0 or ";" in source[m.end():i]:
            continue
        depth, j = 0, i
        while j < len(source):
            c = source[j]
            if c == "{":
                depth += 1
            elif c == "}":
                depth -= 1
                if depth == 0:
                    return source[m.start():j + 1]
            elif c in "\"'":
                k = j + 1
                while k < len(source) and source[k] != c:
                    k += 2 if source[k] == "\\" else 1
                j = k
            elif source.startswith("/*", j):
                j = source.find("*/", j + 2) + 1
                if j == 0:
                    return None
            elif source.startswith("//", j):
                j = source.find("\n", j)
                if j < 0:
                    return None
            j += 1
    return None


def compiler_of(decomp):
    text = ""
    for f in [*decomp.glob("Makefile*"), *decomp.glob("*.mk"), *decomp.glob("*.py"), *decomp.glob("*.yaml"),
              *list(decomp.glob("config/**/*.yaml"))[:4], *list(decomp.glob("tools/*.py"))[:6]]:
        try:
            text += f.read_text(errors="ignore")[:30000]
        except OSError:
            pass
    m = COMPILER.search(text)
    return m.group(1) if m else "unknown"


def main():
    licences = {r["full_name"]: r["license"] or "none" for r in csv.DictReader(open(ROOT / "data/candidates.tsv"),
                                                                               delimiter="\t")}
    # decomps whose authors gave permission (data/permissions.txt) count like CC0, whatever their licence says
    for line in (ROOT / "data/permissions.txt").read_text().splitlines():
        if line.strip() and not line.startswith("#"):
            licences[line.strip()] = "permission"
    rows = [r for r in csv.DictReader(open(ROOT / "data/catalog/functions.tsv"), delimiter="\t")
            if r["group"] == "ps1" and r["status"] == "C"]
    copies = defaultdict(list)
    for r in rows:
        copies[(r["library"], r["function"])].append(r)
    blocked = defaultdict(int)
    chosen, provenance = {}, []
    for (lib, fn), rs in copies.items():
        allowed = [r for r in rs if licences.get(r["decomp"], "none") in PERMISSIVE]
        for r in rs:
            if licences.get(r["decomp"], "none") not in PERMISSIVE:
                blocked[r["decomp"]] += 1
        allowed.sort(key=lambda r: PERMISSIVE.index(licences[r["decomp"]]))
        for r in allowed:
            d = PS1 / r["decomp"].replace("/", "__")
            try:
                text = function_text((d / r["file"]).read_text(errors="replace"), fn)
            except OSError:
                text = None
            if text:
                chosen[(lib, fn)] = (r, text, compiler_of(d), len({x["decomp"] for x in rs}))
                break
    out = ROOT / "src/ps1"
    if out.exists():
        for f in out.rglob("*.c"):
            f.unlink()
    units = defaultdict(list)
    index = []
    for (lib, fn), (r, text, cc, ndec) in sorted(chosen.items()):
        module = re.sub(r"[^A-Za-z0-9_-]", "_", r["module"] or "misc")
        units[(lib, module)].append(f"// cc: {cc}\n{text}\n")
        index.append({"library": lib, "module": module, "function": fn, "compiler": cc, "decomps_with_c": ndec,
                      "status": "not cross-matched yet"})
        provenance.append({"library": lib, "function": fn, "decomp": r["decomp"], "file": r["file"],
                           "licence": licences[r["decomp"]]})
    for (lib, module), funcs in units.items():
        d = out / re.sub(r"[^A-Za-z0-9_-]", "_", lib.lower())
        d.mkdir(parents=True, exist_ok=True)
        (d / f"{module}.c").write_text(f"/* {module}: PS1 {lib} functions as C. Not cross-matched yet; each keeps the "
                                       "names it was written with. See ps1-functions.csv. */\n\n" + "\n".join(funcs))
    with open(ROOT / "ps1-functions.csv", "w", newline="") as f:
        w = csv.DictWriter(f, fieldnames=list(index[0]), lineterminator="\n")
        w.writeheader()
        w.writerows(index)
    with open(ROOT / "data/catalog/ps1-provenance.tsv", "w", newline="") as f:
        w = csv.DictWriter(f, fieldnames=list(provenance[0]), delimiter="\t", lineterminator="\n")
        w.writeheader()
        w.writerows(provenance)
    with open(ROOT / "data/catalog/ps1-needs-permission.tsv", "w", newline="") as f:
        w = csv.writer(f, delimiter="\t", lineterminator="\n")
        w.writerow(["decomp", "licence", "library_functions_with_c"])
        for dec, n in sorted(blocked.items(), key=lambda x: -x[1]):
            w.writerow([dec, licences.get(dec, "none"), n])
    by_lib = defaultdict(int)
    for lib, _ in chosen:
        by_lib[lib] += 1
    print(f"collected {len(chosen)} PS1 library functions in {len(units)} files: {dict(by_lib)}")
    print(f"needs permission: {len(blocked)} decomps, {sum(blocked.values())} function copies")


if __name__ == "__main__":
    main()
