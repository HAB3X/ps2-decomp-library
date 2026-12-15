#!/usr/bin/env python3
"""Writes down the names a PS2 program kept: its symbol table, the source files it was built from and, where it has
debug information, its types and function prototypes. No code or data bytes are copied.

    python3 -I tools/symbols/ps2_symbols.py <program> <out dir>

Writes into <out dir>:
  symbols.tsv   address, size, section, kind (func/data), name: every named function and variable, by address
  sources.txt   the source file paths, as the program records them
  types.txt     only with debug information: structs, unions, enums, typedefs, then function prototypes and
                variables, as the debug data describes them (DWARF 1 from Metrowerks, or stabs from ee-gcc)
and prints a one-line JSON summary (counts, compiler, kinds of debug data) for the build's README.

Reads ELF files (executables and IRX modules). DWARF 1 is the format Metrowerks CodeWarrior for PS2 wrote in .debug;
ee-gcc wrote stabs, either in .stab/.stabstr or as
local symbol strings in an ECOFF .mdebug table; both are read.
"""
import hashlib
import json
import re
import struct
import sys
from pathlib import Path


# ---- ELF ------------------------------------------------------------------------------------------------------------

class Elf:
    def __init__(self, data):
        if data[:4] != b"\x7fELF":
            raise SystemExit("not an ELF file")
        self.data = data
        shoff, = struct.unpack_from("<I", data, 0x20)
        entsize, count, names = struct.unpack_from("<HHH", data, 0x2E)
        self.sections = []
        for i in range(count):
            name, kind, flags, addr, offset, size, link, info, align, esize = struct.unpack_from("<10I", data, shoff + i * entsize)
            self.sections.append(dict(name=name, type=kind, addr=addr, offset=offset, size=size, link=link, info=info))
        table = self.sections[names]["offset"] if names < count else 0
        for s in self.sections:
            s["name"] = self.cstr(table + s["name"]) if table else ""

    def cstr(self, at):
        end = self.data.index(b"\0", at)
        return self.data[at:end].decode("latin-1")

    def section(self, name):
        found = [s for s in self.sections if s["name"] == name]
        return found[0] if found else None

    def body(self, s):
        return self.data[s["offset"]:s["offset"] + s["size"]]

    def symbols(self):
        """[(address, size, section, kind, name)] of named functions and variables; [file names] of STT_FILE."""
        out, files = [], []
        for s in self.sections:
            if s["type"] != 2:                                   # SHT_SYMTAB
                continue
            strings = self.sections[s["link"]]["offset"]
            for k in range(s["size"] // 16):
                name, value, size, info, other, shndx = struct.unpack_from("<IIIBBH", self.data, s["offset"] + k * 16)
                kind = info & 15
                text = self.cstr(strings + name) if name else ""
                if kind == 4 and text:                           # STT_FILE
                    files.append(text)
                if kind not in (1, 2) or not text or shndx == 0 or shndx >= 0xFF00:
                    continue
                where = self.sections[shndx]["name"] if shndx < len(self.sections) else str(shndx)
                out.append((value, size, where, "func" if kind == 2 else "data", text))
        return sorted(set(out)), files


# ---- DWARF 1 (Metrowerks .debug) ------------------------------------------------------------------------------------

TAGS = {0x01: "array_type", 0x02: "class_type", 0x04: "enumeration_type", 0x05: "formal_parameter",
        0x06: "global_subroutine", 0x07: "global_variable", 0x0B: "lexical_block", 0x0C: "local_variable",
        0x0D: "member", 0x0F: "pointer_type", 0x10: "reference_type", 0x11: "compile_unit", 0x13: "structure_type",
        0x14: "subroutine", 0x15: "subroutine_type", 0x16: "typedef", 0x17: "union_type",
        0x18: "unspecified_parameters", 0x1C: "inheritance", 0x1D: "inlined_subroutine"}
FUND = {0x01: "char", 0x02: "signed char", 0x03: "unsigned char", 0x04: "short", 0x05: "signed short",
        0x06: "unsigned short", 0x07: "int", 0x08: "signed int", 0x09: "unsigned int", 0x0A: "long",
        0x0B: "signed long", 0x0C: "unsigned long", 0x0D: "void *", 0x0E: "float", 0x0F: "double",
        0x10: "long double", 0x14: "void", 0x15: "bool", 0x8008: "long long", 0x8208: "unsigned long long"}


class Dwarf1:
    """Entries of a .debug section: {offset: (tag, {attribute: value}, next sibling or None)}."""

    def __init__(self, data):
        self.data, self.e = data, {}
        at = 0
        while at + 6 <= len(data):
            length, = struct.unpack_from("<I", data, at)
            if length < 8:                                       # padding entry
                at += max(length, 4)
                continue
            tag, = struct.unpack_from("<H", data, at + 4)
            attrs, p, end = {}, at + 6, at + length
            while p + 2 <= end:
                name, = struct.unpack_from("<H", data, p); p += 2
                form = name & 0xF
                if form in (1, 2, 6):
                    value, = struct.unpack_from("<I", data, p); p += 4
                elif form == 5:
                    value, = struct.unpack_from("<H", data, p); p += 2
                elif form == 7:
                    value, = struct.unpack_from("<Q", data, p); p += 8
                elif form == 3:
                    n, = struct.unpack_from("<H", data, p); value = data[p + 2:p + 2 + n]; p += 2 + n
                elif form == 4:
                    n, = struct.unpack_from("<I", data, p); value = data[p + 4:p + 4 + n]; p += 4 + n
                elif form == 8:
                    z = data.index(b"\0", p); value = data[p:z].decode("latin-1"); p = z + 1
                else:
                    break                                        # unknown form: stop reading this entry
                attrs[name >> 4] = value
            self.e[at] = (tag, attrs)
            at = end
        self.order = sorted(self.e)
        self.index = {o: i for i, o in enumerate(self.order)}

    def children(self, off):
        """Entries inside off: from the next one up to off's sibling."""
        tag, a = self.e[off]
        stop = a.get(0x01)
        i = self.index[off] + 1
        out = []
        while i < len(self.order) and (stop is None or self.order[i] < stop):
            o = self.order[i]
            out.append(o)
            sib = self.e[o][1].get(0x01)
            if sib is None or sib <= o:
                i += 1
            else:
                i = self.index.get(sib, len(self.order))
        return out

    def type_of(self, a, depth=0):
        """C spelling of the type attribute set a, as (before, after) around a name."""
        if 0x05 in a:
            return FUND.get(a[0x05], f"fund_0x{a[0x05]:04X}"), ""
        if 0x07 in a:
            return self.named(a[0x07], depth), ""
        for key, size in ((0x06, 2), (0x08, 4)):
            if key in a:
                b = a[key]
                mods, base = b[:-size], b[-size:]
                base = int.from_bytes(base, "little")
                text = FUND.get(base, f"fund_0x{base:04X}") if size == 2 else self.named(base, depth)
                for m in reversed(mods):                     # DWARF 1 lists the outermost modifier first
                    text += {1: " *", 2: " &", 3: " const", 4: " volatile"}.get(m, f" /*mod {m}*/")
                return text, ""
        return "void", ""

    def named(self, off, depth=0):
        """The C name of the type entry at off, spelled out when it has no name."""
        if off not in self.e or depth > 8:
            return f"type_{off:X}"
        tag, a = self.e[off]
        kind = TAGS.get(tag, f"tag_{tag:X}")
        name = a.get(0x03)
        if kind in ("structure_type", "union_type", "class_type", "enumeration_type"):
            word = {"structure_type": "struct", "union_type": "union", "class_type": "class", "enumeration_type": "enum"}[kind]
            return f"{word} {name}" if name else f"{word} anon_{off:X}"
        if kind == "typedef":
            return name or f"typedef_{off:X}"
        if kind == "pointer_type":
            return self.type_of(a, depth + 1)[0] + " *"
        if kind == "array_type":
            elem, dims = self.array(a, depth)
            return elem + "".join(f"[{d}]" for d in dims)
        if kind == "subroutine_type":
            ret = self.type_of(a, depth + 1)[0]
            params = [self.type_of(self.e[c][1], depth + 1)[0] for c in self.children(off) if self.e[c][0] == 0x05]
            return f"{ret} (*)({', '.join(params) or 'void'})"
        return name or f"{kind}_{off:X}"

    def array(self, a, depth=0):
        """(element type, [dimension sizes]) of an array_type's subscript data."""
        b, p, dims, elem = a.get(0x0A, b""), 0, [], "?"
        while p < len(b):
            fmt = b[p]; p += 1
            if fmt == 0x0:                                       # FT_C_C: index type, low, high as constants
                lo, hi = struct.unpack_from("<ii", b, p + 2); p += 10
                dims.append(hi - lo + 1)
            elif fmt == 0x8:                                     # ET: the element type attribute follows
                name, = struct.unpack_from("<H", b, p); p += 2
                form = name & 0xF
                if form == 5:
                    v, = struct.unpack_from("<H", b, p); p += 2
                elif form == 2:
                    v, = struct.unpack_from("<I", b, p); p += 4
                elif form == 3:
                    n, = struct.unpack_from("<H", b, p); v = b[p + 2:p + 2 + n]; p += 2 + n
                else:
                    break
                elem = self.type_of({name >> 4: v}, depth + 1)[0]
                break
            else:
                dims.append("?")
                break
        return elem, dims

    def member_offset(self, a):
        loc = a.get(0x02, b"")
        if len(loc) >= 5 and loc[0] == 0x4:                      # OP_CONST n (then OP_ADD)
            return struct.unpack_from("<I", loc, 1)[0]
        return None

    def declare(self, name, a):
        """'type name' for a variable, member or parameter, arrays spelled after the name."""
        if 0x07 in a and a[0x07] in self.e and self.e[a[0x07]][0] == 0x01:
            elem, dims = self.array(self.e[a[0x07]][1])
            return f"{elem} {name}" + "".join(f"[{d}]" for d in dims)
        return f"{self.type_of(a)[0]} {name}".replace("* ", "*")

    def write_types(self, out):
        """Writes every named aggregate once, then prototypes and variables. Returns counts."""
        seen, units = set(), []
        types, funcs, varis = [], [], []
        for off in self.order:
            tag, a = self.e[off]
            kind = TAGS.get(tag)
            if kind == "compile_unit":
                units.append(a.get(0x03, ""))
                continue
            if kind in ("structure_type", "union_type", "class_type") and a.get(0x03):
                key = (kind, a[0x03], a.get(0x0B))
                if key in seen or 0x0B not in a:
                    continue
                seen.add(key)
                word = {"structure_type": "struct", "union_type": "union", "class_type": "class"}[kind]
                lines = [f"{word} {a[0x03]} {{ /* size 0x{a[0x0B]:X} */"]
                for c in self.children(off):
                    ct, ca = self.e[c]
                    if ct == 0x0D:
                        where = self.member_offset(ca)
                        bits = f" : {ca[0x0D]}" if 0x0D in ca else ""
                        lines.append(f"    /* 0x{where:X} */ {self.declare(ca.get(0x03, '?'), ca)}{bits};" if where is not None
                                     else f"    {self.declare(ca.get(0x03, '?'), ca)}{bits};")
                    elif ct == 0x1C:
                        lines.append(f"    /* base */ {self.type_of(ca)[0]};")
                types.append("\n".join(lines) + "\n};")
            elif kind == "enumeration_type" and a.get(0x03):
                key = ("enum", a[0x03])
                if key in seen:
                    continue
                seen.add(key)
                b, p, items = a.get(0x0F, b""), 0, []
                while p + 5 <= len(b):
                    v, = struct.unpack_from("<i", b, p); z = b.index(b"\0", p + 4)
                    items.append(f"    {b[p + 4:z].decode('latin-1')} = {v},"); p = z + 1
                types.append(f"enum {a[0x03]} {{\n" + "\n".join(reversed(items)) + "\n};")
            elif kind == "typedef" and a.get(0x03):
                key = ("typedef", a[0x03])
                if key in seen:
                    continue
                seen.add(key)
                types.append(f"typedef {self.declare(a[0x03], a)};")
            elif kind in ("global_subroutine", "subroutine") and a.get(0x03) and 0x11 in a:
                params = []
                for c in self.children(off):
                    ct, ca = self.e[c]
                    if ct == 0x05:
                        params.append(self.declare(ca.get(0x03, ""), ca).strip())
                    elif ct == 0x18:
                        params.append("...")
                static = "static " if kind == "subroutine" else ""
                funcs.append((a[0x11], f"{static}{self.type_of(a)[0]} {a[0x03]}({', '.join(params) or 'void'}); /* 0x{a[0x11]:08X} {units[-1] if units else ''} */"))
            elif kind == "global_variable" and a.get(0x03):
                loc = a.get(0x02, b"")
                addr = struct.unpack_from("<I", loc, 1)[0] if len(loc) >= 5 and loc[0] == 0x3 else None
                varis.append((addr or 0, f"{self.declare(a[0x03], a)};" + (f" /* 0x{addr:08X} */" if addr else "")))
        with open(out, "w") as f:
            f.write("/* Types, prototypes and variables as the program's DWARF 1 debug information gives them.\n"
                    "   Offsets are the debug data's; names are the original developers'. Generated, not compilable as is. */\n\n")
            f.write("\n\n".join(types) + "\n\n/* ---- functions, by address ---- */\n\n")
            f.write("\n".join(t for _, t in sorted(set(funcs))) + "\n\n/* ---- global variables ---- */\n\n")
            f.write("\n".join(t for _, t in sorted(set(varis))) + "\n")
        return {"types": len(types), "prototypes": len(set(funcs)), "typed_variables": len(set(varis))}, units


# ---- stabs and ECOFF (ee-gcc) ---------------------------------------------------------------------------------------

def stabs(elf):
    """(source files, type and function stab strings) from .stab/.stabstr."""
    s, t = elf.section(".stab"), elf.section(".stabstr")
    if not s or not t:
        return [], []
    files, lines, base = [], [], 0
    body, strings = elf.body(s), elf.body(t)
    nxt = 0
    for k in range(len(body) // 12):
        strx, kind, other, desc, value = struct.unpack_from("<IBBHI", body, k * 12)
        if kind == 0:                                            # N_UNDF: header of the next unit's strings
            base, nxt = nxt, nxt + value
            continue
        z = strings.find(b"\0", base + strx)
        text = strings[base + strx:z].decode("latin-1") if strx else ""
        if kind in (0x64, 0x84) and text and not text.endswith("/"):   # N_SO, N_SOL
            files.append(text)
        elif kind in (0x80, 0x24, 0x26, 0x28, 0x20) and ":" in text:   # N_LSYM, N_FUN, N_STSYM, N_LCSYM, N_GSYM
            lines.append(text)
    return files, lines


def mdebug(elf):
    """(source files, stab strings) from an ECOFF .mdebug symbolic table. ee-gcc keeps its stabs (types, functions,
    variables) as local symbol strings there."""
    s = elf.section(".mdebug")
    if not s or s["size"] < 0x60:
        return [], []
    d, o = elf.data, s["offset"]
    if struct.unpack_from("<H", d, o)[0] != 0x7009:
        return [], []
    h = struct.unpack_from("<23I", d, o + 4)
    iss_max, cb_ss, ifd_max, cb_fd = h[13], h[14], h[17], h[18]
    files = []
    for i in range(ifd_max):
        rss, iss_base = struct.unpack_from("<II", d, cb_fd + i * 72 + 4)
        at = cb_ss + iss_base + rss
        if cb_ss <= at < cb_ss + iss_max:
            name = d[at:d.find(b"\0", at)].decode("latin-1")
            if name:
                files.append(name)
    table = d[cb_ss:cb_ss + iss_max].split(b"\0")
    stab = re.compile(r"^[\w$.~<>,:*& -]*:[A-Za-z(]")
    lines = [x.decode("latin-1") for x in table if b":" in x and stab.match(x.decode("latin-1"))]
    return files, lines


# ---- the program ----------------------------------------------------------------------------------------------------

def main():
    path, out = Path(sys.argv[1]), Path(sys.argv[2])
    data = path.read_bytes()
    elf = Elf(data)
    out.mkdir(parents=True, exist_ok=True)
    syms, file_syms = elf.symbols()
    with open(out / "symbols.tsv", "w") as f:
        f.write("address\tsize\tsection\tkind\tname\n")
        for addr, size, where, kind, name in syms:
            f.write(f"0x{addr:08X}\t0x{size:X}\t{where}\t{kind}\t{name}\n")
    summary = {"functions": sum(1 for s in syms if s[3] == "func"), "variables": sum(1 for s in syms if s[3] == "data"),
               "sha1": hashlib.sha1(data).hexdigest(), "size": len(data),
               "debug": sorted(s["name"] for s in elf.sections if s["name"].startswith((".debug", ".mdebug", ".stab", ".line")))}
    comment = elf.section(".comment")
    if comment:
        summary["comment"] = sorted({x for x in elf.body(comment).decode("latin-1").split("\0") if x.strip()})[:4]
    said = " ".join(summary.get("comment", []))
    summary["compiler"] = ("Metrowerks CodeWarrior" + (f" ({said})" if "MW" in said else "")) if elf.section(".mwcats") or "MW " in said \
        or any("Metrowerks" in x for x in file_syms) else "GNU (ee-gcc)" if "GCC" in said or elf.section(".mdebug.eabi64") else "unknown"
    sources = list(file_syms)
    if elf.section(".debug"):
        counts, units = Dwarf1(elf.body(elf.section(".debug"))).write_types(out / "types.txt")
        sources += units
        summary.update(counts)
    files, stab_lines = stabs(elf)
    md_files, md_lines = mdebug(elf)
    sources += files + md_files
    stab_lines += md_lines
    if stab_lines and not elf.section(".debug"):
        with open(out / "types.txt", "w") as f:
            f.write("/* Types, functions and variables as the program's stabs debug information gives them (raw stab\n"
                    "   strings: name:kind=definition). Names are the original developers'. Generated. */\n\n")
            f.write("\n".join(dict.fromkeys(stab_lines)) + "\n")
        summary["stab_entries"] = len(dict.fromkeys(stab_lines))
    sources = list(dict.fromkeys(x for x in sources if re.search(r"\.(c|cc|cpp|C|s|S|asm|h|hpp)$", x)))
    (out / "sources.txt").write_text("".join(x + "\n" for x in sources))
    summary["sources"] = len(sources)
    print(json.dumps(summary))


if __name__ == "__main__":
    main()
