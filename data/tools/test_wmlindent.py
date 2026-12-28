import subprocess
import sys
import tempfile
import unittest
from pathlib import Path


def run_indent(*args, text=""):
    return subprocess.run(
        [sys.executable, Path(__file__).with_name("wmlindent"), *args],
        input=text, capture_output=True, text=True,
    )


class WmlindentTest(unittest.TestCase):
    def test_stdin_warnings(self):
        for text, warning in [
            ("[/if]\n", "indent already zero"),
            ("[if]\n", "indent nonzero"),
            ('message="hello" +\n[if]\n[/if]\n', "Expected string"),
        ]:
            with self.subTest(warning=warning):
                result = run_indent(text=text)
                self.assertIn(warning, result.stderr)
                self.assertEqual(result.returncode, 1)

    def test_warning_survives_later_clean_file(self):
        with tempfile.TemporaryDirectory() as directory:
            bad = Path(directory, "bad.cfg")
            good = Path(directory, "good.cfg")
            bad.write_text("[/if]\n", encoding="utf-8")
            good.write_text("[if]\n[/if]\n", encoding="utf-8")
            result = run_indent("-vv", "--dryrun", bad, good)
            self.assertIn("indent already zero", result.stderr)
            self.assertIn("good.cfg unchanged", result.stderr)
            self.assertEqual(result.returncode, 1)
            self.assertEqual(run_indent("-vv", good).returncode, 0)


if __name__ == "__main__":
    unittest.main()
