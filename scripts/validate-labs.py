#!/usr/bin/env python3
"""Compile and execute the standalone C examples in all weekly labs."""
import os
from pathlib import Path
import re
import subprocess
import tempfile

ROOT = Path(__file__).resolve().parents[1]
BLOCK = re.compile(r"^\x60\x60\x60c[ \t]*\n(.*?)^\x60\x60\x60[ \t]*$", re.M | re.S)
FLAGS = ["-std=c11", "-Wall", "-Wextra", "-Werror", "-g",
         "-fsanitize=address,undefined", "-fno-sanitize-recover=all",
         "-fno-omit-frame-pointer", "-fno-pie", "-no-pie"]


def main():
    failures = []
    passed = 0
    env = dict(os.environ, ASAN_OPTIONS="detect_leaks=1:halt_on_error=1",
               UBSAN_OPTIONS="halt_on_error=1:print_stacktrace=1")
    with tempfile.TemporaryDirectory(prefix="aed-labs-") as tmp:
        for semester in ("aed-i", "aed-ii"):
            for week in range(1, 16):
                name = f"{semester}/semana-{week:02d}"
                path = ROOT / "docs" / semester / "laboratorios" / f"semana-{week:02d}.md"
                try:
                    blocks = BLOCK.findall(path.read_text(encoding="utf-8"))
                    programs = [s for s in blocks if re.search(r"\bint\s+main\s*\(", s)]
                    if len(programs) != 1:
                        raise ValueError(f"expected one standalone C program, found {len(programs)}")
                    work = Path(tmp) / semester / f"{week:02d}"
                    work.mkdir(parents=True)
                    src = work / "lab.c"
                    exe = work / "lab"
                    src.write_text(programs[0], encoding="utf-8")
                    for cmd, timeout in [(["gcc", *FLAGS, str(src), "-o", str(exe)], 60),
                                         ([str(exe)], 10)]:
                        result = subprocess.run(cmd, cwd=work, env=env, capture_output=True,
                                                text=True, timeout=timeout)
                        if result.returncode:
                            raise RuntimeError(f"{cmd[0]} exited {result.returncode}\n{result.stdout}{result.stderr}")
                    passed += 1
                    print(f"PASS {name}", flush=True)
                except (OSError, ValueError, RuntimeError, subprocess.TimeoutExpired) as exc:
                    failures.append(name)
                    print(f"FAIL {name}: {exc}", flush=True)
    print(f"\n{passed}/30 laboratories passed; {len(failures)} failed.")
    return int(bool(failures))


if __name__ == "__main__":
    raise SystemExit(main())
