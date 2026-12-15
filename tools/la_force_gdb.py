# gdb script, run by the ee-gcc2.96-force compiler's cc1plus wrapper
# (docker/eegcc296_heapfix.py) inside the ror-build image. Not a tool to run
# by hand: tools/la_force.py drives it.
#
# ee-gcc 2.96 decides at one place whether `symbol+offset($reg)` is a legal
# address (mips_legitimate_address_p; docs/EE_GCC_TECHNIQUES.md, "Host heap
# addresses"). The build's compiler always says yes, as SCE's hosts nearly
# always did. This script lets one compile say no for chosen symbols in
# chosen functions, to test whether a near miss is one of the rare places
# where the game's compile said no.
#
# Spec file ($LA_FORCE_SPEC), one rule a line:
#   list   <function|*>              log every decision of the function
#   reject <function|*> <key|*>      say no for that key in that function
# key: a symbol (D_00298DE8), symbol+offset for a CONST (D_006FBD80+10528),
# "label" for a jump table, "high" for a HIGH.
# The log ($LA_FORCE_SPEC.log) gets one line per listed decision:
#   <function> <key> <decision>
import os

import gdb

SITE = 0x0821B842       # start of the patched test in mips_legitimate_address_p
ACCEPT = 0x0821B851     # where the original code goes on "legal"
REJECT = 0x0821B870     # and on "not legal"
CODES = {76: None, 66: "const", 75: "label", 143: "high"}   # SYMBOL_REF CONST LABEL_REF HIGH

spec = os.environ["LA_FORCE_SPEC"]
lists, rejects = set(), set()
for line in open(spec):
    p = line.split()
    if len(p) >= 2 and p[0] == "list":
        lists.add(p[1])
    elif len(p) >= 3 and p[0] == "reject":
        rejects.add((p[1], p[2]))
log = open(spec + ".log", "a")

for c in ("set pagination off", "set confirm off", "set disable-randomization off",
          "set print inferior-events off", "set print thread-events off"):
    gdb.execute(c)


def word(addr):
    return int.from_bytes(gdb.selected_inferior().read_memory(addr, 4).tobytes(), "little")


def cstr(addr):
    return gdb.parse_and_eval("(char *)%d" % addr).string("latin-1")


def key_of(x, code):
    try:
        return key_of1(x, code)
    except (gdb.MemoryError, gdb.error):
        return CODES[code] or "symbol"


def key_of1(x, code):
    if code == 76:
        return cstr(word(x + 4))
    if code == 66:                                  # (const (plus (symbol_ref S) (const_int N)))
        plus = word(x + 4)
        if word(plus) & 0xFFFF == 83:               # PLUS
            a, b = word(plus + 4), word(plus + 12)  # rtunion slots are 8 bytes on i386
            if word(a) & 0xFFFF == 76 and word(b) & 0xFFFF == 63:
                n = word(b + 4)
                n = n - (1 << 32) if n & 0x80000000 else n
                return "%s%+d" % (cstr(word(a + 4)), n)
        return "const"
    return CODES[code]


gdb.Breakpoint("*0x%x" % SITE, internal=True).silent = True
gdb.execute("run", to_string=True)
while True:
    try:
        frame_pc = int(gdb.parse_and_eval("$pc")) & 0xFFFFFFFF
    except gdb.error:
        break                                       # the process has exited
    if frame_pc == SITE:
        code = int(gdb.parse_and_eval("*(int *)($ebp - 4)"))
        if code in CODES:
            x = int(gdb.parse_and_eval("$ebx")) & 0xFFFFFFFF
            fn = gdb.parse_and_eval("current_function_decl->decl.assembler_name->identifier.pointer").string()
            key = key_of(x, code)
            no = any(r in rejects for r in ((fn, key), (fn, "*"), ("*", key), ("*", "*")))
            if fn in lists or "*" in lists:
                log.write("%s %s %s\n" % (fn, key, "reject" if no else "accept"))
            gdb.execute("set $pc = 0x%x" % (REJECT if no else ACCEPT))
    try:
        gdb.execute("continue", to_string=True)
    except gdb.error:
        break
log.close()
code = gdb.parse_and_eval("$_exitcode")
gdb.execute("quit %d" % (int(code) if code.type.code != gdb.TYPE_CODE_VOID else 1))
