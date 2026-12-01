#!/usr/bin/env python3
"""Compares every library function compiled by crossmatch.py with Outbreak's splat asm (read-only).

    python3 -I tools/crossmatch/outbreak.py WORK [OUTBREAK_REPO]

OUTBREAK_REPO defaults to ~/Developer/outbreak-decomp/repos/Outbreak-decomp; its asm/SLPM_654.28 (File 1) and
asm/SLPM_656.92 (File 2) are read. Both sides hide the fields the linker fills in (tools/build/upstream.py). Exact:
same length and every word equal, 3+ instructions. Near: same length, 8+ instructions, at most one word in ten
different.
Writes data/outbreak-matches.tsv.
"""
import sys
from collections import defaultdict
from pathlib import Path

import numpy as np

sys.path.insert(0, str(Path(__file__).resolve().parent))   # -I leaves the script's folder off the path
from common import ROOT, library_files, upstream, write_tsv  # noqa: E402
from crossmatch import plan  # noqa: E402

GAMES = {"SLPM_654.28": "f1", "SLPM_656.92": "f2"}
NEAR_MIN = 8
# one- and two-instruction functions (jumps to elsewhere, empty returns) equal thousands of others: not evidence
EXACT_MIN = 3
FIELDS = ["donor_decomp", "file", "function", "compiler_flags", "game", "target", "outbreak_function",
          "outbreak_address", "instructions", "match", "words_differing"]


def outbreak_functions(repo):
    """{length: (array of words [k, length], [(game, target, function, address)])}."""
    by_len = defaultdict(lambda: ([], []))
    for folder, game in GAMES.items():
        for t in sorted((repo / "asm" / folder).glob("*/text.s")):
            for fn, (addr, words) in upstream.asm_functions(t).items():
                by_len[len(words)][0].append(words)
                by_len[len(words)][1].append((game, t.parent.name, fn, addr))
    return {n: (np.array(w, dtype=np.uint32), meta) for n, (w, meta) in by_len.items()}


def compiled_functions(work):
    """{words: [(donor, file, function, compiler+flags)]} over every object, the donors' and Outbreak's settings."""
    files, out = library_files(), defaultdict(list)
    for decomp, file, cc, flags, own, src, obj in plan(work):
        if obj.exists():
            wanted = files[(decomp, file)]
            for fn, words in upstream.object_functions(obj).items():
                if fn in wanted and words:
                    out[tuple(words)].append((decomp, file, fn, f"{cc} {flags}"))
    return out


def main():
    if len(sys.argv) not in (2, 3):
        sys.exit(__doc__)
    work = Path(sys.argv[1]).expanduser().resolve()
    repo = Path(sys.argv[2] if len(sys.argv) == 3 else "~/Developer/outbreak-decomp/repos/Outbreak-decomp").expanduser()
    games, rows = outbreak_functions(repo), []
    for words, donors in compiled_functions(work).items():
        n = len(words)
        if n < EXACT_MIN or n not in games:
            continue
        arr, meta = games[n]
        diff = (arr != np.array(words, dtype=np.uint32)).sum(axis=1)
        limit = n // 10 if n >= NEAR_MIN else 0
        for i in np.nonzero(diff <= limit)[0]:
            game, target, gfn, addr = meta[i]
            for donor, file, fn, ccf in donors:
                rows.append({"donor_decomp": donor, "file": file, "function": fn, "compiler_flags": ccf,
                             "game": game, "target": target, "outbreak_function": gfn,
                             "outbreak_address": f"0x{addr:08X}", "instructions": n,
                             "match": "exact" if diff[i] == 0 else "near", "words_differing": int(diff[i])})
    rows.sort(key=lambda r: (r["game"], r["outbreak_address"], r["match"], r["donor_decomp"], r["compiler_flags"]))
    write_tsv(ROOT / "data/outbreak-matches.tsv", rows, FIELDS)
    exact = {(r["game"], r["outbreak_address"]) for r in rows if r["match"] == "exact"}
    near = {(r["game"], r["outbreak_address"]) for r in rows if r["match"] == "near"} - exact
    print(f"outbreak: {len(rows)} rows; {len(exact)} Outbreak functions matched exactly, {len(near)} only near")


if __name__ == "__main__":
    main()
