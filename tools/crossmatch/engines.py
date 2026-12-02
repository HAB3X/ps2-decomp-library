#!/usr/bin/env python3
"""Finds game-engine code that two or more games share: compiles every C file of the decomps in a studio group and
lists the functions whose code is identical across games.

    python3 -I tools/crossmatch/engines.py compile GROUP WORK
    python3 -I tools/crossmatch/engines.py match GROUP WORK    # data/engines/<group>-shared.tsv

Groups are rows of data/engines/groups.tsv (group, decomp, compilers, flags; the decomp's include folders and
defines come from data/crossmatch/build-configs.tsv when it has a row). WORK must be a folder the ee-gcc VM sees.
A file with its own `// cc:` line is compiled with that; the others with the group row's compilers and flags.
Functions are signed with relocated fields hidden (tools/build/upstream.py), so two signatures are equal exactly
when the code is equal up to where the linker puts things.

A function counts as shared when the same signature appears in two or more different games, and either it has
the same name in both or it is at least MIN_ANON instructions long (short code with different names is often
equal by chance: `return 0;`). Library functions (Sony SDK, CRI, libc...) are left out: they belong in
ps2-decomp-library. Every size is kept otherwise.
"""
import csv
import sys
from collections import defaultdict
from pathlib import Path

HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE))
sys.path.insert(0, str(HERE.parent / "build"))
sys.path.insert(0, str(HERE.parent / "catalog"))
import upstream  # noqa: E402
from common import COMPILERS, EEGCC, ROOT, decomp_dir  # noqa: E402
from crossmatch import (ASM_LINE, CC_LINE, SYSTEM_HEADERS, command, copy_sources, header_index,  # noqa: E402
                        resolved_includes, run_batch, signature, slug, variant_dir)
from library_functions import library_of  # noqa: E402

GROUPS = ROOT / "data/engines/groups.tsv"
OUT = ROOT / "data/engines"
MIN_ANON = 8
SKIP_DIRS = {"lib", "libs", "sdk", "sce", "cri", "libc", "newlib", "libgcc", "zlib", "rw", "renderware", "irx",
             "tools", "test", "tests", "build", "asm", "expected"}


def group_rows(group):
    rows = [r for r in csv.DictReader(open(GROUPS), delimiter="\t") if r["group"] == group]
    if not rows:
        sys.exit(f"no group {group!r} in {GROUPS}")
    cfgs = {r["decomp"]: r for r in csv.DictReader(open(ROOT / "data/crossmatch/build-configs.tsv"), delimiter="\t")}
    out = []
    for r in rows:
        c = cfgs.get(r["decomp"], {})
        out.append({"decomp": r["decomp"], "game": r["game"], "compilers": r["compilers"].split(","),
                    "flags": r["flags"],
                    "includes": (c.get("includes") or "include;src;.").split(";"),
                    "defines": (c.get("defines") or "").split()})
    return out


def game_files(decomp):
    root = decomp_dir(decomp)
    for p in sorted(root.rglob("*.c")):
        rel = p.relative_to(root)
        if ".git" in rel.parts or SKIP_DIRS & {x.lower() for x in rel.parts[:-1]}:
            continue
        yield rel.as_posix()


def plan(work, rows):
    jobs = []
    for cfg in rows:
        root = decomp_dir(cfg["decomp"])
        for file in game_files(cfg["decomp"]):
            text = (root / file).read_text(errors="replace")[:400]
            m = CC_LINE.search(text)
            variants = [(m.group(1), m.group(2).strip() or cfg["flags"])] if m else \
                [(c, cfg["flags"]) for c in cfg["compilers"]]
            for cc, flags in variants:
                if cc not in EEGCC:
                    continue
                obj = work / "obj" / variant_dir(cc, flags) / slug(cfg["decomp"]) / (file + ".o")
                jobs.append((cfg["decomp"], file, cc, flags, True, work / "src" / slug(cfg["decomp"]) / file, obj))
    return jobs


def compile_group(group, work):
    rows = group_rows(group)
    jobs = plan(work, rows)
    copy_sources(work, jobs)
    for cc in EEGCC:
        if not (work / "compilers" / cc).exists():
            import shutil
            shutil.copytree(COMPILERS / cc, work / "compilers" / cc, symlinks=True)
    for src, dst in SYSTEM_HEADERS.items():
        if not (work / dst).exists():
            import shutil
            shutil.copytree(src, work / dst)
    cfgs, indexes, lines = {r["decomp"]: r for r in rows}, {}, []
    for decomp, file, cc, flags, own, src, obj in jobs:
        if obj.exists() or obj.with_suffix(".o.log").exists():
            continue
        obj.parent.mkdir(parents=True, exist_ok=True)
        root = work / "src" / slug(decomp)
        if decomp not in indexes:
            indexes[decomp] = header_index(root)
        lines.append(command(work, cfgs[decomp], cc, flags, src, obj, resolved_includes(root, file, indexes[decomp])))
    run_batch(work, lines)
    for r in rows:
        mine = [j for j in jobs if j[0] == r["decomp"]]
        print(f"compile: {r['game']}: {sum(j[6].exists() for j in mine)} of {len(mine)} objects", flush=True)


def match_group(group, work):
    rows = group_rows(group)
    games = {r["decomp"]: r["game"] for r in rows}
    sigs = defaultdict(lambda: defaultdict(set))       # signature -> game -> {(decomp, file, name, cc flags, n)}
    for decomp, file, cc, flags, own, src, obj in plan(work, rows):
        if not obj.exists():
            continue
        for fn, words in upstream.object_functions(obj).items():
            if words and not library_of(fn, file, "ps2"):
                sigs[signature(words)][games[decomp]].add((decomp, file, fn, f"{cc} {flags}", len(words)))
    out = []
    for sig, per in sigs.items():
        if len(per) < 2:
            continue
        names = {fn for hits in per.values() for _, _, fn, _, _ in hits}
        n = next(iter(next(iter(per.values()))))[4]
        if len(names) > 1 and n < MIN_ANON and not any(
                all(any(h[2] == fn for h in hits) for hits in per.values()) for fn in names):
            continue
        for game, hits in sorted(per.items()):
            for decomp, file, fn, ccf, n in sorted(hits):
                out.append({"signature": sig, "instructions": n, "games": len(per), "game": game, "decomp": decomp,
                            "file": file, "function": fn, "compiler_flags": ccf})
    OUT.mkdir(parents=True, exist_ok=True)
    path = OUT / f"{group}-shared.tsv"
    fields = ["signature", "instructions", "games", "game", "decomp", "file", "function", "compiler_flags"]
    with open(path, "w", newline="") as f:
        w = csv.DictWriter(f, fieldnames=fields, delimiter="\t", lineterminator="\n")
        w.writeheader()
        w.writerows(sorted(out, key=lambda r: (-r["games"], r["signature"], r["game"])))
    shared = {r["signature"] for r in out}
    pairs = defaultdict(int)
    for sig in shared:
        g = sorted(sigs[sig])
        for i, a in enumerate(g):
            for b in g[i + 1:]:
                pairs[(a, b)] += 1
    print(f"{group}: {len(shared)} shared functions -> {path.relative_to(ROOT)}")
    for (a, b), k in sorted(pairs.items(), key=lambda kv: -kv[1]):
        print(f"  {a} + {b}: {k}")


def main():
    if len(sys.argv) != 4 or sys.argv[1] not in ("compile", "match"):
        sys.exit(__doc__)
    group, work = sys.argv[2], Path(sys.argv[3]).expanduser().resolve()
    work.mkdir(parents=True, exist_ok=True)
    (compile_group if sys.argv[1] == "compile" else match_group)(group, work)


if __name__ == "__main__":
    main()
