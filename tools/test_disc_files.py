#!/usr/bin/env python3
"""data/disc-files.tsv: the names lead to the right files, and the script tree calls no stage by another one's name."""
import os
import re
import sys
import unittest

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, os.path.join(ROOT, "scripts"))
import igb
import lua_tree


class DiscFiles(unittest.TestCase):
    def test_every_stage_has_one_sound_file_and_one_large_file(self):
        names = igb.developers_names("NDMW.AFS")
        stages = sorted(name[:-4].lower() for _folder, name in names if re.match("(stag|dng).*[.]igb$", name))
        for kind in ("soundPack.igb", "zzzLight.igb"):
            self.assertEqual(sorted(folder for folder, name in names if name == kind), stages)

    def test_the_script_tree_names_the_stage_the_scripts_come_from(self):
        names = igb.developers_names("NDMW.AFS")
        for entry, folder in lua_tree.stage_dirs().items():
            stage, name = names[entry]
            self.assertEqual(name, "zzzLight.igb")
            said = re.search("(stag|dng)[a-z]*[0-9][a-z0-9]*", os.path.basename(folder))
            self.assertTrue(said is None or said[0] == stage, "%s holds the scripts of %s" % (folder, stage))


if __name__ == "__main__":
    unittest.main()
