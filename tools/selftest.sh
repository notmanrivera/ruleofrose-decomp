#!/bin/sh
# Quick checks of the tools themselves, before an edit reaches the loops
# (they run copies of the scripts, so a mistake shows up hours later):
#
#   tools/selftest.sh
#
# sh -n on every shell script, a compile of every Python tool, no CRLF in
# them, no control bytes (an editor's \1 turned into 0x01), and the generated
# files configure writes still parse. Prints FAIL lines and exits 1 on any.
cd "$(dirname "$0")/.."
PY=tools/.venv/Scripts/python.exe; [ -x "$PY" ] || PY=tools/.venv/bin/python
FAIL=0
for f in $(git ls-files 'tools/*.sh' 'tools/**/*.sh' 'tools/dock'); do
  sh -n "$f" 2>/dev/null || { echo "FAIL sh -n $f"; FAIL=1; }
done
"$PY" - <<'EOF' || FAIL=1
import pathlib, py_compile, subprocess, sys
bad = 0
files = subprocess.run(["git", "ls-files", "tools"], capture_output=True, text=True).stdout.split()
for f in files:
    p = pathlib.Path(f)
    if not p.is_file():
        continue
    b = p.read_bytes()
    if p.suffix in (".py", ".sh") or f == "tools/dock":
        if b"\r\n" in b:
            print(f"FAIL CRLF line endings: {f}"); bad = 1
        if any(c < 9 or 13 < c < 32 or c == 127 for c in b if c != 27):
            print(f"FAIL control byte in {f}"); bad = 1
    if p.suffix == ".py":
        try:
            py_compile.compile(f, doraise=True, cfile=None)
        except py_compile.PyCompileError as e:
            print(f"FAIL {f}: {e.msg.strip().splitlines()[-1]}"); bad = 1
sys.exit(bad)
EOF
# unit checks of the tools' own logic (tests/test_tools.py: what broke on 2026-12-01)
"$PY" tests/test_tools.py || FAIL=1
[ "$FAIL" = 0 ] && echo "selftest: OK" || echo "selftest: FAILED"
exit $FAIL
