#!/usr/bin/env python3
"""Checks for the crossmatch tools' decisions: compiler ids read from text, per-file settings, header resolution and
the grouping of compiled functions into versions.

    python3 -I tools/crossmatch/test_crossmatch.py
"""
import sys
import tempfile
import unittest
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import configs  # noqa: E402
import crossmatch  # noqa: E402

CFG = {"decomp": "a/b", "compilers": ["ee-gcc2.96"], "flags": "-O2 -G0"}


class CompilerIds(unittest.TestCase):
    def ids(self, text):
        return [configs.compiler_id(m) for m in configs.COMPILER.finditer(text)]

    def test_sony_builds(self):
        self.assertEqual(self.ids("ee-gcc2.9-991111-01 ee-gcc2.9-991111a ee-gcc2.9-991111 ee-gcc2.96"),
                         ["ee-gcc2.9-991111-01", "ee-gcc2.9-991111a", "ee-gcc2.9-991111", "ee-gcc2.96"])

    def test_ones_we_lack_are_marked(self):
        self.assertEqual(self.ids("gcc 2.95.3 (SN) and 991111b and ee-gcc3.2-040921 and mwcps2-3.0.1b74-030811"),
                         ["!gcc-2.95.3", "!ee-gcc2.9-991111b", "!ee-gcc3.2", "!mwcps2-3.0.1b74-030811"])

    def test_version_inside_a_longer_number_is_not_a_compiler(self):
        self.assertEqual(self.ids("12.96 2.961"), [])


class Variants(unittest.TestCase):
    def test_cc_line_wins_and_outbreak_settings_follow(self):
        v = crossmatch.file_variants(CFG, "// cc: ee-gcc2.9-991111 -O1 -G0\nint f;")
        self.assertEqual(v, [("ee-gcc2.9-991111", "-O1 -G0", True), ("ee-gcc2.96", "-O2 -G0", False),
                             ("ee-gcc2.9-991111-01+as210", "-O2 -G0", False)])

    def test_outbreak_setting_already_own_is_not_repeated(self):
        v = crossmatch.file_variants(CFG, "int f;")
        self.assertEqual(v, [("ee-gcc2.96", "-O2 -G0", True), ("ee-gcc2.9-991111-01+as210", "-O2 -G0", False)])

    def test_cc_line_naming_a_missing_compiler_leaves_no_own_setting(self):
        v = crossmatch.file_variants(CFG, "// cc: ee-gcc3.2-040921 -O2 -G0\n")
        self.assertFalse([x for x in v if x[2]])


class Versions(unittest.TestCase):
    def test_guessed_decomp_joins_the_agreeing_compiler(self):
        per = {"A": {("ee-gcc2.96", "-O2 -G0"): ("s1", 5)},
               "B": {("ee-gcc2.96", "-O2 -G0"): ("s1", 5)},
               "C": {("ee-gcc2.96", "-O2 -G0"): ("s9", 5), ("ee-gcc2.9-991111", "-O2 -G0"): ("s2", 5)},
               "D": {("ee-gcc2.9-991111", "-O2 -G0"): ("s2", 5)}}
        v = crossmatch.versions(per)
        self.assertEqual([(x[0], x[2], x[4]) for x in v],
                         [("ee-gcc2.96", "s1", ["A", "B"]), ("ee-gcc2.9-991111", "s2", ["C", "D"])])

    def test_a_lone_decomp_is_its_own_version(self):
        per = {"A": {("ee-gcc2.96", "-O2 -G0"): ("s1", 5)}, "B": {("ee-gcc2.96", "-O2 -G0"): ("s2", 6)}}
        self.assertEqual(sorted(len(x[4]) for x in crossmatch.versions(per)), [1, 1])


class Headers(unittest.TestCase):
    def test_nearest_copy_of_an_included_header(self):
        with tempfile.TemporaryDirectory() as t:
            root = Path(t)
            for f in ("src/sce/libdev/x.c", "src/game/common.h", "port/game/common.h", "include/irx/LIBSD.h"):
                (root / f).parent.mkdir(parents=True, exist_ok=True)
                (root / f).write_text("")
            (root / "src/sce/libdev/x.c").write_text('#include "common.h"\n#include <LIBSD.h>\n')
            dirs = crossmatch.resolved_includes(root, "src/sce/libdev/x.c", crossmatch.header_index(root))
            self.assertEqual(dirs, [Path("src/game"), Path("include/irx")])


if __name__ == "__main__":
    unittest.main()
