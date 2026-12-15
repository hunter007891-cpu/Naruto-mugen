import unittest
from tempfile import TemporaryDirectory
from pathlib import Path
from zipfile import ZipFile
from inventory import inspect_zip


class Inventory(unittest.TestCase):
    def test_package(self):
        with TemporaryDirectory() as temp:
            path = Path(temp) / "sample.zip"
            with ZipFile(path, "w") as z:
                z.writestr(r"DATA\Select.DEF", "[Characters]")
            with self.assertRaises(ValueError):
                inspect_zip(path)
            with ZipFile(path, "a") as z:
                z.writestr("chars/test/test.SFF", b"fixture")
            result = inspect_zip(path)
            self.assertEqual(result["configs"], ["DATA/Select.DEF"])
            self.assertEqual(result["extensions"], {".def": 1, ".sff": 1})
            self.assertEqual(result["files"], 2)
