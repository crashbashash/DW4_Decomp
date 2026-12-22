"""Permuter targets stay private; explicit project roots are honored."""
import os
from pathlib import Path
import tempfile
import unittest
from unittest.mock import patch
import permuter_one as p
class Paths(unittest.TestCase):
    def test_default_is_under_build(self):
        expected=Path(p.ROOT)/'build/permuter'
        self.assertEqual(Path(p.project_root()),expected)
    def test_relative_and_absolute_overrides(self):
        with tempfile.TemporaryDirectory() as td:
            self.assertEqual(p.project_root(td),os.path.abspath(td))
        self.assertEqual(p.project_root('../custom'),os.path.abspath('../custom'))
    def test_main_build_uses_override(self):
        with tempfile.TemporaryDirectory() as td:
            seen=[]
            def build(va,path,*args):seen.append(path);return 'target',None
            with patch.object(p.retailasm,'load_symbols',return_value=[(0x100000,8,'target')]), \
                 patch.object(p.retailasm,'disassemble',return_value={}), \
                 patch.object(p,'build',side_effect=build):
                self.assertEqual(p.main(['0x100000','--outdir',td,'--build-only']),0)
            self.assertEqual(seen,[os.path.join(td,'target')])
    def test_a_new_project_needs_a_source(self):
        with tempfile.TemporaryDirectory() as td:
            folder=os.path.join(td,'target')
            name,why=p.build(0x100000,folder,{}, {0x100000:'target'},{0x100000:(8,'target')})
            self.assertIsNone(name)
            self.assertIn('--base',why)
            self.assertFalse(os.path.exists(folder))
if __name__=='__main__':unittest.main()
