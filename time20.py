"""Run in the clean export described in k20games.md, passing its commit ID."""
import os
import platform
import subprocess
import sys
import time

if len(sys.argv) != 2:
    raise SystemExit("Pass the source commit ID as the only argument")

print("Source commit", sys.argv[1])
print("System", platform.system(), platform.release(), platform.machine())
print("Python", platform.python_version())
print(subprocess.check_output(["c++", "--version"], text=True).splitlines()[0])
print("UTC start", time.strftime("%F %T", time.gmtime()))
print(
    "Elapsed seconds from launch of sh check20.sh (merged stdout and stderr, line arrival time)",
    flush=True,
)
start = time.monotonic()
p = subprocess.Popen(
    ["sh", "check20.sh"],
    text=True,
    stdout=subprocess.PIPE,
    stderr=subprocess.STDOUT,
    env={**os.environ, "CXX": "c++", "PYTHONUNBUFFERED": "1"},
)
for line in p.stdout:
    print(f"{time.monotonic()-start:10.3f}  {line.rstrip()}", flush=True)
status = p.wait()
print(f"{time.monotonic()-start:10.3f}  exit code {status}")
print("UTC finish", time.strftime("%F %T", time.gmtime()))
sys.exit(status)
