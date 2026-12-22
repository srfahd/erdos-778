"""Corrupt copies of the published P11 stream and require rejection."""
from pathlib import Path
import subprocess
import sys
import tempfile


def check(reader, stream):
    good = Path(stream).read_bytes()
    if good[:1] != bytes([254]):
        raise ValueError("the split star must begin with a round")
    with tempfile.TemporaryDirectory() as work:
        path = Path(work) / "bad"

        def reject(label, data):
            path.write_bytes(data)
            test = subprocess.run([reader, str(path)], capture_output=True)
            if test.returncode == 0:
                raise RuntimeError(f"reader accepted {label}")
            print(f"Rejected {label}", flush=True)

        # First free red edge on the ten leaves is 10.
        reject("reply on a red edge", good[:1] + bytes([10]) + good[2:])
        reject("noncanonical reply", good[:1] + bytes([79]) + good[2:])
        reject("absent single", good[:1] + bytes([0]) + good[2:])
        reject("unsupported threshold", bytes([0, 11]) + good[2:])
        reject("repeated target vertex", bytes([1, 0]) + good[2:])
        reject("unattainable witness", bytes([0, 22]) + good[2:])
        reject("premature end", good[:12])
        reject("trailing byte", good + bytes([0]))


if __name__ == "__main__":
    check(*sys.argv[1:])
