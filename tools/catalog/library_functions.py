#!/usr/bin/env python3
"""Catalogues the library functions in every downloaded decomp: which library, module and file each is in, and
whether the decomp has it as C, as draft C that doesn't match yet, or still as assembly.

    python3 -I tools/catalog/library_functions.py        # run from the repository root

Reads decomps/ (PS2 at the top, decomps/ps1, decomps/cri) and data/keep*.txt for the game names. Writes
data/catalog/functions.tsv (one row per function per decomp) and data/catalog/SUMMARY.md (per library: how many
distinct functions, how many have C in two or more decomps, the most widely shared). A function is recognised by its
name (Sony's sce*, CRI's ADX/SFD..., RenderWare's Rw/Rp/Rt, zlib, libgcc's __divdi3 and soft-float, the C library)
or, failing that, by its folder (libkernl/, cri/, newlib/...). It reads files only; nothing is built or run.
"""
import csv
import re
import sys
from collections import Counter, defaultdict
from pathlib import Path

ROOT = Path.cwd()
DECOMPS = ROOT / "decomps"
OUT = ROOT / "data/catalog"
GROUPS = {"ps2": (DECOMPS, "keep.txt"), "ps1": (DECOMPS / "ps1", "keep-ps1.txt"), "cri": (DECOMPS / "cri", "keep-cri.txt")}
SOURCES = (".c", ".cpp", ".cc", ".cxx")

LIBC_NAMES = set("""
abs atoi atol atof bsearch calloc div exit free getenv labs ldiv malloc mblen mbstowcs mbtowc qsort rand realloc srand
strtod strtol strtoul system wcstombs wctomb memchr memcmp memcpy memmove memset strcat strchr strcmp strcoll strcpy
strcspn strerror strlen strncat strncmp strncpy strpbrk strrchr strspn strstr strtok strxfrm strdup strcasecmp
strncasecmp bcopy bzero bcmp index rindex isalnum isalpha iscntrl isdigit isgraph islower isprint ispunct isspace
isupper isxdigit tolower toupper isascii toascii clearerr fclose feof ferror fflush fgetc fgetpos fgets fopen fprintf
fputc fputs fread freopen fscanf fseek fsetpos ftell fwrite getc getchar gets perror printf putc putchar puts remove
rename rewind scanf setbuf setvbuf sprintf snprintf sscanf tmpfile tmpnam ungetc vfprintf vprintf vsprintf vsnprintf
vfscanf vsscanf fdopen fileno asctime clock ctime difftime gmtime localtime mktime strftime time setjmp longjmp
signal raise assert abort atexit memalign valloc mallinfo mallopt open close read write lseek isatty sbrk fstat stat
unlink kill getpid
""".split())
LIBM_NAMES = set("""
sin cos tan asin acos atan atan2 sinh cosh tanh exp log log10 pow sqrt ceil floor fabs fmod frexp ldexp modf hypot
sinf cosf tanf asinf acosf atanf atan2f sinhf coshf tanhf expf logf log10f powf sqrtf ceilf floorf fabsf fmodf frexpf
ldexpf modff hypotf copysign copysignf scalbn scalbnf finite finitef isnan isnanf isinf isinff rint rintf
""".split())
NAME_RULES = [
    ("Sony SDK", re.compile(r"^_?i?sce[A-Z_]|^_?[Ss]if[A-Z_]|^(Create|Start|Delete|Exit|ExitDelete|Sleep|Wakeup|iWakeup|"
                            r"Suspend|iSuspend|Resume|iResume|Rotate|iRotate|Change|iChange|Refer|iRefer|Get|Cancel|"
                            r"iCancel|Release|iRelease)(Thread|ThreadPriority|ThreadReadyQueue|Sema|EventFlag|Alarm|"
                            r"WakeupThread)\b|^(Wait|Signal|iSignal|Poll|iPoll)Sema$|^i?FlushCache$|^SetGsCrt$|"
                            r"^GsPutIMR$|^(Enable|Disable|iEnable|iDisable)(Intc|Dmac)$|^Add(Intc|Dmac)Handler2?$|"
                            r"^Remove(Intc|Dmac)Handler$|^_?InitThread$|^SetVSyncFlag$|^SetOsdConfigParam$")),
    ("CRI", re.compile(r"^_?(ADX|adx|SFD|sfd|MPV|mpv|M2V|m2v|SJ[A-Z]*|sj[a-z]*|SFX|sfx|SFH|sfh|SFBUF|sfbuf|SFPLY|sfply|"
                       r"SFSET|SFTIM|sftim|SFLIB|sflib|MWSF[A-Z]*|mwsf[a-z]*|mwPly|SVM|svm|CFT|cft|DTX|dtx|DTR|dtr|PS2RNA|"
                       r"ps2rna|SUD|sud|AHX|ahx|CVFS|cvFs|cvfs|dvCi|dvci|htCi|criAdx|CRI|cri)[_A-Z]")),
    ("RenderWare", re.compile(r"^_?(Rw|Rp|Rt|rw|rp|rt)[A-Z][A-Za-z0-9]+$")),
    ("zlib", re.compile(r"^(inflate|deflate|zlib|crc32|adler32|compress2?|uncompress|gz[a-z]+|zcalloc|zcfree|zError|"
                        r"_tr_[a-z_]+|longest_match|fill_window|huft_[a-z]+|inflate_[a-z_]+|deflate_[a-z_]+)\w*$")),
    ("libgcc", re.compile(r"^__(u?(div|mod|mul|ashl|ashr|lshr|neg|cmp|ucmp|ffs|clz|ctz|popcount|bswap)[a-z]*[dt]i[0-9]?|"
                          r"(fix|float)(uns)?[a-z]*|pack_[fd]|unpack_[fd]|make_[fd]p|fpcmp_parts_[fd]|thenan_[sd]f|"
                          r"[a-z]+[sd]f[23]|extendsfdf2|truncdfsf2|builtin_[a-z_]+|udivmoddi4|gcc_bcmp)$|"
                          r"^_fpadd_parts$|^(fp|dp)(add|sub|mul|div|cmp|neg|tosi|toui|tofp|todp|ge|le|gt|lt|eq|ne)$|"
                          r"^(fptosi|fptoui|sitofp|uitofp|dptosi|dptoui|sitodp|uitodp|fptodp|dptofp|litodp|dptoli)$")),
    ("libm", re.compile(r"^(__ieee754_|__kernel_|__fpclassify)\w+$")),
]
PATH_RULES = [
    # Sony's own library folder names only: a plain sdk/ or kernel/ folder is as often a GameCube or game SDK
    ("Sony SDK", re.compile(r"(^|/)(sce|libkernl|sifrpc|sifcmd|libgraph|libgp|libgs|libdma|libvu0|libvif|"
                            r"libpkt|libhig|libhip|libcdvd|libmc2?|libpad2?|libmtap|libdbc|libsdr?|libsnd2?|libspu2|"
                            r"libipu|libmpeg|libinsck|netcnf|libnet|inet|libhttp|eekernel)(/|_|\.)", re.I)),
    ("CRI", re.compile(r"(^|/)(cri|adx|sofdec|sfd|mwsf|criware|middleware/cri)", re.I)),
    ("RenderWare", re.compile(r"(^|/)(rw|renderware|rwcore|rpworld|rtcore|rpskin|rphanim|rtanim|rpmatfx)", re.I)),
    ("zlib", re.compile(r"(^|/)zlib", re.I)),
    ("libgcc", re.compile(r"(^|/)(libgcc|softfloat|fp-bit|dp-bit)", re.I)),
    ("libc", re.compile(r"(^|/)(libc|newlib|msl|stdlib|stdio)(/|_|\.)", re.I)),
]
DEF = re.compile(r"^[A-Za-z_][\w \t\*&:<>,]*?\b(?:[A-Za-z_]\w*::)?([A-Za-z_]\w*)\s*\(([^;{}]*)\)\s*(?:const\s*)?\{", re.M)
ASM = re.compile(r"\b(?:INCLUDE_ASM|INCLUDE_RODATA|GLOBAL_ASM|NONMATCHING_ASM)\s*\(\s*(?:\"[^\"]*\"\s*,\s*)?"
                 r"\"?([A-Za-z_]\w*?)(?:\.s)?\"?\s*\)|#pragma\s+GLOBAL_ASM\(\"[^\"]*/([A-Za-z_]\w*)\.s\"\)")
NONMATCH = re.compile(r"^\s*#\s*if(?:def)?\s+(?:defined\s*\(?\s*)?NON_?MATCHING.*?^\s*#\s*(?:else|endif)", re.M | re.S)
KEYWORDS = {"if", "while", "for", "switch", "return", "sizeof", "else", "do", "case"}


# PS1: Sony's PsyQ libraries, by folder (libapi, libgpu...) and by their best-known names; used for PS1 decomps only
PSYQ_PATH = re.compile(r"(^|/)(psyq|libapi|libgpu|libgte|libcd|libspu|libetc|libsnd|libpress|libmcrd|libcard|libsio|"
                       r"libcomb|libds|libmath|libc2|libgs|libpad|libtap|libgun|libhmd|libmcx|libmcgui)(/|_|\.)", re.I)
PSYQ_NAME = re.compile(r"^_?(Cd[A-Z]|Spu[A-Z]|Ss[A-Z]|Snd[A-Z]|Gs[A-Z]|Gte|Pad[A-Z]|Mc[A-Z]|MemCard|Card|"
                       r"ResetGraph$|DrawSync|VSync|PutDrawEnv|PutDispEnv|SetDispMask|LoadImage|StoreImage|MoveImage|"
                       r"ClearImage|ClearOTag|DrawOTag|SetDefDrawEnv|SetDefDispEnv|SetDrawEnv|InitGeom|RotMatrix|"
                       r"TransMatrix|ApplyMatrix|SetRotMatrix|SetTransMatrix|ScaleMatrix|MulMatrix|CompMatrix|RotTrans|"
                       r"ResetCallback|StopCallback|RestartCallback|EnterCriticalSection|ExitCriticalSection|OpenEvent|"
                       r"CloseEvent|EnableEvent|DisableEvent|WaitEvent|TestEvent|DeliverEvent|SetRCnt|GetRCnt|StartRCnt|"
                       r"StopRCnt|ResetRCnt|InitHeap|DecDCT|StopPAD|ChangeClearPAD|ChangeClearRCnt|_96_|FlushCache$|"
                       r"GetTPage|GetClut|LoadTPage|LoadClut|SetPolyF|SetPolyG|SetPolyFT|SetPolyGT|SetSprt|SetTile|"
                       r"SetLineF|SetLineG|AddPrim|TermPrim|OpenTIM|ReadTIM|OpenTMD|ReadTMD|SetVideoMode|GetVideoMode|"
                       r"FntLoad|FntOpen|FntPrint|FntFlush|KanjiFnt)")


def library_of(name, relpath, group="ps2"):
    if group == "ps1" and (PSYQ_PATH.search(relpath) or PSYQ_NAME.search(name)):
        return "Sony SDK"
    if name in LIBC_NAMES or re.fullmatch(r"_?_?[a-z]+_r", name) and name.strip("_")[:-2] in LIBC_NAMES:
        return "libc"
    if name in LIBM_NAMES:
        return "libm"
    for lib, rx in NAME_RULES:
        if rx.search(name):
            return lib
    for lib, rx in PATH_RULES:
        if rx.search(relpath):
            return lib
    return None


def module_of(relpath):
    parts = Path(relpath).parts[:-1]
    for p in reversed(parts):
        if p.lower() not in ("src", "lib", "libs", "sdk", "sce", "ee", "code", "source", "asm", "nonmatchings"):
            return p
    return parts[-1] if parts else ""


def scan(decomp, group, game):
    rows = []
    for f in decomp.rglob("*"):
        if f.suffix.lower() not in SOURCES or not f.is_file() or ".git" in f.parts:
            continue
        rel = str(f.relative_to(decomp))
        try:
            text = f.read_text(errors="replace")
        except OSError:
            continue
        drafts = [(m.start(), m.end()) for m in NONMATCH.finditer(text)]
        seen = set()
        for m in DEF.finditer(text):
            name = m.group(1)
            if name in KEYWORDS or name in seen:
                continue
            lib = library_of(name, rel, group)
            if not lib:
                continue
            seen.add(name)
            status = "draft" if any(a <= m.start() < b for a, b in drafts) else "C"
            rows.append((lib, module_of(rel), name, decomp.name.replace("__", "/", 1), group, game, rel, status))
        for m in ASM.finditer(text):
            name = m.group(1) or m.group(2)
            if name and name not in seen and (lib := library_of(name, rel, group)):
                seen.add(name)
                rows.append((lib, module_of(rel), name, decomp.name.replace("__", "/", 1), group, game, rel, "asm"))
    return rows


def main():
    OUT.mkdir(parents=True, exist_ok=True)
    rows = []
    for group, (folder, listname) in GROUPS.items():
        games = {l.split("\t")[0]: l.split("\t")[1] for l in (ROOT / "data" / listname).read_text().splitlines()
                 if "\t" in l} if (ROOT / "data" / listname).exists() else {}
        for d in sorted(folder.iterdir()) if folder.exists() else []:
            if d.is_dir() and "__" in d.name:
                rows += scan(d, group, games.get(d.name.replace("__", "/", 1), d.name))
        print(f"{group}: {sum(1 for r in rows if r[4] == group)} library functions found", file=sys.stderr)
    fields = ["library", "module", "function", "decomp", "group", "game", "file", "status"]
    with open(OUT / "functions.tsv", "w", newline="") as fh:
        w = csv.writer(fh, delimiter="\t", lineterminator="\n")
        w.writerow(fields)
        w.writerows(sorted(rows))
    summarise(rows)


def summarise(rows):
    out = ["# Library functions in the downloaded decomps", "",
           "Found by `tools/catalog/library_functions.py` in every decomp under `decomps/`: each library function "
           "the decomps define as C, as draft C (`NON_MATCHING`) or still as assembly. A name can appear in many "
           "decomps; the widely shared ones are the best candidates for matching across games. Recognised by name "
           "and folder, so a few game functions with library-like names may slip in.", ""]
    for group, title in (("ps2", "PS2 decomps"), ("ps1", "PS1 decomps"), ("cri", "Other consoles (CRI)")):
        g = [r for r in rows if r[4] == group]
        if not g:
            continue
        out += [f"## {title}", "", "| Library | Distinct functions | With C in 1 decomp | With C in 2+ decomps | "
                "Only asm or draft | Decomps |", "|---|---|---|---|---|---|"]
        for lib in sorted({r[0] for r in g}):
            rl = [r for r in g if r[0] == lib]
            withc = defaultdict(set)
            for r in rl:
                if r[7] == "C":
                    withc[r[2]].add(r[3])
            names = {r[2] for r in rl}
            out.append(f"| {lib} | {len(names):,} | {sum(1 for n in names if len(withc[n]) == 1):,} | "
                       f"{sum(1 for n in names if len(withc[n]) >= 2):,} | {sum(1 for n in names if not withc[n]):,} | "
                       f"{len({r[3] for r in rl})} |")
        out.append("")
    ps2 = [r for r in rows if r[4] == "ps2" and r[7] == "C"]
    shared = Counter()
    where = defaultdict(set)
    for r in ps2:
        where[(r[0], r[2])].add(r[3])
    for k, v in where.items():
        shared[k] = len(v)
    out += ["## Most widely shared PS2 library functions with C", "", "| Library | Function | Decomps with C |",
            "|---|---|---|"]
    out += [f"| {lib} | `{fn}` | {n} |" for (lib, fn), n in shared.most_common(60)]
    (OUT / "SUMMARY.md").write_text("\n".join(out) + "\n")
    print("\n".join(out[: 40]))


if __name__ == "__main__":
    main()
