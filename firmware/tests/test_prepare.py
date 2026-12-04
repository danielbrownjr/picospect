import importlib.util
from pathlib import Path
import unittest

spec = importlib.util.spec_from_file_location(
    "prepare", Path(__file__).resolve().parents[1] / "tools/prepare.py")
prepare = importlib.util.module_from_spec(spec)
spec.loader.exec_module(prepare)

class AnchorTests(unittest.TestCase):
    def test_exact(self):
        self.assertEqual(prepare.replace_once("a\nb\nc", "b", "B"), "a\nB\nc")
    def test_missing(self):
        with self.assertRaises(ValueError):
            prepare.replace_once("a", "b", "B")
    def test_duplicate(self):
        with self.assertRaises(ValueError):
            prepare.replace_once("b b", "b", "B")

if __name__ == "__main__":
    unittest.main()
