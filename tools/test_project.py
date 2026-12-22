"""tools/project.py: each version has its own paths and section starts, and the first version keeps the repository's."""
import os
import subprocess
import sys
import unittest

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import project  # noqa: E402


class Versions(unittest.TestCase):
    def test_the_first_version_keeps_the_repository_s_paths(self):
        usa = project.VERSIONS[0]
        self.assertEqual([project.table("units.tsv", usa), project.data("check-data.tsv", usa), project.asm_dir(usa),
                          project.build("link.ld", usa)],
                         ["config/SLUS-20836/units.tsv", "data/check-data.tsv", "asm", "build/link.ld"])

    def test_no_two_versions_share_a_path(self):
        for path in (lambda v: project.table("units.tsv", v), lambda v: project.data("check-data.tsv", v),
                     project.asm_dir, lambda v: project.build("link.ld", v)):
            self.assertEqual(len({path(v) for v in project.VERSIONS}), len(project.VERSIONS))

    def test_the_sections_of_every_version_follow_each_other_and_the_image_ends_with_them(self):
        names = None
        for version in project.VERSIONS:
            cfg = project.read_config(version)
            sections, image = project.numbers(cfg["sections"]), project.numbers(cfg["image"])
            names = names or list(sections)
            self.assertEqual(list(sections), names)
            self.assertEqual(list(sections.values()), sorted(sections.values()))
            self.assertEqual(image["start"] + image["size"], sections["sbss"])
            self.assertEqual(cfg["symbols"], project.table("symbols.txt", version))

    def test_a_version_that_does_not_exist_stops_the_program(self):
        run = subprocess.run([sys.executable, "-c", "import project"], cwd=os.path.dirname(os.path.abspath(__file__)),
                             env=dict(os.environ, DW4_VERSION="SLUS-1"), capture_output=True, text=True)
        self.assertEqual(run.returncode, 1)
        self.assertIn("no version 'SLUS-1'", run.stderr)


if __name__ == "__main__":
    unittest.main()
