#!/usr/bin/env python3
"""Finds public PlayStation 2 decompilations on GitHub and downloads their source.

    python3 -I tools/downloader/ps2_decomps.py search     # data/searches/*.txt: candidate repositories
    python3 -I tools/downloader/ps2_decomps.py meta       # data/candidates.tsv: each candidate's details
    python3 -I tools/downloader/ps2_decomps.py classify   # data/classified.tsv, data/keep.txt: which are PS2 decomps
    python3 -I tools/downloader/ps2_decomps.py recheck    # reads dropped candidates' READMEs for missed PS2 decomps
    python3 -I tools/downloader/ps2_decomps.py clone      # decomps/OWNER__NAME: shallow source clones
    python3 -I tools/downloader/ps2_decomps.py index      # data/INDEX.md: what was downloaded
    python3 -I tools/downloader/ps2_decomps.py all        # all six in order

Needs the GitHub CLI (`gh`, signed in) and git. Run from the repository root. Downloaded code is only cloned and
read, never built or run. A verdict written by hand in data/classified.tsv (any reason not starting "auto:") always
wins over the heuristics; candidates the heuristics can't decide get the verdict "review" and are listed.
"""
import csv
import re
import shutil
import subprocess
import sys
import time
from collections import Counter
from pathlib import Path

ROOT = Path.cwd()
DATA = ROOT / "data"
SEARCHES = DATA / "searches"
DECOMPS = ROOT / "decomps"
MIN_FREE_GB = 30
# verdict -> (list in data/, folder): PS2 decomps, and two side collections kept apart from them: PS1 decomps (a
# different SDK, for a PS1 library later) and decomps for other consoles that carry CRI's ADX/Sofdec C (more versions)
GROUPS = {"keep": ("keep.txt", DECOMPS), "keep-ps1": ("keep-ps1.txt", DECOMPS / "ps1"),
          "keep-cri": ("keep-cri.txt", DECOMPS / "cri")}

DISC_CODES = ["SLUS", "SLES", "SCUS", "SCES", "SLPM", "SLPS", "SCPS", "SLKA", "SCKA", "SLAJ"]
FRANCHISES = ["sly cooper", "jak", "ratchet", "kingdom hearts", "final fantasy", "metal gear", "silent hill",
              "devil may cry", "okami", "persona", "shin megami", "tekken", "soul calibur", "gran turismo", "burnout",
              "need for speed", "tony hawk", "spyro", "crash bandicoot", "klonoa", "ape escape", "dragon quest",
              "xenosaga", "onimusha", "resident evil", "biohazard", "zone of the enders", "god of war", "sonic",
              "simpsons", "monster hunter", "dragon ball", "harry potter", "spider-man", "star wars", "grand theft auto",
              "midnight club", "katamari", "ico", "shadow of the colossus", "dark cloud", "rogue galaxy", "suikoden",
              "tales of", "ys", "armored core", "ace combat", "ridge racer", "digimon", "yu-gi-oh", "naruto"]
REPO_QUERIES = (["ps2 decomp", "ps2 decompilation", "ps2 decompiled", "playstation 2 decomp",
                 "playstation 2 decompilation", "matching decompilation ps2", "ps2 matching decomp",
                 "topic:ps2 topic:decompilation", "topic:ps2 topic:decomp", "topic:playstation2 topic:decompilation",
                 "topic:ps2-decomp", "ee-gcc decomp", "mwcps2 decomp", "splat ps2",
                 "emotion engine decompilation", "\"PlayStation 2\" decompilation in:readme"]
                + [f"{code} decomp" for code in DISC_CODES]
                + [f"{game} decomp ps2" for game in FRANCHISES])
CODE_QUERIES = (['"platform: ps2" extension:yaml', '"platform: ps2" extension:yml', "mwccps2 extension:py",
                 '"ee-gcc" extension:py', '"ee-gcc" filename:Makefile', "mwccps2 filename:Makefile",
                 "mwccps2 extension:mk", '"ee-gcc" extension:mk', '"ee-gcc" extension:toml', "mwccps2 extension:toml",
                 '"mips-linux-gnu-" "r5900"', '"-march=r5900"', '"ee-as" filename:Makefile']
                # splat configs whose target is a PS2 disc's executable (SLUS_203.12 and so on)
                + [f'"{code}_" "target_path" extension:yaml' for code in DISC_CODES])
# a README that shows a PS2 decomp's build: a disc executable name, a PS2 compiler or splat's ps2 platform
README_PS2 = re.compile(r"\b(" + "|".join(DISC_CODES) + r")[-_]\d{3}\.?\d{2}|ee-gcc|mwccps2|platform: ps2|"
                        r"emotion engine|\bps2\b|playstation ?2", re.I)
README_DECOMP = re.compile(r"matching decomp|decompilation|decomp\b|byte[- ]for[- ]byte|byte[- ]identical|"
                           r"\bsplat\b|\bobjdiff\b|\bm2c\b", re.I)
README_NOT = re.compile(r"static recompil|\brecomp(iled|ilation)?\b|emulator", re.I)

PS2 = re.compile(r"\bps2\b|playstation ?2|\b(" + "|".join(DISC_CODES) + r")[-_ ]?\d", re.I)
DECOMP = re.compile(r"decomp|decompil|matching", re.I)
NOT_DECOMP = [(re.compile(r"recomp|static recompil", re.I), "static recompilation, not a decomp"),
              (re.compile(r"\bemulat|\bpcsx2\b|\bps2sdk\b|homebrew|\bsdk\b(?!.*decomp)", re.I), "emulator, SDK or homebrew"),
              (re.compile(r"\btool(s|kit)?\b|\bplugin\b|ghidra|ida pro|\bskill", re.I), "tool, toolchain or AI skill"),
              (re.compile(r"\bmod\b|rom ?hack|randomi[sz]er|trainer|cheat", re.I), "mod or ROM hack"),
              (re.compile(r"\bawesome\b|\blist of\b|catalog", re.I), "list or catalog")]
CANDIDATE_FIELDS = ["query", "full_name", "fork", "parent", "size_kb", "stars", "pushed", "archived", "license",
                    "branch", "lang", "description"]


def gh(args, quiet=True):
    """Output of a `gh` command, or "" when it fails (rate limits are waited out once)."""
    for attempt in range(2):
        r = subprocess.run(["gh", *args], capture_output=True, text=True)
        if r.returncode == 0:
            return r.stdout
        if "rate limit" in r.stderr.lower() and attempt == 0:
            time.sleep(65)
            continue
        if not quiet:
            sys.stderr.write(r.stderr[-300:])
        return ""
    return ""


def read_tsv(path):
    return list(csv.DictReader(open(path), delimiter="\t")) if path.exists() else []


def write_tsv(path, fields, rows):
    path.parent.mkdir(parents=True, exist_ok=True)
    with open(path, "w", newline="") as f:
        w = csv.DictWriter(f, fieldnames=fields, delimiter="\t", extrasaction="ignore", lineterminator="\n")
        w.writeheader()
        w.writerows(rows)


def search():
    """Repository and code searches; each search's hits are kept in data/searches so a run only adds."""
    SEARCHES.mkdir(parents=True, exist_ok=True)
    found = {}
    for q in REPO_QUERIES:
        for page in (1, 2, 3):
            out = gh(["api", "-X", "GET", "search/repositories", "-f", f"q={q} fork:false", "-f", "per_page=100",
                      "-f", f"page={page}", "-q", ".items[].full_name"])
            names = out.split()
            found.update({n: q for n in names if n not in found})
            time.sleep(2)
            if len(names) < 100:
                break
    for q in CODE_QUERIES:
        for page in range(1, 11):
            names = gh(["api", "-X", "GET", "search/code", "-f", f"q={q}", "-f", "per_page=100", "-f",
                        f"page={page}", "-q", ".items[].repository.full_name"]).split()
            found.update({n: "code: " + q for n in names if n not in found})
            time.sleep(7)                  # the code search allows about ten requests a minute
            if len(names) < 100:
                break
    old = {l.split("\t")[0]: l.split("\t")[1] for l in (SEARCHES / "found.tsv").read_text().splitlines()[1:]
           } if (SEARCHES / "found.tsv").exists() else {}
    new = {n: q for n, q in found.items() if n not in old}
    merged = {**old, **found}
    (SEARCHES / "found.tsv").write_text("repo\tquery\n" + "".join(f"{n}\t{q}\n" for n, q in sorted(merged.items())))
    print(f"search: {len(found)} hits this run, {len(new)} new; {len(merged)} candidates in all")


def meta():
    """Details of every candidate not yet in data/candidates.tsv."""
    found = read_tsv(SEARCHES / "found.tsv")
    rows = {r["full_name"]: r for r in read_tsv(DATA / "candidates.tsv")}
    todo = [r for r in found if r["repo"] not in rows]
    jq = ('[.full_name, .fork, (.parent.full_name // ""), .size, .stargazers_count, .pushed_at[0:10], .archived, '
          '(.license.spdx_id // ""), .default_branch, (.language // ""), (.description // "" | gsub("[\\t\\n]"; " "))]'
          ' | @tsv')
    for r in todo:
        out = gh(["api", f"repos/{r['repo']}", "-q", jq]).rstrip("\n")
        if not out:
            continue
        values = out.split("\t")
        rows[values[0]] = dict(zip(CANDIDATE_FIELDS, [r["query"], *values]))
    write_tsv(DATA / "candidates.tsv", CANDIDATE_FIELDS, sorted(rows.values(), key=lambda r: r["full_name"].lower()))
    print(f"meta: {len(todo)} looked up; {len(rows)} candidates with details")


def code_hits():
    """(splat, compiler): repositories whose code search hit a splat config for a PS2 disc, and those whose hit was a PS2
    compiler or flag."""
    hits = [r for r in read_tsv(SEARCHES / "found.tsv") if r["query"].startswith("code: ")]
    # only splat's ps2 platform proves PS2: PS1 discs use the same codes (SLUS, SCUS...), so a disc-code hit is weak
    splat = {r["repo"] for r in hits if "platform: ps2" in r["query"] or r["query"] == "code: earlier run"}
    return splat, {r["repo"] for r in hits} - splat


def verdict(r, splat, compiler_hits, names):
    """(verdict, reason) for a candidate without a hand verdict."""
    text = f"{r['full_name']} {r['description']}"
    if r["fork"] == "true" and r["parent"] in names:
        return "drop", "auto: fork of a listed repository"
    if int(r["size_kb"] or 0) < 20:
        return "drop", "auto: empty or near-empty"
    for rx, why in NOT_DECOMP:
        if rx.search(text) and not (DECOMP.search(text) and rx.pattern.startswith(r"\btool")):
            return "drop", "auto: " + why
    # only a splat config for a PS2 disc proves it; a PS2 compiler flag alone also matches homebrew, emulators and ports
    if r["full_name"] in splat and DECOMP.search(text + " " + r["full_name"]):
        return "keep", "auto: PS2 decomp (splat config for a PS2 disc)"
    if r["full_name"] in splat or (PS2.search(text) and DECOMP.search(text)):
        return "review", "auto: likely a PS2 decomp; check the README"
    if DECOMP.search(text) and r["full_name"] in compiler_hits:
        return "review", "auto: decomp with a PS2 compiler config; check the README"
    return "drop", "auto: not a PS2 game decomp"


def game_name(r):
    desc = re.sub(r"(?i)\b(a |an |the )?(matching |work[- ]in[- ]progress )?(decompilation|decomp)( project)?( of| for)?\b",
                  "", r["description"]).strip(" .:-") or r["full_name"].split("/")[1]
    return desc[:80]


def read_list(name):
    path = DATA / name
    return {l.split("\t")[0]: l.split("\t")[1] for l in path.read_text().splitlines() if "\t" in l} \
        if path.exists() else {}


def classify():
    cands = read_tsv(DATA / "candidates.tsv")
    hand = {r["repo"]: r for r in read_tsv(DATA / "classified.tsv") if not r["reason"].startswith("auto:")}
    (splat, compiler_hits), names = code_hits(), {r["full_name"] for r in cands}
    out = []
    for r in cands:
        v, why = (hand[r["full_name"]]["verdict"], hand[r["full_name"]]["reason"]) if r["full_name"] in hand \
            else verdict(r, splat, compiler_hits, names)
        out.append({"repo": r["full_name"], "verdict": v, "reason": why})
    for v, (listname, _) in GROUPS.items():
        known = read_list(listname)
        lst = {o["repo"]: known.get(o["repo"]) or game_name(next(r for r in cands if r["full_name"] == o["repo"]))
               for o in out if o["verdict"] == v}
        (DATA / listname).write_text("".join(f"{n}\t{g}\n" for n, g in sorted(lst.items(), key=lambda x: x[0].lower())))
    write_tsv(DATA / "classified.tsv", ["repo", "verdict", "reason"], out)
    counts = Counter(o["verdict"] for o in out)
    print(f"classify: {dict(counts)}")
    for o in out:
        if o["verdict"] == "review":
            print(f"  review: {o['repo']}")


README_STRONG = re.compile(r"\b(" + "|".join(DISC_CODES) + r")[-_]\d{3}\.?\d{2}|ee-gcc|mwccps2|platform: ps2|"
                           r"emotion engine|\br5900\b", re.I)
RECHECK_SKIP = ("fork", "empty", "recompil", "other platform", "mod or rom", "list or catalog")


def recheck():
    """Reads the README of every dropped or undecided candidate and keeps those that show a PS2 decomp's build (a
    disc executable, a PS2 compiler, splat's ps2 platform) and call themselves a decompilation. The verdict is written
    with the reason "recheck: ...", which classify keeps like a hand verdict; check the printed list by hand."""
    rows = read_tsv(DATA / "classified.tsv")
    cands = {r["full_name"]: r for r in read_tsv(DATA / "candidates.tsv")}
    flipped = []
    for r in rows:
        why = r["reason"].lower()
        if r["verdict"] == "keep" or why.startswith("recheck:") or any(s in why for s in RECHECK_SKIP):
            continue
        readme = gh(["api", f"repos/{r['repo']}/readme", "-H", "Accept: application/vnd.github.raw"])[:60000]
        text = readme + " " + cands.get(r["repo"], {}).get("description", "")
        if README_STRONG.search(text) and README_DECOMP.search(text) and not README_NOT.search(text[:3000]):
            r["verdict"], r["reason"] = "keep", "recheck: README shows a PS2 decomp build"
            flipped.append(r["repo"])
    write_tsv(DATA / "classified.tsv", ["repo", "verdict", "reason"], rows)
    print(f"recheck: {len(flipped)} dropped candidates kept after reading their README")
    for n in flipped:
        print(f"  {n}: {cands.get(n, {}).get('description', '')[:90]}")


def free_gb():
    return shutil.disk_usage(ROOT).free / 1e9


def clone():
    """Shallow, source-only clones of every kept repository not yet downloaded."""
    DECOMPS.mkdir(exist_ok=True)
    status = {r["repo"]: r for r in read_tsv(DATA / "clone-status.tsv")}
    env = {"GIT_LFS_SKIP_SMUDGE": "1", "GIT_TERMINAL_PROMPT": "0", "PATH": "/usr/bin:/bin:/usr/local/bin:/opt/homebrew/bin"}
    keep = [(name, folder) for listname, folder in GROUPS.values() for name in read_list(listname)]
    done = failed = 0
    for name, folder in keep:
        folder.mkdir(parents=True, exist_ok=True)
        dest = folder / name.replace("/", "__")
        if dest.exists():
            continue
        if free_gb() < MIN_FREE_GB:
            sys.exit(f"clone: stopped, under {MIN_FREE_GB} GB free")
        r = subprocess.run(["git", "clone", "-q", "--depth", "1", "--filter=blob:limit=2m", "--single-branch",
                            f"https://github.com/{name}", str(dest)], capture_output=True, text=True, env=env)
        ok = r.returncode == 0 and dest.exists()
        removed = 0
        if ok:   # disc images and executables don't belong in a source collection
            for f in dest.rglob("*"):
                if f.is_file() and ".git" not in f.parts and f.suffix.lower() in (".iso", ".elf", ".bin", ".img", ".cso", ".chd"):
                    if f.stat().st_size > 1_000_000:
                        f.unlink()
                        removed += 1
        status[name] = {"status": "OK" if ok else "FAILED", "repo": name,
                        "note": f"removed {removed} binaries" if removed else ("" if ok else r.stderr.strip()[-200:])}
        done += ok
        failed += not ok
    write_tsv(DATA / "clone-status.tsv", ["status", "repo", "note"], sorted(status.values(), key=lambda r: r["repo"]))
    print(f"clone: {done} new, {failed} failed; {free_gb():.0f} GB free")


LIB = {"Sony SDK": re.compile(r"(^|/)(sce|libkernl|libgraph|libdma|libpad|libmc|libcdvd|sifrpc|libvu0|libipu)(/|\.|_)", re.I),
       "CRI": re.compile(r"(^|/)(cri|adx|sofdec|sfd|mwsf|criware)", re.I),
       "libc": re.compile(r"(^|/)(libc|newlib|libgcc|msl)(/|_|\.)", re.I)}
CC = {"ee-gcc": re.compile(r"ee-gcc|ee_gcc|ee-cc", re.I), "Metrowerks": re.compile(r"mwccps2|metrowerks|mwcc", re.I),
      "SN": re.compile(r"\bsn(ps2|cc|ld)|ps2cc|snsys", re.I)}


def index():
    cands = {r["full_name"]: r for r in read_tsv(DATA / "candidates.tsv")}
    status = {r["repo"]: r for r in read_tsv(DATA / "clone-status.tsv")}
    keep = [l.split("\t") for l in (DATA / "keep.txt").read_text().splitlines() if "\t" in l]
    rows, missing, total = [], [], 0
    for name, game in keep:
        d = DECOMPS / name.replace("/", "__")
        if not d.exists():
            missing.append((game, name, status.get(name, {}).get("note") or "not cloned"))
            continue
        files = [f for f in d.rglob("*") if f.is_file() and ".git" not in f.parts]
        size = sum(f.stat().st_size for f in files)
        total += size
        cfiles = [str(f.relative_to(d)) for f in files if f.suffix == ".c"]
        text = ""
        for f in [*d.glob("*.py"), *d.glob("Makefile*"), *d.glob("*.yaml"), *list(d.glob("config/**/*.yaml"))[:5],
                  *list(d.glob("*.md"))[:3]]:
            text += f.read_text(errors="ignore")[:20000]
        m = cands.get(name, {})
        rows.append((game, name, m.get("license", ""), m.get("stars", ""), m.get("pushed", ""), size, len(cfiles),
                     ", ".join(k for k, rx in CC.items() if rx.search(text)) or "?",
                     ", ".join(k for k, rx in LIB.items() if any(rx.search(p) for p in cfiles)) or "—"))
    rows.sort(key=lambda r: r[0].lower())
    out = ["# PS2 decomps", "",
           f"{len(rows)} public PlayStation 2 decompilations, cloned as source only (shallow; files over 2 MB and Git "
           f"LFS skipped), {total / 1e9:.1f} GB on disk in `decomps/`. `classified.tsv` gives the verdict and reason "
           f"for each of the {len(cands)} candidates. Regenerate with `tools/downloader/ps2_decomps.py all`.", "",
           "Library code = C files under Sony SDK, CRI or libc/libgcc folders: a hint for the shared library "
           "collection, not a match.", "",
           "| Game | Repository | Licence | Stars | Last push | Size | C files | Compilers | Library code |",
           "|---|---|---|---|---|---|---|---|---|"]
    out += [f"| {g} | [{n}](https://github.com/{n}) | {lic} | {st} | {pu} | {sz / 1e6:.0f} MB | {nc} | {cc} | {lb} |"
            for g, n, lic, st, pu, sz, nc, cc, lb in rows]
    for v, title, note in (("keep-ps1", "PS1 decomps", "Kept apart: PS1 games use Sony's PsyQ libraries, not the "
                            "PS2's, so these seed a PS1 library later rather than this one."),
                           ("keep-cri", "Other consoles with CRI code", "GameCube, Dreamcast, Xbox and other decomps "
                            "whose C includes CRI's ADX/Sofdec: other versions of the same middleware.")):
        listname, folder = GROUPS[v]
        side = read_list(listname)
        if not side:
            continue
        out += ["", f"## {title}", "", note, "", "| Game | Repository | Size |", "|---|---|---|"]
        for name, game in sorted(side.items(), key=lambda x: x[1].lower()):
            d = folder / name.replace("/", "__")
            size = sum(f.stat().st_size for f in d.rglob("*") if f.is_file() and ".git" not in f.parts) \
                if d.exists() else 0
            out.append(f"| {game} | [{name}](https://github.com/{name}) | "
                       f"{f'{size / 1e6:.0f} MB' if d.exists() else 'not downloaded'} |")
    if missing:
        out += ["", "## Not downloaded", "", "| Game | Repository | Why |", "|---|---|---|"]
        out += [f"| {g} | {n} | {why} |" for g, n, why in missing]
    (DATA / "INDEX.md").write_text("\n".join(out) + "\n")
    libs = Counter(l for r in rows for l in r[8].split(", "))
    print(f"index: {len(rows)} decomps, {total / 1e9:.1f} GB, {len(missing)} not downloaded; library code {dict(libs)}")


STEPS = {"search": search, "meta": meta, "classify": classify, "recheck": recheck, "clone": clone, "index": index}


def main():
    steps = sys.argv[1:] or ["all"]
    for s in (list(STEPS) if steps == ["all"] else steps):
        if s not in STEPS:
            sys.exit(f"unknown step {s}; one of {', '.join(STEPS)} or all")
        STEPS[s]()


if __name__ == "__main__":
    main()
