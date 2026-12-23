"""Optional mutation tests for audit17.py, using only private copies of input data."""

from pathlib import Path
import subprocess
import sys
import tempfile

reader = Path(__file__).with_name("audit17.py").resolve()
root = Path(sys.argv[1]) if len(sys.argv) > 1 else reader.parent
if not __debug__:
    raise SystemExit("Run with assertions enabled")

tests = [
    ("missing red", "close17.py", "24 03 01 24\n", ""),
    ("duplicate red", "after16.py", "\n35 05\n", "\n35 05\n35 05\n"),
    ("occupied blue", "close17.py", "35 03 01 24", "35 01 01 24"),
    ("repeated withdrawal", "close17.py", "35 03 01 24", "35 03 01 04"),
    ("lost continuation", "reply46.txt", "1757 >\n", ""),
    ("pending endpoint", "reply46.txt", "17574889 4658", "17574889 4656"),
    ("wrong terminal", "reply46.txt", "17574889121A 02 =9P1", "17574889121A 02 =9D"),
    ("missing AB class", "replay15.cpp", '{1,"bc","de","de"}', '{1,"bd","de","de"}'),
]

with tempfile.TemporaryDirectory() as work:
    data = Path(work)
    for name in [
        "close17.py",
        "after15.py",
        "after16.py",
        "reply46.txt",
        "replay15.cpp",
    ]:
        (data / name).write_bytes((root / name).read_bytes())
    command = [sys.executable, "-B", str(reader), str(data)]
    clean = subprocess.run(command, capture_output=True, text=True, check=True)
    assert clean.stdout.endswith("OK\n")
    for what, name, a, b in tests:
        f = data / name
        text = f.read_text()
        assert text.count(a) == 1
        f.write_text(text.replace(a, b))
        bad = subprocess.run(command, capture_output=True, text=True)
        assert bad.returncode == 1 and any(
            x in bad.stderr for x in ("AssertionError", "KeyError")
        ), what
        f.write_text(text)
        print("Rejected", what)
