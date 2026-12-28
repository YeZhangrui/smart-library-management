# Python 3: python verify.py [path-to-gcc]
from pathlib import Path
import sys, tempfile, subprocess, shutil

root = Path(__file__).resolve().parent
gcc = sys.argv[1] if len(sys.argv) > 1 else (shutil.which("gcc") or r"E:\Dev-Cpp\TDM-GCC-64\bin\gcc.exe")
passed = 0
with tempfile.TemporaryDirectory() as tmp:
    tmp = Path(tmp)
    for p in sorted(root.glob("P*")):
        label = p.name[:2]
        src = tmp / (label + ".c")
        exe = tmp / (label + ".exe")
        shutil.copyfile(p / "solution.c", src)
        subprocess.run([gcc, "-std=c99", "-O2", "-Wall", "-Wextra", str(src), "-o", str(exe)], check=True)
        for inp in sorted((p / "testdata").glob("*.in")):
            expected = inp.with_suffix(".out").read_bytes().replace(b"\r\n", b"\n")
            actual = subprocess.run([str(exe)], input=inp.read_bytes(), stdout=subprocess.PIPE, check=True, timeout=10).stdout.replace(b"\r\n", b"\n")
            if expected != actual:
                raise RuntimeError(f"{label}: {inp.name} output mismatch")
            passed += 1
            print(label, inp.name, "PASS")
print("TOTAL PASS:", passed)
