#!/usr/bin/env python3
"""Compares the matched decomp.me PS2 scratches with Outbreak (File 1 and File 2) and adds what matches to
data/outbreak-matches.tsv.

    python3 -I tools/build/decompme_outbreak.py WORK [OUTBREAK_REPO]

Reads data/decompme/decompme-ps2-*.json (the browser download, whole or in parts). Every scratch is used, matched
or not: what decides is whether its code equals Outbreak's, and an unfinished scratch can still be exact or near
for Outbreak. It can run again as parts arrive: what an earlier run compiled is reused.
Each scratch (its context, then its source) is compiled with its own compiler and flags, and an ee-gcc scratch also
with Outbreak's two library settings (ee-gcc2.96 -O2 -G0; ee-gcc2.9-991111-01 assembled with 2.96's as, -O2 -G0).
ee-gcc runs in the Lima VM, so WORK must be a folder the VM sees (on this Mac, under ~/Developer/outbreak-decomp);
Metrowerks runs on the Mac through the Outbreak decomp's wibo, as its build does. Compilers we don't have are
skipped and counted. Every compiled function is compared with Outbreak's splat asm, read-only, the way
tools/crossmatch/outbreak.py does: exact (3+ instructions, every masked word equal) or near (8+, at most one word in
ten different). Rows from an earlier run of this script are replaced; the cross-match's rows are kept.
"""
import csv
import gzip
import hashlib
import json
import os
import shlex
import subprocess
import sys
from collections import Counter, defaultdict
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

import numpy as np

HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[1]
sys.path.insert(0, str(HERE))
sys.path.insert(0, str(ROOT / "tools/crossmatch"))
import upstream  # noqa: E402
from outbreak import EXACT_MIN, FIELDS, NEAR_MIN, outbreak_functions  # noqa: E402

GCC = ROOT / "tools/compilers"
OUTBREAK_SETTINGS = [("ee-gcc2.96", "-O2 -G0"), ("ee-gcc2.9-991111-01+as210", "-O2 -G0")]
TAG = "decomp.me/"
TIME_LIMIT = 60


def scratches():
    data = []
    for path in sorted((ROOT / "data/decompme").glob("decompme-ps2-*.json*")):   # the whole file or its parts
        if "complete" not in path.name:
            data += json.loads(gzip.open(path).read() if path.suffix == ".gz" else path.read_text())
    seen, out = set(), []
    for s in data:
        text = (s.get("context") or "") + "\n" + (s.get("source") or "")
        key = hashlib.sha1(f"{s.get('compiler')}|{s.get('flags')}|{text}".encode()).hexdigest()
        if key not in seen:               # the same scratch forked many times
            seen.add(key)
            out.append((s, text))
    return out


def compile_all(work, repo):
    mw_root = repo / "tools/compilers"
    sys.path.insert(0, str(repo / "tools"))
    import mwo_sections  # noqa: E402  (the Outbreak decomp's own section renamer, used read-only)
    (work / "src").mkdir(parents=True, exist_ok=True)
    (work / "obj").mkdir(exist_ok=True)
    gcc_lines, mw_jobs, missing, plan = [], [], Counter(), []
    for s, text in scratches():
        src = work / "src" / f"{s['slug']}.c"
        src.write_text(text)
        cc, flags = s.get("compiler") or "", s.get("flags") or ""
        variants = [(cc, flags)] + (OUTBREAK_SETTINGS if cc.startswith("ee-gcc") else [])
        for vcc, vflags in dict.fromkeys(variants):
            obj = work / "obj" / f"{s['slug']}__{hashlib.sha1((vcc + vflags).encode()).hexdigest()[:8]}.o"
            if obj.exists() or obj.with_name(obj.name + ".log").exists():   # compiled (or tried) on an earlier run
                plan.append((s, vcc, vflags, obj))
                continue
            if vcc.startswith("ee-gcc"):
                base = vcc.removesuffix("+as210")
                if not (GCC / base).exists():
                    missing[vcc] += 1
                    continue
                pre = [f"-B{GCC}/ee-gcc2.96/ee/bin/"] if vcc.endswith("+as210") else []
                cmd = ["timeout", str(TIME_LIMIT), f"{GCC}/{base}/bin/ee-gcc", *pre, "-c", *vflags.split(),
                       "-ffunction-sections", f"-idirafter{ROOT}/upstream/gcc-2.95.3/ginclude", "-o", str(obj), str(src)]
                gcc_lines.append(" ".join(shlex.quote(a) for a in cmd) + f" > {shlex.quote(str(obj))}.log 2>&1")
            elif vcc.startswith("mwcps2-"):
                if not (mw_root / vcc / "mwccps2.exe").exists():
                    missing[vcc] += 1
                    continue
                mw_jobs.append((vcc, vflags, src, obj))
            else:
                missing[vcc or "(none)"] += 1
                continue
            plan.append((s, vcc, vflags, obj))
    if gcc_lines:
        if not str(work).startswith(str(Path.home() / "Developer/outbreak-decomp")):
            sys.exit("WORK must be under ~/Developer/outbreak-decomp: the ee-gcc VM only sees that folder")
        # the compilers live in this repository, which the VM can't see: copy them into WORK
        (work / "compilers").mkdir(parents=True, exist_ok=True)
        for base in {l.split("/bin/ee-gcc")[0].rsplit("/", 1)[-1] for l in gcc_lines} | {"ee-gcc2.96"}:
            if not (work / "compilers" / base).exists():
                subprocess.run(["cp", "-R", str(GCC / base), str(work / "compilers" / base)], check=True)
        (work / "ginclude").exists() or subprocess.run(
            ["cp", "-R", str(ROOT / "upstream/gcc-2.95.3/ginclude"), str(work / "ginclude")], check=True)
        lines = [l.replace(str(GCC), str(work / "compilers")).replace(f"{ROOT}/upstream/gcc-2.95.3/ginclude",
                                                                     str(work / "ginclude")) for l in gcc_lines]
        (work / "jobs.txt").write_text("\0".join(lines))
        subprocess.run(["limactl", "shell", upstream.VM, "--", "sh", "-c",
                        f"xargs -0 -P4 -n1 sh -c < {shlex.quote(str(work / 'jobs.txt'))}"])

    def mw(job):
        vcc, vflags, src, obj = job
        raw = obj.with_suffix(".raw.o")
        r = subprocess.run([str(mw_root / "wibo"), str(mw_root / vcc / "mwccps2.exe"), "-c", *vflags.split(),
                            "-nostdinc", "-o", str(raw), str(src)], capture_output=True, text=True, timeout=120,
                           env=dict(os.environ, MWCIncludes="."), cwd=str(work))
        if r.returncode == 0 and raw.exists():
            mwo_sections.rename(raw, obj)
            raw.unlink()
    with ThreadPoolExecutor(4) as ex:
        list(ex.map(mw, mw_jobs))
    built = sum(1 for p in plan if p[3].exists())
    print(f"compile: {built} of {len(plan)} objects built; compilers we don't have: {dict(missing)}")
    return plan


def compare(plan, repo):
    games, rows = outbreak_functions(repo), []
    for s, vcc, vflags, obj in plan:
        if not obj.exists():
            continue
        for fn, words in upstream.object_functions(obj).items():
            n = len(words)
            if n < EXACT_MIN or n not in games:
                continue
            arr, meta = games[n]
            diff = (arr != np.array(words, dtype=np.uint32)).sum(axis=1)
            limit = n // 10 if n >= NEAR_MIN else 0
            for i in np.nonzero(diff <= limit)[0]:
                game, target, gfn, addr = meta[i]
                rows.append({"donor_decomp": TAG + s["slug"], "file": s.get("name") or "", "function": fn,
                             "compiler_flags": f"{vcc} {vflags}".strip(), "game": game, "target": target,
                             "outbreak_function": gfn, "outbreak_address": f"0x{addr:08X}", "instructions": n,
                             "match": "exact" if diff[i] == 0 else "near", "words_differing": int(diff[i])})
    path = ROOT / "data/outbreak-matches.tsv"
    kept = [r for r in csv.DictReader(open(path), delimiter="\t") if not r["donor_decomp"].startswith(TAG)]
    with open(path, "w", newline="") as f:
        w = csv.DictWriter(f, fieldnames=FIELDS, delimiter="\t", lineterminator="\n")
        w.writeheader()
        w.writerows(kept + rows)
    exact = {(r["game"], r["outbreak_address"]) for r in rows if r["match"] == "exact"}
    long_ = {(r["game"], r["outbreak_address"]) for r in rows if r["match"] == "exact" and r["instructions"] >= 10}
    print(f"decomp.me vs Outbreak: {len(rows)} rows; {len(exact)} Outbreak functions exact ({len(long_)} of 10+ "
          f"instructions)")


def main():
    if len(sys.argv) not in (2, 3):
        sys.exit(__doc__)
    work = Path(sys.argv[1]).expanduser().resolve()
    repo = Path(sys.argv[2] if len(sys.argv) == 3 else "~/Developer/outbreak-decomp/repos/Outbreak-decomp").expanduser()
    work.mkdir(parents=True, exist_ok=True)
    compare(compile_all(work, repo), repo)


if __name__ == "__main__":
    main()
