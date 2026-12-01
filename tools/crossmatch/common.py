"""Paths, the library catalogue and the build-config table shared by the crossmatch tools."""
import csv
import sys
from collections import defaultdict
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
DECOMPS = ROOT / "decomps"
CATALOG = ROOT / "data/catalog/functions.tsv"
OUT = ROOT / "data/crossmatch"
CONFIGS = OUT / "build-configs.tsv"
COMPILERS = ROOT / "tools/compilers"
GINCLUDE = ROOT / "upstream/gcc-2.95.3/ginclude"
sys.path.insert(0, str(ROOT / "tools/build"))
import upstream  # noqa: E402  (object/asm signing helpers shared with the upstream build)

VM = upstream.VM

# Libraries in this pass, in the order the task ranks them; CRI and RenderWare come later
LIBRARIES = ["Sony SDK", "libc", "libgcc", "libm", "zlib"]
# The ee-gcc builds we have, and the flags Sony built its EE libraries with (no $gp-relative data)
EEGCC = ["ee-gcc2.96", "ee-gcc2.9-991111", "ee-gcc2.9-991111-01", "ee-gcc2.9-991111a"]
LIB_FLAGS = "-O2 -G0"
# Tried when a decomp's setup can't be read from its files
GUESS = ["ee-gcc2.96", "ee-gcc2.9-991111", "ee-gcc2.9-991111-01"]
# Outbreak's library compilers: 991111-01 assembled by 2.96's ee-as 2.10 is its "+as210" variant
AS210 = "+as210"
OUTBREAK = [("ee-gcc2.96", LIB_FLAGS), ("ee-gcc2.9-991111-01" + AS210, LIB_FLAGS)]


def decomp_dir(decomp):
    """The catalogue's OWNER/NAME is stored as decomps/OWNER__NAME."""
    return DECOMPS / decomp.replace("/", "__", 1)


def library_files():
    """{(decomp, file): {function: library}} for every PS2 library function the catalogue has as C."""
    out = defaultdict(dict)
    with open(CATALOG, newline="") as f:
        for r in csv.DictReader(f, delimiter="\t"):
            if r["group"] == "ps2" and r["status"] == "C" and r["library"] in LIBRARIES and r["file"].endswith(".c"):
                out[(r["decomp"], r["file"])][r["function"]] = r["library"]
    return out


def read_configs():
    """{decomp: row} from build-configs.tsv; compilers and includes split into lists."""
    with open(CONFIGS, newline="") as f:
        rows = list(csv.DictReader(f, delimiter="\t"))
    for r in rows:
        r["compilers"] = r["compilers"].split(",") if r["compilers"] else []
        r["includes"] = r["includes"].split(";") if r["includes"] else []
        r["defines"] = r["defines"].split() if r["defines"] else []
    return {r["decomp"]: r for r in rows}


def write_tsv(path, rows, fields):
    path.parent.mkdir(parents=True, exist_ok=True)
    with open(path, "w", newline="") as f:
        w = csv.DictWriter(f, fieldnames=fields, delimiter="\t", lineterminator="\n", extrasaction="ignore")
        w.writeheader()
        w.writerows(rows)
