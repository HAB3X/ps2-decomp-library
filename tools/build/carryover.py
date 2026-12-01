#!/usr/bin/env python3
"""Which matched library functions carry over to the Outbreak decomp: those still assembly there.

    python3 -I tools/build/carryover.py DECOMP [BRANCH]      # DECOMP: the Outbreak decomp checkout; BRANCH: hab3x

Reads data/upstream-matches.tsv (original library sources) and data/outbreak-matches.tsv (other decomps' C), keeps
exact matches of 10+ instructions, one source per Outbreak function (upstream first, then the donor most decomps
agree on), and looks each function up in BRANCH through git, read-only: it is done when a C file defines it, aliases
a definition to it (#define or __asm__ label), and, for File 2's shared C, File 2's skip list doesn't hold it back.
Writes data/outbreak-carryover.tsv and prints the counts.
"""
import csv
import re
import subprocess
import sys
from collections import Counter, defaultdict
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
MIN_INSNS = 10
ELF = {"f1": "SLPM_654.28", "f2": "SLPM_656.92"}


def git(decomp, *args):
    return subprocess.run(["git", "-C", str(decomp), *args], capture_output=True, text=True,
                          errors="replace").stdout


def defined_names(decomp, branch):
    """{(game, name)} that BRANCH's C defines or labels, per game (shared C counts for both, less File 2's skips)."""
    files = [f for f in git(decomp, "ls-tree", "-r", "--name-only", branch, "src/").split() if f.endswith(".c")]
    names = defaultdict(set)
    nonmatch = re.compile(r"^\s*#\s*if(?:def)?\s+(?:defined\s*\(?\s*)?NON_?MATCHING.*?^\s*#\s*(?:else|endif)", re.M | re.S)
    define = re.compile(r"(?m)^[A-Za-z_][\w \t\*]*?\b([A-Za-z_]\w*)\s*\([^;{}]*\)\s*\{")
    for f in files:
        text = nonmatch.sub("", git(decomp, "show", f"{branch}:{f}"))
        found = set(define.findall(text))
        found |= set(re.findall(r'__asm__\("(\w+)"\)', text))
        found |= {b for a, b in re.findall(r"(?m)^#define\s+(\w+)\s+(\w+)\s*$", text) if a in found}
        where = f.split("/")[1]
        for g, elf in ELF.items():
            if where in ("shared", elf):
                names[g] |= found
    for g, elf in ELF.items():   # File 2 (and File 1) hold back some shared functions
        for skip in git(decomp, "ls-tree", "--name-only", branch, f"config/{elf}/").split():
            if skip.endswith("shared_skip.txt"):
                for line in git(decomp, "show", f"{branch}:{skip}").splitlines():
                    n = line.split("#")[0].strip()
                    names[g].discard(n)
    return names


def main():
    decomp = Path(sys.argv[1]).resolve()
    branch = sys.argv[2] if len(sys.argv) > 2 else "hab3x"
    picks = {}
    for r in csv.DictReader(open(ROOT / "data/upstream-matches.tsv"), delimiter="\t"):
        if int(r["instructions"]) >= MIN_INSNS:
            picks.setdefault((r["game"], int(r["address"], 16)), {
                "game": r["game"], "target": r["target"], "address": r["address"], "outbreak_function": r["game_function"],
                "instructions": r["instructions"], "source": "upstream", "from": f"{r['library']} {r['version']}",
                "file": r["source"], "function": r["function"], "compiler_flags": r["compiler_flags"]})
    agree = Counter()
    donors = []
    for r in csv.DictReader(open(ROOT / "data/outbreak-matches.tsv"), delimiter="\t"):
        if r.get("match") == "exact" and int(r["instructions"] or 0) >= MIN_INSNS:
            agree[(r["game"], r["outbreak_address"])] += 1
            donors.append(r)
    for r in sorted(donors, key=lambda r: -agree[(r["game"], r["outbreak_address"])]):
        picks.setdefault((r["game"], int(r["outbreak_address"], 16)), {
            "game": r["game"], "target": r["target"], "address": r["outbreak_address"],
            "outbreak_function": r["outbreak_function"], "instructions": r["instructions"], "source": "decomp",
            "from": r["donor_decomp"], "file": r["file"], "function": r["function"], "compiler_flags": r["compiler_flags"]})
    done = defined_names(decomp, branch)
    rows = []
    for (g, _), p in sorted(picks.items()):
        p["in_decomp"] = "C" if p["outbreak_function"] in done[g] else "asm"
        rows.append(p)
    with open(ROOT / "data/outbreak-carryover.tsv", "w", newline="") as f:
        w = csv.DictWriter(f, fieldnames=list(rows[0]), delimiter="\t", lineterminator="\n")
        w.writeheader()
        w.writerows(rows)
    c = Counter((r["game"], r["source"], r["in_decomp"]) for r in rows)
    for k in sorted(c):
        print(*k, c[k])
    new = [r for r in rows if r["in_decomp"] == "asm"]
    print(f"carry over: {len(new)} functions still assembly in {branch} "
          f"(f1 {sum(r['game'] == 'f1' for r in new)}, f2 {sum(r['game'] == 'f2' for r in new)})")


if __name__ == "__main__":
    main()
