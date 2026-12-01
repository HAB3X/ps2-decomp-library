#!/usr/bin/env python3
"""Compiles every decomp's library C and finds the library functions that compile to identical code in 2+ decomps.

    python3 -I tools/crossmatch/configs.py               # first: data/crossmatch/build-configs.tsv
    python3 -I tools/crossmatch/crossmatch.py compile WORK
    python3 -I tools/crossmatch/crossmatch.py match WORK  # data/crossmatch/matches.tsv, decomp-results.tsv, SUMMARY.md

WORK must be a folder the ee-gcc VM can see. Only files holding catalogued library functions (Sony SDK, libc, libgcc,
libm, zlib) are compiled, with the decomp's own compiler(s) from build-configs.tsv and with Outbreak's two library
compilers. The decomp's headers are copied alongside; INCLUDE_ASM lines are blanked, since the asm they include isn't
in the repositories. Each function is signed with its relocated fields hidden (tools/build/upstream.py), so a
signature is equal exactly when the code is equal up to where the linker puts things.

Matching runs per function: the compiler setting shared by the most decomps forms one version, then the next among
the rest, and so on. A decomp whose compiler is a guess or one of several candidates joins whichever of its tries
agrees with the most others. Versions with 2+ decomps are proven; the rest are versions only one decomp has.
"""
import hashlib
import os
import re
import shlex
import shutil
import struct
import subprocess
import sys
from collections import Counter, defaultdict
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))   # -I leaves the script's folder off the path
from common import (AS210, COMPILERS, GINCLUDE, LIBRARIES, LIB_FLAGS, OUT, OUTBREAK, ROOT, VM,  # noqa: E402
                    decomp_dir, library_files, read_configs, upstream, write_tsv)
from configs import EEGCC, SKIP  # noqa: E402

HEADERS = {".h", ".hh", ".hpp", ".inc", ".inl", ".def"}
ASM_LINE = re.compile(r"^\s*(INCLUDE_ASM|INCLUDE_RODATA|GLOBAL_ASM|#\s*pragma\s+GLOBAL_ASM)\b.*$", re.M)
INCLUDE_LINE = re.compile(r'^\s*#\s*include\s*[<"]([^>"]+)[>"]', re.M)
SYSTEM_HEADERS = {GINCLUDE: "ginclude", ROOT / "upstream/newlib-1.9.0/libc/include": "newlib-include",
                  ROOT / "tools/build/support/newlib": "newlib-support", Path(__file__).parent / "support": "support"}
TIME_LIMIT = 90   # seconds per compile
CC_LINE = re.compile(r"^\s*//\s*cc:\s*(\S+)\s*(.*)$", re.M)


def slug(decomp):
    return decomp.replace("/", "__", 1)


def variant_dir(cc, flags):
    return f"{cc}_{flags.replace(' ', '')}"


def file_variants(cfg, text):
    """[(compiler, flags, own)]: the decomp's own settings for this file, then Outbreak's (own=False)."""
    m = CC_LINE.search(text[:400])
    if m:
        own = [(m.group(1), m.group(2).strip() or LIB_FLAGS)]
        own = [v for v in own if v[0] in EEGCC]     # e.g. ee-gcc3.2 lines: a compiler we don't have
    else:
        own = [(c, cfg["flags"]) for c in cfg["compilers"]]
    out = [(c, f, True) for c, f in own]
    out += [(c, f, False) for c, f in OUTBREAK if (c, f) not in own]
    return out


def plan(work):
    """[(decomp, file, compiler, flags, own, source in WORK, object)] for every library file and setting."""
    cfgs, out = read_configs(), []
    files = library_files()
    # Sony SDK files first, then libc, libgcc...: the task's order, so early results can be read mid-run
    order = sorted(files, key=lambda k: (min(LIBRARIES.index(lib) for lib in files[k].values()), k))
    for decomp, file in order:
        src = decomp_dir(decomp) / file
        if decomp not in cfgs or not src.is_file():
            continue
        text = src.read_text(errors="replace")
        for cc, flags, own in file_variants(cfgs[decomp], text):
            obj = work / "obj" / variant_dir(cc, flags) / slug(decomp) / (file + ".o")
            out.append((decomp, file, cc, flags, own, work / "src" / slug(decomp) / file, obj))
    return out


def copy_sources(work, jobs):
    """Each decomp's headers and its library files (INCLUDE_ASM blanked) into WORK/src."""
    for decomp in sorted({j[0] for j in jobs}):
        root, dst = decomp_dir(decomp), work / "src" / slug(decomp)
        done = dst / ".headers-copied"
        if not done.exists():
            for p in root.rglob("*"):
                rel = p.relative_to(root)
                if p.suffix.lower() in HEADERS and p.is_file() and not SKIP & {x.lower() for x in rel.parts[:-1]}:
                    (dst / rel).parent.mkdir(parents=True, exist_ok=True)
                    shutil.copyfile(p, dst / rel)
            dst.mkdir(parents=True, exist_ok=True)
            done.touch()
        for file in sorted({j[1] for j in jobs if j[0] == decomp and not (dst / j[1]).exists()}):
            (dst / file).parent.mkdir(parents=True, exist_ok=True)
            text = (root / file).read_text(errors="replace")
            (dst / file).write_text(ASM_LINE.sub("", text))


def header_index(root):
    """{header file name: [path relative to root]} over a decomp's copied headers."""
    out = defaultdict(list)
    for p in root.rglob("*"):
        if p.suffix.lower() in HEADERS:
            out[p.name].append(p.relative_to(root))
    return out


def resolved_includes(root, file, index):
    """Folders that make the file's #includes (and theirs, in turn) resolve: for a name found in several places, the
    copy nearest the including file. Fills in what the build files' -I flags and include/ folders don't cover."""
    dirs, seen, queue = [], set(), [Path(file)]
    while queue and len(seen) < 400:
        cur = queue.pop()
        if cur in seen:
            continue
        seen.add(cur)
        for name in INCLUDE_LINE.findall((root / cur).read_text(errors="replace")):
            hits = [h for h in index.get(Path(name).name, []) if str(h).endswith(name)]
            if not hits:
                continue
            near = max(hits, key=lambda h: (len(os.path.commonpath([str(h), str(cur)])), -len(h.parts)))
            d = Path(str(near)[:-len(name)] or ".")
            if d not in dirs:
                dirs.append(d)
            queue.append(near)
    return dirs


def command(work, cfg, cc, flags, src, obj, extra_dirs):
    base = cc.removesuffix(AS210)
    pre = [f"-B{work}/compilers/ee-gcc2.96/ee/bin/"] if cc.endswith(AS210) else []
    root = work / "src" / slug(cfg["decomp"])
    inc = [f"-I{root / d}" for d in [*cfg["includes"], *map(str, extra_dirs)]]
    # GCC's own headers and newlib's C library headers (the compiler builds come without them), after the decomp's
    system = [f"-idirafter{work}/{d}" for d in SYSTEM_HEADERS.values()]
    # a time limit: some catalogued files are whole-program decompiler dumps that cc1 takes hours over
    cmd = ["timeout", str(TIME_LIMIT), f"{work}/compilers/{base}/bin/ee-gcc", *pre, "-c", *flags.split(), "-ffunction-sections",
           *inc, *(f"-D{d}" for d in cfg["defines"]), *system, "-o", str(obj), str(src)]
    # from the decomp's folder: inline asm's `.include "include/labels.inc"` is relative to it
    return (f"cd {shlex.quote(str(root))} && " + " ".join(shlex.quote(a) for a in cmd)
            + f" > {shlex.quote(str(obj))}.log 2>&1")


def compile_all(work):
    jobs = plan(work)
    copy_sources(work, jobs)
    for cc in EEGCC:
        if not (work / "compilers" / cc).exists():
            shutil.copytree(COMPILERS / cc, work / "compilers" / cc, symlinks=True)
    for src, dst in SYSTEM_HEADERS.items():
        if not (work / dst).exists():
            shutil.copytree(src, work / dst)
    cfgs, indexes = read_configs(), {}

    def line(job):
        decomp, file, cc, flags, own, src, obj = job
        obj.parent.mkdir(parents=True, exist_ok=True)
        root = work / "src" / slug(decomp)
        if decomp not in indexes:
            indexes[decomp] = header_index(root)
        return command(work, cfgs[decomp], cc, flags, src, obj, resolved_includes(root, file, indexes[decomp]))

    files = library_files()
    top = lambda j: min(LIBRARIES.index(lib) for lib in files[(j[0], j[1])].values())   # noqa: E731
    todo = lambda js: [j for j in js if not (j[6].exists() or j[6].with_suffix(".o.log").exists())]   # noqa: E731
    for n, lib in enumerate(LIBRARIES):
        group = [j for j in jobs if top(j) == n]
        # a file that fails with its first compiler fails with the rest (same parser): only retry the ones that built
        first = {}
        for j in group:
            first.setdefault((j[0], j[1]), j)
        run_batch(work, [line(j) for j in todo(first.values())])
        rest = [j for j in group if j is not first[(j[0], j[1])] and first[(j[0], j[1])][6].exists()]
        run_batch(work, [line(j) for j in todo(rest)])
        built = sum(j[6].exists() for j in group)
        print(f"compile: {lib}: {sum(o[6].exists() for o in first.values())} of {len(first)} files compile; "
              f"{built} objects", flush=True)


def run_batch(work, lines):
    if not lines:
        return
    script = work / "jobs.txt"
    script.write_text("\0".join(lines))
    r = subprocess.run(["limactl", "shell", VM, "--", "sh", "-c", f"xargs -0 -P4 -n1 sh -c < {shlex.quote(str(script))}"])
    if r.returncode not in (0, 123):   # 123: some compiles failed, which their logs record
        sys.exit(f"compile: the VM batch stopped (exit {r.returncode})")


# --- matching -------------------------------------------------------------------------------------------------------

def signature(words):
    return hashlib.sha1(struct.pack(f"<{len(words)}I", *words)).hexdigest()[:16]


def first_error(log):
    if not log.exists():
        return ""
    lines = [x for x in log.read_text(errors="replace").splitlines() if "error" in x.lower() or "No such" in x]
    return re.sub(r"^.*/src/[^/]+/", "", lines[0])[:160] if lines else ""


def signed_functions(work):
    """{(library, function): {decomp: {(cc, flags): (signature, instructions)}}} over the decomps' own settings,
    and per-decomp compile results."""
    files, cfgs = library_files(), read_configs()
    sigs = defaultdict(lambda: defaultdict(dict))
    res = defaultdict(lambda: {"files": set(), "compiled": set(), "functions": set(), "signed": set(), "error": ""})
    for decomp, file, cc, flags, own, src, obj in plan(work):
        if not own:
            continue
        r = res[decomp]
        r["files"].add(file)
        wanted = files[(decomp, file)]
        r["functions"].update(wanted)
        if not obj.exists():
            r["error"] = r["error"] or first_error(obj.with_suffix(".o.log"))
            continue
        r["compiled"].add(file)
        for fn, words in upstream.object_functions(obj).items():
            if fn in wanted and words:
                sigs[(wanted[fn], fn)][decomp][(cc, flags)] = (signature(words), len(words))
                r["signed"].add(fn)
    for d, r in res.items():
        r["status"] = cfgs[d]["status"]
        r["needs"] = cfgs[d]["needs"]
    return sigs, res


def versions(per_decomp):
    """Greedy grouping: [(cc, flags, signature, instructions, [decomps])], largest first."""
    left, out = dict(per_decomp), []
    while left:
        votes = defaultdict(set)
        for d, tries in left.items():
            for (cc, flags), (sig, n) in tries.items():
                votes[(cc, flags, sig, n)].add(d)
        key = max(votes, key=lambda k: (len(votes[k]), k[0] == "ee-gcc2.96", k))
        out.append((*key, sorted(votes[key])))
        for d in votes[key]:
            del left[d]
    return out


def match(work):
    sigs, res = signed_functions(work)
    rows = []
    for (lib, fn), per in sorted(sigs.items(), key=lambda kv: (LIBRARIES.index(kv[0][0]), kv[0][1])):
        vs = versions(per)
        for cc, flags, sig, n, ds in vs:
            others = sorted(d for d in per if d not in ds)
            rows.append({"library": lib, "function": fn, "signature": sig, "instructions": n,
                         "compiler_flags": f"{cc} {flags}", "decomps_agree": ",".join(ds), "agree": len(ds),
                         # agreeing decomps whose compiler was picked from tries rather than read from their files
                         "compiler_guessed": ",".join(d for d in ds if res[d]["status"] in ("guess", "candidates")),
                         "decomps_differ": ",".join(others), "versions": len(vs)})
    write_tsv(OUT / "matches.tsv", rows, list(rows[0]))
    results = [{"decomp": d, "status": r["status"], "needs": r["needs"], "files": len(r["files"]),
                "files_compiled": len(r["compiled"]), "functions": len(r["functions"]),
                "functions_signed": len(r["signed"]), "first_error": r["error"]} for d, r in sorted(res.items())]
    write_tsv(OUT / "decomp-results.tsv", results, list(results[0]))
    summary(rows, results)


def summary(rows, results):
    by_lib = defaultdict(lambda: defaultdict(list))
    for r in rows:
        by_lib[r["library"]][r["function"]].append(r)
    proven = {lib: {f: vs for f, vs in fns.items() if vs[0]["agree"] >= 2} for lib, fns in by_lib.items()}
    lines = ["# Library functions that compile to identical code in two or more decomps", "",
             "Made by `tools/crossmatch/crossmatch.py`. Each decomp's library C was compiled with the compiler its "
             "build files name (or, where they name none we have, with each common Sony ee-gcc in turn) at -O2 -G0, "
             "and every function was compared with the linker-filled fields hidden. A function is *proven* when two "
             "or more decomps compile it to the same code with the same compiler. A *version* is one distinct "
             "compiled form; different versions usually mean a different SDK release, a different compiler or a "
             "decomp that doesn't match yet. Versions are counted per compiler, so one C source built by two "
             "compilers counts twice.", "",
             "Caveat: decomps sometimes copy library C from each other, so agreement shows the same C, not always "
             "two independent matches. Where a decomp's compiler is a guess (see `decomp-results.tsv`), its builds "
             "were not checked against the game.", "",
             "| Library | Functions compiled | Proven in 2+ decomps | Of those, 10+ instructions | Versions | "
             "Functions with 2+ versions |", "|---|---|---|---|---|---|"]
    for lib in LIBRARIES:
        if lib not in by_lib:
            continue
        p = proven[lib]
        lines.append(f"| {lib} | {len(by_lib[lib]):,} | {len(p):,} | "
                     f"{sum(vs[0]['instructions'] >= 10 for vs in p.values()):,} | "
                     f"{sum(len(vs) for vs in by_lib[lib].values()):,} | "
                     f"{sum(len(vs) >= 2 for vs in by_lib[lib].values()):,} |")
    lines += ["", "## Most widely agreed functions", "", "| Library | Function | Decomps agreeing | Versions | "
              "Instructions | Compiler |", "|---|---|---|---|---|---|"]
    top = sorted((vs[0] for p in proven.values() for vs in p.values()), key=lambda r: (-r["agree"], r["function"]))
    for r in top[:40]:
        lines.append(f"| {r['library']} | `{r['function']}` | {r['agree']} | {r['versions']} | {r['instructions']} | "
                     f"{r['compiler_flags']} |")
    lines += ["", "## Functions with the most versions", "",
              "Each version is a distinct compiled form; the numbers in brackets are how many decomps have each.", ""]
    many = sorted(((lib, fn), vs) for lib, fns in by_lib.items() for fn, vs in fns.items())
    many = sorted(many, key=lambda kv: (-len(kv[1]), kv[0]))[:25]
    for (lib, fn), vs in many:
        lines.append(f"- {lib} `{fn}`: {len(vs)} versions ("
                     + ", ".join(f"{v['agree']}" for v in vs) + ")")
    st = Counter(r["status"] for r in results)
    ok = [r for r in results if r["functions_signed"]]
    lines += ["", "## Decomps", "",
              f"{len(results)} decomps have library C. Compiler: {st['declared']} name one we have, "
              f"{st['candidates']} name several (each tried), {st['cc-lines']} name one per file, {st['guess']} name "
              f"none we have (the common ones were tried). {len(ok)} produced at least one signed library function. "
              "Per-decomp counts and the first compile error are in `decomp-results.tsv`; compilers and include "
              "folders in `build-configs.tsv`."]
    (OUT / "SUMMARY.md").write_text("\n".join(lines) + "\n")
    print(f"match: {len(rows)} versions of {len(set((r['library'], r['function']) for r in rows))} functions; "
          + ", ".join(f"{lib} {len(p)} proven" for lib, p in proven.items()))


def main():
    if len(sys.argv) != 3 or sys.argv[1] not in ("compile", "match"):
        sys.exit(__doc__)
    work = Path(sys.argv[2]).expanduser().resolve()
    work.mkdir(parents=True, exist_ok=True)
    compile_all(work) if sys.argv[1] == "compile" else match(work)


if __name__ == "__main__":
    main()
