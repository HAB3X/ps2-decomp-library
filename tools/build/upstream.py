#!/usr/bin/env python3
"""Compiles the upstream library sources (upstream/) with Sony's ee-gcc and finds the functions that rebuild a PS2
game's code exactly.

    python3 -I tools/build/upstream.py compile WORK          # every source x compiler, in the ee-gcc VM
    python3 -I tools/build/upstream.py match WORK ASM...      # compare with games' splat asm (asm/<ELF>/*/text.s)

WORK must be a folder the ee-gcc VM can see (on macOS, a Lima VM with only some folders mounted); the sources and
support headers are copied there first. ASM is a game's splat output folder (asm/<ELF>); a match needs the same
instruction count and every instruction equal once the fields the linker fills in are hidden (26-bit call targets,
%hi/%lo/%gp_rel halves). Writes data/upstream-matches.tsv: library, version, compiler, source, function, game, game
function, address, instructions.
"""
import csv
import os
import re
import shlex
import shutil
import struct
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
UPSTREAM = ROOT / "upstream"
SUPPORT = Path(__file__).resolve().parent / "support"
COMPILERS = ROOT / "tools/compilers"
VM = os.environ.get("EEGCC_VM", "bh-linux")
# (compiler id, flags): Sony's ee-gcc builds of the PS2's lifetime
VARIANTS = [("ee-gcc2.96", "-O2 -G0"), ("ee-gcc2.9-991111", "-O2 -G0"), ("ee-gcc2.9-991111-01", "-O2 -G0")]
NEWLIB_DIRS = ["ctype", "errno", "locale", "misc", "reent", "stdio", "stdlib", "string", "time", "signal"]


def libgcc_functions(src):
    """The L_<name> sections of a libgcc source: each is compiled alone, as GCC builds libgcc."""
    return sorted(set(re.findall(r"\bdefined\s*\(\s*(L_\w+)\s*\)|#ifdef\s+(L_\w+)", src.read_text(errors="replace")))
                  - {("", "")}, key=str)


def jobs(work):
    """[(compiler, flags, source, object, extra args)] for everything in upstream/."""
    out = []
    for gcc in sorted(UPSTREAM.glob("gcc-*")):
        inc = [f"-I{work}/support/libgcc", f"-I{work}/{gcc.name}", f"-I{work}/{gcc.name}/config"]
        for a, b in libgcc_functions(gcc / "libgcc2.c"):
            fn = a or b
            out.append(("libgcc", gcc.name, f"{gcc.name}/libgcc2.c", fn, ["-DIN_LIBGCC2", "-DIN_GCC", f"-D{fn}", *inc]))
        # fp-bit.c turns every function on unless FINE_GRAINED_LIBRARIES is set: once for float, once for double
        out.append(("fp-bit", gcc.name, f"{gcc.name}/config/fp-bit.c", "sf",
                    ["-DFLOAT", "-DFLOAT_BIT_ORDER_MISMATCH", "-DUS_SOFTWARE_GOFAST", *inc]))
        out.append(("fp-bit", gcc.name, f"{gcc.name}/config/fp-bit.c", "df",
                    ["-DFLOAT_BIT_ORDER_MISMATCH", "-DUS_SOFTWARE_GOFAST", *inc]))
    for nl in sorted(UPSTREAM.glob("newlib-*")):
        inc = [f"-I{work}/support/newlib", f"-I{work}/{nl.name}/libc/include", "-D_COMPILING_NEWLIB", "-fno-builtin",
               "-DMISSING_SYSCALL_NAMES", "-DREENTRANT_SYSCALLS_PROVIDED"]
        for d in NEWLIB_DIRS:
            for c in sorted((nl / "libc" / d).glob("*.c")):
                out.append(("newlib", nl.name, str(c.relative_to(UPSTREAM)), c.stem, inc))
        for c in sorted((nl / "libm").glob("**/*.c")):
            if "machine" not in c.parts or "mips" in c.parts:
                out.append(("newlib-libm", nl.name, str(c.relative_to(UPSTREAM)), c.stem,
                            [*inc, f"-I{work}/{nl.name}/libm/common"]))
    for z in sorted(UPSTREAM.glob("zlib-*")):
        for c in sorted(z.glob("*.c")):
            if c.stem not in ("example", "minigzip"):
                # games built zlib against their C library: newlib's headers stand in for it
                out.append(("zlib", z.name, str(c.relative_to(UPSTREAM)), c.stem,
                            [f"-I{work}/{z.name}", f"-I{work}/support/newlib", f"-I{work}/newlib-1.9.0/libc/include"]))
    return [(lib, ver, src, name, args, cc, flags) for lib, ver, src, name, args in out for cc, flags in VARIANTS]


def obj_path(work, lib, ver, name, cc):
    return work / "obj" / cc / ver / f"{lib}__{name}.o"


def compile_all(work):
    work = work.resolve()
    if (work / "obj").exists():
        shutil.rmtree(work / "obj")
    for d in (UPSTREAM, SUPPORT):
        shutil.copytree(d, work / ("support" if d == SUPPORT else ""), dirs_exist_ok=True)
    for cc in {v[0] for v in VARIANTS}:
        if not (work / "compilers" / cc).exists():
            shutil.copytree(COMPILERS / cc, work / "compilers" / cc, symlinks=True)
    lines = []
    for lib, ver, src, name, args, cc, flags in jobs(work):
        o = obj_path(work, lib, ver, name, cc)
        o.parent.mkdir(parents=True, exist_ok=True)
        # GCC's own headers (stddef.h, stdarg.h...): the PS2 compiler builds come without them
        ginc = f"-idirafter{work}/gcc-2.95.3/ginclude"
        cmd = [f"{work}/compilers/{cc}/bin/ee-gcc", "-c", *flags.split(), *args, ginc, "-ffunction-sections", "-o", str(o),
               f"{work}/{src}"]
        lines.append(" ".join(shlex.quote(a) for a in cmd) + f" > {shlex.quote(str(o))}.log 2>&1")
    script = work / "jobs.txt"
    script.write_text("\0".join(lines))
    subprocess.run(["limactl", "shell", VM, "--", "sh", "-c", f"xargs -0 -P4 -n1 sh -c < {shlex.quote(str(script))}"])
    made = list((work / "obj").rglob("*.o"))
    print(f"compile: {len(made)} of {len(lines)} objects built")


# --- matching -------------------------------------------------------------------------------------------------------

R_26, R_HI16, R_LO16, R_GPREL16 = 4, 5, 6, 7


def object_functions(path):
    """{function: [(word, mask)]} from an ee-gcc object built with -ffunction-sections."""
    d = path.read_bytes()
    if d[:4] != b"\x7fELF":
        return {}
    shoff, = struct.unpack_from("<I", d, 0x20)
    shentsize, shnum, shstrndx = struct.unpack_from("<HHH", d, 0x2E)
    sh = [struct.unpack_from("<10I", d, shoff + i * shentsize) for i in range(shnum)]
    names = d[sh[shstrndx][4]:sh[shstrndx][4] + sh[shstrndx][5]]
    name = lambda off: names[off:names.index(b"\0", off)].decode()
    texts = {i: name(s[0])[6:] for i, s in enumerate(sh) if name(s[0]).startswith(".text.") and s[5]}
    if not texts and any(name(s[0]) == ".text" and s[5] for s in sh):   # an assembler file: whole .text
        texts = {i: path.stem for i, s in enumerate(sh) if name(s[0]) == ".text" and s[5]}
    masks = {i: {} for i in texts}
    for s in sh:
        if s[1] == 9 and s[7] in masks:   # SHT_REL for a text section
            for k in range(s[5] // 8):
                off, info = struct.unpack_from("<II", d, s[4] + k * 8)
                t = info & 0xFF
                masks[s[7]][off] = 0x03FFFFFF if t == R_26 else 0xFFFF if t in (R_HI16, R_LO16, R_GPREL16) else 0
    out = {}
    for i, fn in texts.items():
        s = sh[i]
        words = struct.unpack_from(f"<{s[5] // 4}I", d, s[4])
        while words and words[-1] == 0:   # alignment padding
            words = words[:-1]
        out[fn] = [(w & ~masks[i].get(4 * n, 0) & 0xFFFFFFFF) for n, w in enumerate(words)]
    return out


GLABEL = re.compile(r"^glabel (\w+)")
INSN = re.compile(r"^\s*/\* [0-9A-F]+ ([0-9A-F]{8}) ([0-9A-F]{8}) \*/\s+(\S+)\s*(.*)$")


def asm_functions(text_s):
    """{name: (address, [masked word])} from a splat text.s."""
    out, cur = {}, None
    for line in text_s.read_text(errors="replace").splitlines():
        if m := GLABEL.match(line):
            cur = m.group(1)
            out[cur] = [None, []]
        elif cur and (m := INSN.match(line)):
            # splat prints an instruction's bytes in file order: little-endian, so read them back that way
            addr, word, op, args = int(m.group(1), 16), int.from_bytes(bytes.fromhex(m.group(2)), "little"), m.group(3), m.group(4)
            if out[cur][0] is None:
                out[cur][0] = addr
            if re.search(r"%(hi|lo|gp_rel)\(", args):
                word &= ~0xFFFF
            elif op in ("jal", "j") and not args.startswith("$"):
                word &= ~0x03FFFFFF
            out[cur][1].append(word & 0xFFFFFFFF)
        elif line.startswith("endlabel"):
            cur = None
    for v in out.values():
        while v[1] and v[1][-1] == 0:
            v[1].pop()
    return {k: (a, w) for k, (a, w) in out.items() if w}


def match(work, asm_dirs):
    games = {}
    for a in asm_dirs:
        a = Path(a)
        for t in sorted(a.glob("*/text.s")):
            for fn, (addr, words) in asm_functions(t).items():
                games.setdefault(tuple(words), []).append((a.name, t.parent.name, fn, addr))
    rows, seen = [], set()
    # compiler, flags and defines of each object, without the include paths (those depend on the work folder)
    how = {(lib, ver, name, cc): f"{cc} {flags} " + " ".join(a for a in args if not a.startswith(("-I", "-idirafter")))
           for lib, ver, src, name, args, cc, flags in jobs(work)}
    for o in sorted((work / "obj").rglob("*.o")):
        cc, ver = o.parts[-3], o.parts[-2]
        lib, _, src = o.stem.partition("__")
        for fn, words in object_functions(o).items():
            # the game's words were masked from its asm text; mask ours the same way where a reloc sits
            for game, target, gfn, addr in games.get(tuple(words), []):
                key = (lib, ver, fn, game, addr)
                if key in seen:
                    continue
                seen.add(key)
                rows.append({"library": lib, "version": ver, "compiler_flags": how.get((lib, ver, src, cc), cc).strip(),
                             "source": src, "function": fn,
                             "game": game, "target": target, "game_function": gfn, "address": f"0x{addr:08X}",
                             "instructions": len(words)})
    # data/: matches of 10+ instructions (short functions look alike everywhere), one row per game address, the
    # oldest library version and the first compiler that rebuilds it; every match goes to build/ for reference
    game_key = {"SLPM_654.28": "f1", "SLPM_656.92": "f2"}
    best = {}
    for r in sorted(rows, key=lambda r: (r["version"], r["compiler_flags"])):
        if r["instructions"] >= 10:
            best.setdefault((r["game"], r["address"]), {**r, "game": game_key.get(r["game"], r["game"])})
    for path, data in ((ROOT / "data/upstream-matches.tsv", sorted(best.values(), key=lambda r: (r["game"], r["address"]))),
                       (ROOT / "build/upstream-matches-all.tsv", rows)):
        path.parent.mkdir(exist_ok=True)
        with open(path, "w", newline="") as f:
            w = csv.DictWriter(f, fieldnames=list(rows[0]) if rows else ["library"], delimiter="\t",
                               lineterminator="\n")
            w.writeheader()
            w.writerows(data)
    long_ = [r for r in rows if r["instructions"] >= 10]
    print(f"match: {len(rows)} matches ({len(long_)} of 10+ instructions), "
          f"{len({(r['library'], r['function']) for r in long_})} distinct long functions")
    for lib in sorted({r["library"] for r in long_}):
        fns = sorted({r["function"] for r in long_ if r["library"] == lib})
        print(f"  {lib}: {len(fns)}: {', '.join(fns[:12])}{' ...' if len(fns) > 12 else ''}")


def main():
    if len(sys.argv) < 3 or sys.argv[1] not in ("compile", "match"):
        sys.exit(__doc__)
    work = Path(sys.argv[2]).resolve()
    work.mkdir(parents=True, exist_ok=True)
    if sys.argv[1] == "compile":
        compile_all(work)
    else:
        match(work, sys.argv[3:])


if __name__ == "__main__":
    main()
