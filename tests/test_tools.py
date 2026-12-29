"""Unit checks of the tools' own logic (no Docker, a second or two).

    tools/.venv/Scripts/python.exe tests/test_tools.py      # tools/selftest.sh runs it

Each case pins a behaviour that broke, or was new, on 2026-12-01. Prints a
FAIL line per broken case; exit status 1 on any.
"""
import sys
import tempfile
import traceback
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent.parent / "tools"))

FAILS = []


def case(fn):
    try:
        fn()
    except Exception:
        FAILS.append(fn.__name__)
        print(f"FAIL {fn.__name__}:\n" + "".join(traceback.format_exc().splitlines(True)[-3:]))
    return fn


@case
def c_struct_keeps_aligned_members():
    # a lazy regex once left a ")" and made every class with one opaque
    import perm_official as po
    out = po.c_struct("class T { public: int a; float v[4] __attribute__((aligned(16))); int b; };", {}, {})
    assert out and "float v[4]" in out and "int b;" in out, out


@case
def c_struct_drops_methods():
    import perm_official as po
    out = po.c_struct("class T { public: int a; int get() const; void set(int x); };", {}, {})
    assert out and "int a;" in out and "get" not in out and "set" not in out, out


@case
def fake_match_filter():
    import perm_official as po
    import re
    norm = lambda t: re.sub(r"0x[0-9A-Fa-f]+|\d+\.\d*f?", "N", t)  # noqa: E731
    for t in ("a = b + 0;", "x ^ 0", "volatile int q;", "a & -1"):
        assert po.FAKE.search(norm(t)), t
    for t in ("y = 0x10 + z;", "f = 1.0f - 0.5f;", "p - 0x4", "i - 1;"):
        assert not po.FAKE.search(norm(t)), t


@case
def asm_words_encodes_little_endian():
    import asm_words
    line = "    /* 118500 00218500 42780500 */  srl        $15, $5, 1 /* a note */"
    out = asm_words.words(line + "\n.align 2\n    /* 201E78 00301E78 */ .byte 0x00")
    first = out.split("\n")[0]
    assert ".word 0x00057842" in first and "/* a note */" not in first, first
    assert out.split("\n")[1] == ".align 2" and ".byte 0x00" in out.split("\n")[2]


@case
def impossible_kinds():
    import impossible as im
    assert im.kind_of("lqc2", "$vf4, 0x0($5)") == "vu0"
    assert im.kind_of("vmulx.xyzw", "") == "vu0"
    assert im.kind_of("break", "7") is None          # gcc's division trap
    assert im.kind_of("por", "$2, $3, $zero") is None  # a 128-bit move
    assert im.kind_of("madd.s", "") == "fpacc"
    assert im.kind_of("ei", "") == "system"


@case
def m2c_drop_vu0_functions():
    import auto_m2c as auto
    text = ("glabel f\n    /* 0 0 0 */  addu $2, $4, $5\nendlabel f\n"
            "glabel g\n    /* 4 4 0 */  lqc2 $vf4, 0x0($5)\nendlabel g\n")
    out = auto.drop_functions(text, lambda b: auto.VU0_OP.search(b))
    assert "glabel f" in out and "glabel g" not in out, out


@case
def m2c_ctx_method_class_and_incomplete():
    import m2c_ctx
    assert m2c_ctx.method_class("MnuMap__vfunc_05") == "MnuMap"
    assert m2c_ctx.method_class("collideSphere__8DogModelP11DogModelHitPCff") == "DogModel"
    assert m2c_ctx.method_class("func_0012FEF8") is None
    text = ("typedef struct A A;\ntypedef struct B B;\nstruct B {\n    int x;\n    A inner;\n    int y;\n};\n")
    cut = m2c_ctx.fix_incomplete(text, {})
    assert "int x;" in cut and "A inner" not in cut and "int y;" not in cut, cut
    sized = m2c_ctx.fix_incomplete(text, {"A": 0x10})
    assert "struct A { char _opaque[0x10]; };" in sized and "A inner;" in sized, sized


@case
def fill_incomplete_uses_header_offsets():
    # a by-value member of a class the converter could not lay out becomes
    # bytes of its exact slot (MagScene::m_actor, from magscene.h's comments)
    import perm_official as po
    t = "typedef struct DogActor DogActor;\nstruct MagScene {\n    int a;\n    DogActor m_actor[8];\n    int b;\n};"
    out = po.fill_incomplete(t)
    assert "unsigned char m_actor[0x26800];" in out and "int b;" in out, out


@case
def oracle_tells_same_from_mutated():
    # the behaviour oracle must see a one-constant mutation, and see a
    # function as equal to itself (needs the ROM and asm/: skipped without)
    import oracle
    o = oracle.original("mw/i3d", "func_002371E0")
    if o is None or not (oracle.ROOT / "build/SLUS_214.48.rom").exists():
        return
    addr, game, _ = o
    words = [int.from_bytes(game[i:i + 4], "little") for i in range(0, len(game), 4)]
    k = next(i for i, w in enumerate(words) if (w & 0xFFFF0000) in (0x24020000, 0x34020000) and (w & 0xFFFF) == 1)
    words[k] = (words[k] & 0xFFFF0000) | 2
    bad = b"".join(w.to_bytes(4, "little") for w in words)
    assert all(oracle.run_once(game, addr, t) == oracle.run_once(game, addr, t) for t in range(4))
    assert any(oracle.run_once(game, addr, t) != oracle.run_once(bad, addr, t) for t in range(8))


@case
def attempt_normalizes_code():
    import attempt
    a = "// ---- declarations\nint f(void) { return 1; } // note"
    b = "// ---- declarations\n/* x */ int f(void)\n{\n    return 1;\n}"
    assert attempt.normalized(a) == attempt.normalized(b)


@case
def rules_check_counts_every_raw_offset_form():
    # 2026-12 review: *(int *)(p + 0x30) and (int)self + 0x29520 were not counted
    import rules_check as rc
    counted = ["x = M2C_FIELD(p, int *, 0x58);", "x = *(float *)((char *)p + 0x58);",
               "if (*(int *)(p + 0x30) != 0) {", "f((int)self + 0x29520);", "f((int)(p + 0x12540));"]
    for t in counted:
        assert len(rc.scan_text(t)[0]) == 1, t
    for t in ["q = (int *)(h + 1);", "x = p->m_radius;", "y = a[0x10];", "k = (int)(n + 1);"]:
        assert not rc.scan_text(t)[0], t
    nm = "#ifdef NON_MATCHING\n*(int *)(p + 0x30) = 1;\n#else\nINCLUDE_ASM(x, y);\n#endif\n"
    assert not rc.scan_text(nm)[0]


@case
def rules_check_reads_statements_not_lines():
    # 2026-12-13 second review (6.1): matched code is read statement by
    # statement, comments and strings aside, #define lines included
    import rules_check as rc
    assert len(rc.scan_text("x = *(float *)((char *)p\n        + 0x58);")[0]) == 1
    assert len(rc.scan_text("f((int)self\n  + 0x29520,\n  1);")[0]) == 1
    assert [ln for ln, _ in rc.scan_text("a = 1;\nb = M2C_FIELD(p,\n  int *, 0x58);\n")[0]] == [2]
    assert len(rc.scan_text("#define M2C_FIELD(p, t, o) (*(t)((char *)(p) + (o)))\n")[0]) == 1
    assert len(rc.scan_text("#define OBJ_HP(p) \\\n    (*(int *)((char *)(p) + 0x58))\n")[0]) == 1
    for t in ["// x = *(int *)(p + 0x30);", "/* (char *)p + 8\n   (int)self + 0x10 */ y = 1;",
              'puts("(char *)p + 8");', "#include \"m2c_macros.h\"",
              "STATIC_ASSERT(sizeof(*(int *)(p + 0x30)) == 4, int_size);",
              "#ifdef NON_MATCHING\n#if 1\nx = M2C_FIELD(p, int *, 8);\n#endif\n#else\nINCLUDE_ASM(x, y);\n#endif\n"]:
        assert not rc.scan_text(t)[0], t


@case
def rules_check_counts_the_second_review_offset_forms():
    # 2026-12-13 second review (6.2): each form, then a near miss that is not an offset
    import rules_check as rc
    pairs = [
        ("v = ((int *)sub)[1];", "v = ((int *)sub)[0];"),
        ("p = (char *)func_001D2BA8() + 0x120;", "n = func_001D2BA8() + 0x120;"),
        ("a = (char *)&D_007B2294 + i * 0x3C;", "a = (char *)&D_007B2294 + i * size;"),
        ("x = *((int *) (p + 0xC));", "x = *((int *) p);"),
        ("int f(int arg0) { return *(int *)(arg0 + 4); }", "float mat[16];\n*(int *)(mat + 8) = 0;"),
        ("q = (char *)self + offsetof(MagSystem, m_scene);", "n = offsetof(MagSystem, m_scene);"),
        ("p = &x->m_unk2BE60[0x2E5B0 - 0x2BE60];", "p = &x->m_unk2BE60[i - 1];"),
        ("f = (MagFaderView *)&self->m_unk41850;", "f = (void *)&self->m_unk41850;"),
        ("e = ((EmyOut **)self->m_unk48)[i];", "e = self->m_emy[i];"),
    ]
    for hit, miss in pairs:
        assert len(rc.scan_text(hit)[0]) == 1, hit
        assert not rc.scan_text(miss)[0], miss
    assert not rc.scan_text("f = (MagFaderView *)&self->m_fader;")[0]
    assert not rc.scan_text("v = ((int *)sub)[i];")[0]


@case
def rules_check_counts_ps2_layout_constants():
    # 2026-12-13 second review (6.2): sizes and member offsets the PC build lays
    # out differently, wherever they are written, but not in asserts or tables
    import rules_check as rc
    for t in ["int off = 0x12540;", "char pad00[0x2920];", "d = (DogActor *)((char *)base + idx * 0x4d0);",
              "m = self->m_s2dMes + 0x42BB0;", "x = no * 0x520;"]:
        assert len(rc.scan_text(t)[0]) == 1, t
    for t in ["STATIC_ASSERT(sizeof(DogActor) == 0x4D0, DogActor_size);",
              "static_assert(offsetof(MagScene, m_actor) == 0x2920, \"m_actor\");",
              "static const int sizes[] = {\n    0x20, 0x4D0,\n    0x3B0,\n};", "x = 0x4D01;", "x = 0x14D0;"]:
        assert not rc.scan_text(t)[0], t
    assert len(rc.scan_text("static int f(char *p) { return *(int *)(p + 0x2920); }")[0]) == 1


@case
def rules_check_counts_unprototyped_declarations():
    # 2026-12-13 second review (6.4): (...) hides the parameters; a real
    # variadic function names its first one
    import rules_check as rc
    for t in ['extern "C" int func_001F184C(...);', "void func_00100000(...);",
              'extern "C" int fn(...) asm("func_001F184C");']:
        assert len(rc.scan_text(t)[1]) == 1, t
    for t in ["int printf(const char *, ...);", "#define LOG(...) printf(__VA_ARGS__)", "f(a, b);",
              'extern "C" int func_001F184C(int, float);']:
        assert not rc.scan_text(t)[1], t


@case
def rules_check_counts_conflicting_declarations():
    # 2026-12-13 second review (6.4): a symbol declared with another type than its
    # definition (or, without one, its header) in another file
    import rules_check as rc
    others = {"src/a.cpp": 'extern "C" int func_00100000(MagScene *scene, int n) { return n; }\nint D_00200000[4];\n',
              "include/b.h": 'extern "C" void func_00100008(int);\n'}
    bad = rc.scan_text('extern "C" int func_00100000(int, int);\nextern "C" int func_00100008(int);\n'
                       "extern float D_00200000;\n", others)[1]
    assert [ln for ln, _ in bad] == [1, 2, 3], bad
    assert "src/a.cpp:1" in bad[0][1] and "include/b.h:1" in bad[1][1]
    good = ('extern "C" int func_00100000(struct MagScene *, int count);\nextern "C" void func_00100008(int x);\n'
            "extern int D_00200000[];\nint func_00100010(int);\n")
    assert not rc.scan_text(good, dict(others, **{"src/c.cpp": "int func_00100010(float);\n"}))[1]
    # the symbols inside a table's initializer are not declared by it
    table = ("extern char D_00200010[7][0x40];\n"
             'Entry D_00200020[] = {\n    { 0, D_00200010[0], "a" },\n    { 1, D_00200010[1], "b" },\n};\n')
    assert not rc.scan_text(table, {})[1], rc.scan_text(table, {})[1]
    # nothing to go by: two files disagree, both count
    assert len(rc.scan_text('extern "C" int func_00100020(int);', {"src/c.cpp": 'extern "C" int func_00100020(char *);'})[1]) == 1
    # a matched definition is right; one in NON_MATCHING is not a definition
    nm = {"src/a.cpp": '#ifdef NON_MATCHING\nextern "C" int func_00100030(int a) { return a; }\n#endif\n'
                       'extern "C" int func_00100030(int);\n'}
    assert not rc.scan_text('extern "C" int func_00100030(int);', nm)[1]


@case
def rules_check_counts_permuter_leftovers():
    # 2026-12-13 second review (6.5): decomp-permuter's names in matched code
    import rules_check as rc
    assert len(rc.scan_text("int new_var2 = a;\nx = new_var2 + new_var;\n__typeof__(x) perm_tmp;")[2]) == 5
    for t in ["int new_variable;", "renew_var(1);", "// new_var", 'puts("new_var");',
              "#ifdef NON_MATCHING\nint new_var;\n#else\nINCLUDE_ASM(x, y);\n#endif\n"]:
        assert not rc.scan_text(t)[2], t


@case
def rules_check_reads_old_and_new_baselines():
    import tempfile
    import rules_check as rc
    keep = rc.BASELINE
    try:
        with tempfile.TemporaryDirectory() as d:
            rc.BASELINE = Path(d) / "b.tsv"
            rc.BASELINE.write_text("# file\tx\ty\na/b\t3\t2\nc/d\t1\t0\t4\n", encoding="utf8")
            base = rc.load_baseline()
            assert base == {"a/b": (3, 2, 0), "c/d": (1, 0, 4)}, base
            w = rc.worse("a/b", base, ([0] * 3, [0] * 2, [0]))
            assert "permuter leftovers" in w and "raw offsets" not in w, w
            assert rc.worse("c/d", base, ([0], [], [0, 0, 0, 0])) == ""
    finally:
        rc.BASELINE = keep


@case
def host_check_fatal_is_never_better():
    # one fatal error replaces the 3 errors of the baseline: worse, not better
    import host_check as hc
    r = {"gcc": ["a.cpp:1:10: fatal error: x.h: No such file or directory"], "clang": []}
    assert hc.worse(r, {"gcc": 3, "clang": 0}) == ["gcc"]
    assert hc.worse({"gcc": ["a.cpp:2: error: x"], "clang": []}, {"gcc": 3, "clang": 0}) == []


@case
def host_check_refuses_a_shift_by_the_whole_type():
    # 2026-12-24: `(long)seed * n >> 32` made every random number of the PC
    # port wrong. clang sees it, and only without -w, which wins over -Werror=.
    import host_check as hc
    clang = f"{hc.COMPILERS['clang']} {hc.COMMON}".split()
    assert "-Werror=shift-count-overflow" in clang and "-w" not in clang, clang
    assert "-w" in hc.COMPILERS["gcc"].split()


@case
def host_check_compiles_a_copy_of_the_sources():
    # 2026-12-21: clang mapped a stale magscene.h from Docker's bind mount and
    # reported a member that had just been added as missing
    import host_check as hc
    import layout_check as lc
    from types import SimpleNamespace
    seen = []

    def run(args, **kw):
        seen.append(args[-1])
        return SimpleNamespace(returncode=0, stderr="", stdout="@@@ a/b.cpp gcc 0\n@@@ a/b.cpp clang 0\n")

    keep = hc.subprocess
    hc.subprocess = SimpleNamespace(run=run)
    try:
        assert hc.check(["a/b"]) == {"a/b": {"gcc": [], "clang": []}}
    finally:
        hc.subprocess = keep
    for script in (seen[0], lc.COPY):
        assert "cp -r /work/src /work/include $W" in script and "cd $W/src" in script, script
        assert "cd /work/src" not in script, script


@case
def includers_see_angle_and_local_includes():
    import includers_check as ic
    assert ic.INCLUDE.findall('#include <sdk/string.h>\n# include "sndman.h"\n') == ["sdk/string.h", "sndman.h"]


@case
def includers_verdict_is_match_pys_not_its_last_output_line():
    # 2026-12-20: fix_hi16 writes "(as 2.10 bug)" to stderr after the report,
    # and includers_check read the last line of stdout+stderr as the verdict,
    # calling matching files (game/gamtrg, ...) mismatches and blocking merges
    import includers_check as ic
    import match

    def noisy_ok(name):
        print(f"{name}: .text+0x4164: 0x8C220000 -> lui $1 (as 2.10 bug)", file=sys.stderr)
        return True, [f"{name}  (.text at 0x00100000)", "OK: object matches"]

    assert ic.verdict("game/gamtrg", noisy_ok) == (True, "OK: object matches")

    def clean_bad(name):
        return False, [f"{name}  (.text at 0x00100000)", "  .text size 0x8, original file spans 0xC", "NOT MATCHING"]

    ok, last = ic.verdict("unk/x", clean_bad)
    assert not ok and last == "NOT MATCHING", (ok, last)

    def broken(name):
        raise match.CompileError("a.cpp:1: error: bad\n")

    ok, last = ic.verdict("unk/x", broken)
    assert not ok and last.startswith("compile error:") and "bad" in last, (ok, last)


@case
def inline_asm_counts_statements_not_include_asm():
    # 2026-12-11 review: the diff's text filter missed __asm__ __volatile__ and
    # friends; the -S output marks each asm statement with #APP. INCLUDE_ASM is
    # file-scope asm, #APP too but outside any function: not counted.
    import inline_asm_check as ia
    s = ("@@@ a/x\n #APP\n\t.include \"asm/nonmatchings/a/x/f.s\"\n #NO_APP\n"
         "\t.ent\tg\ng:\n #APP\n\tnop\n #NO_APP\n\tjr\t$31\n\t.end\tg\n"
         "@@@ a/y\n\t.ent\th\nh:\n\tjr\t$31\n\t.end\th\n@@@FAIL a/z\n")
    assert ia.parse(s, ["a/x", "a/y"]) == ({"a/x": 1, "a/y": 0}, ["a/z"])


@case
def inline_asm_script_does_not_go_on_the_command_line():
    # 2026-12-24: a class header with 90 includers made a `sh -c` script over
    # Windows' 32 KB limit (WinError 206) and stopped the merge
    from types import SimpleNamespace
    import inline_asm_check as ia
    names, seen = [f"a/f{i}" for i in range(200)], {}

    def run(cmd, **kw):
        seen.update(kw, cmd=cmd)
        return SimpleNamespace(stdout="".join(f"@@@ {n}\n@@@E {n}\nint x;\n@@@/E\n" for n in names).encode())
    real, docker, args = ia.subprocess, ia.match.docker, ia.match.image_args
    ia.subprocess, ia.match.docker, ia.match.image_args = SimpleNamespace(run=run), lambda: "docker", lambda: ["img"]
    try:
        pre = {}
        assert ia.count(names, pre) == {n: 0 for n in names} and len(pre) == 200
    finally:
        ia.subprocess, ia.match.docker, ia.match.image_args = real, docker, args
    assert sum(map(len, seen["cmd"])) < 1000 and b"\r" not in seen["input"] and b"@@@ a/f199" in seen["input"]


@case
def inline_asm_lets_only_the_sdk_copy_through():
    # Owner's exception of 2026-12-22: exactly `lq $6` + `sq $6` as
    # include/sdk/vu0copy.h writes it; anything more or other still counts.
    import tempfile
    from pathlib import Path as P
    import inline_asm_check as ia
    fn = "@@@ a/x\n\t.ent\tg\ng:\n #APP\n%s #NO_APP\n\t.end\tg\n"
    pair = "\tlq $6, 0($2)\n\tsq $6, 0($sp)\n"
    n = lambda body: ia.parse(fn % body, ["a/x"])[0]["a/x"]
    assert n(pair) == 0
    assert n(pair + "\tnop\n") == 1 and n("\tlq $6, 0($2)\n") == 1
    assert n(pair.replace("$6", "$7")) == 1 and n(pair.replace("0($sp)", "16($sp)")) == 1
    assert ia.copy_spelled() == []
    with tempfile.TemporaryDirectory() as d:
        for f in ("src/a/x.cpp", "include/sdk/vu0copy.h"):
            p = P(d, f)
            p.parent.mkdir(parents=True, exist_ok=True)
            p.write_text('asm volatile("lq $6, 0(%1)\\n\\tsq $6, 0(%0)");\n')
        assert ia.copy_spelled(P(d)) == ["src/a/x.cpp"]


@case
def inline_asm_lets_only_the_emergency_stop_through():
    # Owner's exception of 2026-12-23: a lone `break 0`, from include/debug_break.h
    import tempfile
    from pathlib import Path as P
    import inline_asm_check as ia
    fn = "@@@ a/x\n\t.ent\tg\ng:\n #APP\n%s #NO_APP\n\t.end\tg\n"
    n = lambda body: ia.parse(fn % body, ["a/x"])[0]["a/x"]
    assert n("\tbreak 0\n") == 0
    assert n("\tbreak 0\n\tnop\n") == 1 and n("\tbreak 7\n") == 1 and n("\tnop\n") == 1
    with tempfile.TemporaryDirectory() as d:
        for f, t in (("src/a/x.cpp", '__asm__("break 0");'), ("src/a/y.cpp", 'puts("break it");'),
                     ("include/debug_break.h", 'asm volatile("break 0");')):
            p = P(d, f)
            p.parent.mkdir(parents=True, exist_ok=True)
            p.write_text(t + "\n")
        assert ia.copy_spelled(P(d)) == ["src/a/x.cpp"]


@case
def inline_asm_lets_only_the_sdk_exit_handler_through():
    # Owner's exception of 2026-12-28: `sync.l; ei`, from include/sdk/eekernel.h
    import tempfile
    from pathlib import Path as P
    import inline_asm_check as ia
    fn = "@@@ a/x\n\t.ent\tg\ng:\n #APP\n%s #NO_APP\n\t.end\tg\n"
    n = lambda body: ia.parse(fn % body, ["a/x"])[0]["a/x"]
    assert n("\tsync.l; ei\n") == 0 and n("\tsync.l\n\tei\n") == 0
    assert n("\tei\n") == 1 and n("\tsync.l\n") == 1 and n("\tsync.l; ei; nop\n") == 1
    assert n("\tsync.l; di\n") == 1 and n("\tsync.p; ei\n") == 1
    with tempfile.TemporaryDirectory() as d:
        for f, t in (("src/a/x.cpp", '__asm__ volatile("sync.l; ei");'), ("src/a/y.cpp", 'asm("ei");'),
                     ("src/a/z.cpp", "ExitHandler();"), ("include/sdk/eekernel.h", '__asm__ volatile("sync.l; ei")')):
            p = P(d, f)
            p.parent.mkdir(parents=True, exist_ok=True)
            p.write_text(t + "\n")
        assert ia.copy_spelled(P(d)) == ["src/a/x.cpp", "src/a/y.cpp"]


@case
def port_sources_stay_out_of_the_ps2_build():
    # src/port/libvu0.cpp is PC-only: configure.py must not hand it to ee-gcc
    # and the linker, and split_files.py has no asm/port/*.s to read for it
    import split_files as sf
    from pathlib import Path as P
    assert not sf.game_source(P("port/libvu0.cpp"))
    assert sf.game_source(P("mw/i3d.cpp")) and sf.game_source(P("sdk/libvu0/libvu0.cpp"))
    assert sf.game_source(P("portal.cpp")) and sf.game_source(P("unk/port.cpp"))
    assert all(sf.game_source(p.relative_to(sf.ROOT / "src")) for p in sf.game_sources())


@case
def pine_requests_and_replies():
    # pcsx2/PINE.cpp: u32 size (itself included), opcodes back to back;
    # reply: u32 size, status byte, results in order
    import struct
    import pine
    cmds = [(pine.READ32, 0x0082A010), (pine.WRITE32, 0x0082A018, 1), (pine.STATUS,), (pine.SAVE_STATE, 3)]
    req = pine.encode(cmds)
    assert req == struct.pack("<I", 4 + 5 + 9 + 1 + 2) + b"\2\x10\xA0\x82\0" + b"\6\x18\xA0\x82\0\1\0\0\0" + b"\x0F" + b"\x09\3"
    rep = struct.pack("<IB", 13, 0) + struct.pack("<II", 0xDEADBEEF, 1)
    assert pine.decode(cmds, rep) == [0xDEADBEEF, None, 1, None]
    try:
        pine.decode(cmds, struct.pack("<IB", 5, 0xFF))
        raise AssertionError("a failed batch must raise")
    except pine.PineError:
        pass


def _pad_emu(steps=(), mode=None, freeze_at=0, sync=0):
    """The pad hook (tools/nm_pad.py) in unicorn, with a fake scePad2Read
    that copies the 'controller' at 0x200100 into the BedPad at 0x200000."""
    import struct
    import nm_pad
    from unicorn import Uc, UC_ARCH_MIPS, UC_MODE_MIPS32, UC_MODE_LITTLE_ENDIAN
    from unicorn import mips_const as M
    H, PAD, CALLER = 0x00829000, 0x00200000, 0x00300000
    uc = Uc(UC_ARCH_MIPS, UC_MODE_MIPS32 + UC_MODE_LITTLE_ENDIAN)
    for base, size in ((0x00100000, 0x1000), (0x0026B000, 0x1000), (PAD, 0x1000), (CALLER, 0x1000),
                       (H, nm_pad.H_SIZE), ((nm_pad.GAMMAN + 0x21000) & ~0xFFF, 0x3000)):
        uc.mem_map(base, size)
    uc.mem_write(H, nm_pad.harness(H, steps, mode, freeze_at, sync))
    stub = nm_pad.Asm(nm_pad.SCE_PAD2_READ)
    stub.lui("t0", 0x20)
    stub.lw("t1", 0x100, "t0")
    stub.sh("t1", 0, "a1")
    stub.lw("t1", 0x104, "t0")
    stub.sh("t1", 2, "a1")
    stub.srl("t1", "t1", 16)
    stub.sh("t1", 4, "a1")
    stub.addiu("v0", "zero", 1)
    stub.jr("ra")
    stub.nop()
    uc.mem_write(nm_pad.SCE_PAD2_READ, stub.assemble())
    uc.mem_write(CALLER, struct.pack("<2I", nm_pad.call_word(H), 0))

    def read(buttons_low=0xFFFF, sticks=0x80808080, port=0, limit=0, on_spin=None):
        uc.mem_write(PAD + 0x100, struct.pack("<II", buttons_low, sticks))
        uc.mem_write(PAD + 0x24, struct.pack("<i", port))
        uc.reg_write(M.UC_MIPS_REG_SP, 0x00100800)
        uc.reg_write(M.UC_MIPS_REG_A1, PAD)
        uc.reg_write(M.UC_MIPS_REG_S0, 0x1234)
        uc.emu_start(CALLER, CALLER + 8, count=limit or 100000)
        assert uc.reg_read(M.UC_MIPS_REG_PC) == CALLER + 8, hex(uc.reg_read(M.UC_MIPS_REG_PC))
        assert uc.reg_read(M.UC_MIPS_REG_V0) == 1 and uc.reg_read(M.UC_MIPS_REG_SP) == 0x00100800
        assert uc.reg_read(M.UC_MIPS_REG_S0) == 0x1234
        b, = struct.unpack("<H", uc.mem_read(PAD, 2))
        st, = struct.unpack("<I", uc.mem_read(PAD + 2, 4))
        return (~b) & 0xFFFF, st

    def state(off):
        return struct.unpack("<I", uc.mem_read(H + nm_pad.H_STATE + off, 4))[0]
    return uc, read, state


def _unicorn():
    try:
        import unicorn  # noqa: F401
        return True
    except ImportError:
        print("SKIP pad hook cases: unicorn missing (requirements.txt)")
        return False


@case
def pad_hook_passes_and_counts():
    # 2026-12-13, phase 3: with no script the game's input is untouched
    if not _unicorn():
        return
    import nm_pad
    uc, read, state = _pad_emu()
    assert read(~nm_pad.BIT["CROSS"] & 0xFFFF, 0x11223344) == (nm_pad.BIT["CROSS"], 0x11223344)
    read()
    assert state(nm_pad.S_READS) == 2 and state(nm_pad.S_MAGIC) == nm_pad.MAGIC
    read(port=1)            # the second pad is not counted
    assert state(nm_pad.S_READS) == 2


@case
def pad_hook_replays_a_script_and_waits():
    if not _unicorn():
        return
    import struct
    import nm_pad
    steps = nm_pad.parse_script("2 CROSS lx=0\n1 START after @area==3\n")
    uc, read, state = _pad_emu(steps)
    cross = (nm_pad.BIT["CROSS"], nm_pad.sticks_word(lx=0))
    neutral = (0, 0x80808080)
    assert read(0) == cross and read(0) == cross        # real buttons (all down) are replaced
    assert read(0) == neutral and read(0) == neutral    # waiting for @area
    assert state(nm_pad.S_STEP) == 1 and state(nm_pad.S_COUNT) == 0
    uc.mem_write(nm_pad.NAMED["@area"], struct.pack("<I", 3))
    assert read(0) == (nm_pad.BIT["START"], 0x80808080)
    assert read(0) == neutral and state(nm_pad.S_STEP) == 2   # past the end: neutral
    assert state(nm_pad.S_READS) == 6


@case
def pad_hook_records_into_its_ring():
    if not _unicorn():
        return
    import struct
    import nm_pad
    uc, read, state = _pad_emu(mode=nm_pad.MODE_RECORD, sync=nm_pad.NAMED["@area"])
    uc.mem_write(nm_pad.NAMED["@area"], struct.pack("<I", 0x10007))
    read(~nm_pad.BIT["CIRCLE"] & 0xFFFF, 0x01020304)
    read()
    assert state(nm_pad.S_REC_COUNT) == 2
    recs = nm_pad.decode_records(bytes(uc.mem_read(0x00829000 + nm_pad.H_RING, 16)))
    assert recs == [(nm_pad.BIT["CIRCLE"], 7, 0x01020304), (0, 7, 0x80808080)], recs


@case
def pad_hook_freezes_until_released():
    if not _unicorn():
        return
    import struct
    import nm_pad
    from unicorn import UC_HOOK_CODE
    uc, read, state = _pad_emu(freeze_at=2)
    seen = []

    def spin(uc_, addr, size, _):
        seen.append(state(nm_pad.S_FROZEN))
        if len(seen) == 40:
            uc_.mem_write(0x00829000 + nm_pad.H_STATE + nm_pad.S_RELEASE, struct.pack("<I", 1))
    read()
    loop = [i for i in range(0, 0x400, 4)
            if struct.unpack("<I", uc.mem_read(0x00829000 + i, 4))[0] == 0x8D0B0018]   # lw t3, release
    assert len(loop) == 1
    uc.hook_add(UC_HOOK_CODE, spin, begin=0x00829000 + loop[0], end=0x00829000 + loop[0])
    read()
    assert len(seen) == 40 and all(seen) and state(nm_pad.S_FROZEN) == 0 and state(nm_pad.S_RELEASE) == 0


@case
def pad_script_and_p2m2_layouts():
    # PCSX2's .p2m2 (pcsx2/Recording/InputRecordingFile.h, PadData.cpp):
    # 561-byte header, frames from byte 570, 36 bytes a frame, active-low
    import nm_pad
    text = "60 -\n2 START\n3 CROSS+UP ly=0 after 0x007A323C==0x3/0xFF\n"
    steps = nm_pad.parse_script(text)
    assert [nm_pad.format_step(*s) for s in steps] == ["60 -", "2 START", "3 UP+CROSS ly=0 after @area==0x3/0xFF"]
    data = nm_pad.write_p2m2(nm_pad.steps_to_frames(steps), game="SLUS-21448")
    assert len(data) == 570 + 36 * 65 and data[0] == 1
    o = 570 + 36 * 62
    assert data[o] == 0xFF & ~0x10 and data[o + 1] == 0xFF & ~0x40 and data[o + 5] == 0 and data[o + 12] == 0xFF
    hdr, frames = nm_pad.read_p2m2(data)
    assert hdr["frames"] == 65 and hdr["game"] == "SLUS-21448" and not hdr["from_savestate"]
    assert [s[:3] for s in nm_pad.frames_to_steps(frames)] == [s[:3] for s in steps]


@case
def pad_recording_waits_where_the_game_moved_on():
    import nm_pad
    a = nm_pad.NAMED["@area"]
    recs = [(0, 1, 0x80808080)] * 3 + [(0, 2, 0x80808080), (16384, 2, 0x80808080)]
    assert nm_pad.records_to_steps(recs, a) == [(3, 0, 0x80808080, 0, 0, 0), (1, 0, 0x80808080, a, 2, 0xFFFF),
                                                (1, 16384, 0x80808080, 0, 0, 0)]


@case
def nm_state_patches_a_savestate():
    # one harness state takes any draft build: only code and cave differ
    import io
    import struct
    import zipfile
    import nm_state

    def elf(segs):
        hdr = b"\x7fELF\x01\x01\x01" + bytes(9) + struct.pack("<HHIIIIIHHHHHH", 2, 8, 1, 0x100008, 52, 0, 0,
                                                                 52, 32, len(segs), 40, 0, 0)
        ph, body, off = b"", b"", 52 + 32 * len(segs)
        for va, data, flags in segs:
            ph += struct.pack("<8I", 1, off + len(body), va, va, len(data), len(data), flags, 16)
            body += data
        return hdr + ph + body
    h = elf([(0x100000, bytes(64), 5), (0x300000, bytes(32), 6), (0x829000, bytes(64), 7)])
    d = elf([(0x100000, bytes(8) + b"\x01\x02\x03\x04" + bytes(52), 5), (0x300000, bytes(32), 6),
             (0x829000, bytes(16) + b"draft" + bytes(43), 7)])
    assert nm_state.elf_crc(b"\1\0\0\0\2\0\0\0\7") == 3
    assert nm_state.slot_name("SLUS-21448", 0xABCDEF01, 1) == "SLUS-21448 (ABCDEF01).01.p2s"
    delta = nm_state.elf_delta(h, d, nm_state.text_ranges(h) + [(0x829000, 0x831000)])
    assert delta == [(0x100008, b"\1\2\3\4"), (0x829010, b"draft\0\0\0")], delta
    bad = elf([(0x100000, bytes(64), 5), (0x300000, b"x" + bytes(31), 6), (0x829000, bytes(64), 7)])
    try:
        nm_state.elf_delta(h, bad, nm_state.text_ranges(h) + [(0x829000, 0x831000)])
        raise AssertionError("a data change must be refused")
    except ValueError:
        pass
    src, dst = io.BytesIO(), io.BytesIO()
    with zipfile.ZipFile(src, "w") as z:
        z.writestr("eeMemory.bin", bytes(nm_state.EE_SIZE), compress_type=zipfile.ZIP_DEFLATED)
        z.writestr("GS.bin", b"gs", compress_type=zipfile.ZIP_STORED)
    nm_state.patch_state(src, dst, delta)
    ee = nm_state.read_ee(dst)
    assert ee[0x100008:0x10000C] == b"\1\2\3\4" and ee[0x829010:0x829015] == b"draft"
    assert zipfile.ZipFile(dst).read("GS.bin") == b"gs"
    noise = nm_state.noise_mask(bytes(64), b"\0" * 16 + b"x" + bytes(47))
    assert nm_state.diff_ram(bytes(64), b"y" + bytes(15) + b"x" + bytes(31) + b"z" + bytes(15), noise=noise) \
        == [(0, 16), (48, 64)]


@case
def pine_requests_and_replies():
    # pcsx2/PINE.cpp: u32 size (itself included), opcodes back to back;
    # reply: u32 size, status byte, results in order
    import struct
    import pine
    cmds = [(pine.READ32, 0x0082A010), (pine.WRITE32, 0x0082A018, 1), (pine.STATUS,), (pine.SAVE_STATE, 3)]
    req = pine.encode(cmds)
    assert req == struct.pack("<I", 4 + 5 + 9 + 1 + 2) + b"\2\x10\xA0\x82\0" + b"\6\x18\xA0\x82\0\1\0\0\0" + b"\x0F" + b"\x09\3"
    rep = struct.pack("<IB", 13, 0) + struct.pack("<II", 0xDEADBEEF, 1)
    assert pine.decode(cmds, rep) == [0xDEADBEEF, None, 1, None]
    try:
        pine.decode(cmds, struct.pack("<IB", 5, 0xFF))
        raise AssertionError("a failed batch must raise")
    except pine.PineError:
        pass


@case
def layout_comment_is_the_first_on_its_line():
    # 2026-12-13 (layout_check): the offset right after the line's first `//`
    # counts; an offset later in a note, or inside a string, does not
    import layout_check as lc
    text = ("    int a;   // +0x10\n"
            "    int b;   // +0x14..+0x1F: a region\n"
            "    int c;   // was at +0x20\n"
            '    const char *d = "// +0x30"; // +0x24\n'
            "    int e;\n")
    assert lc.comment_offsets(text) == {1: 0x10, 2: 0x14, 4: 0x24}


def _loc(line, file=None):
    d = {"line": line}
    if file:
        d["file"] = file
    return {"loc": d, "range": {"begin": dict(d), "end": {"line": line}}}


@case
def layout_walker_follows_delta_coded_locations():
    # clang's JSON AST prints "file" only when it changes: a member after a
    # record from another header is still in its own file; the class that
    # introduces virtual functions is +4 on a PC, a derived one is not; an
    # anonymous struct's members are the outer record's; `struct {} m_x[4]`
    # members are relative to m_x[0]
    import layout_check as lc
    ast = {"kind": "TranslationUnitDecl", "inner": [
        {"kind": "CXXRecordDecl", "name": "B", "completeDefinition": True, **_loc(3, "b.h"),
         "definitionData": {"isPolymorphic": True}, "inner": [
            {"kind": "FieldDecl", "name": "m_a", **_loc(4)},
            {"kind": "CXXRecordDecl", "completeDefinition": True, **_loc(5), "inner": [
                {"kind": "FieldDecl", "name": "m_u", **_loc(6)}]},
            {"kind": "FieldDecl", "name": "", "isImplicit": True, **_loc(5)},
            {"kind": "CXXRecordDecl", "completeDefinition": True, **_loc(8), "inner": [
                {"kind": "FieldDecl", "name": "m_e", **_loc(9)}]},
            {"kind": "FieldDecl", "name": "m_x", "type": {"qualType": "struct (unnamed) [4]"}, **_loc(10)}]},
        {"kind": "CXXRecordDecl", "name": "D", "completeDefinition": True, **_loc(20, "d.h"),
         "bases": [{"type": {"qualType": "class B"}}], "definitionData": {"isPolymorphic": True}, "inner": [
            {"kind": "FieldDecl", "name": "m_d", **_loc(21)}]},
        {"kind": "FunctionDecl", "name": "f", **_loc(30), "inner": [
            {"kind": "CXXRecordDecl", "name": "L", "completeDefinition": True, **_loc(31), "inner": [
                {"kind": "FieldDecl", "name": "m_l", **_loc(32)}]}]}]}
    got = [(f["file"], f["line"], f["record"], f["member"], f["base"], f["vptr"], f["skip"])
           for f in lc.Walker().run(ast).fields]
    assert got == [("b.h", 4, "B", "m_a", None, True, None),
                   ("b.h", 6, "B", "m_u", None, True, None),
                   ("b.h", 9, "B", "m_x[0].m_e", "m_x[0]", False, None),
                   ("b.h", 10, "B", "m_x", None, True, None),
                   ("d.h", 21, "D", "m_d", None, False, None),
                   ("d.h", 32, None, "m_l", None, False, "function")], got


@case
def layout_vptr_pad_keeps_ps2_offsets():
    # members from a ROR_VPTR_PAD pad on are where the comment says on a PC
    # too (the vptr is in the pad); before it, and in other records, +4
    import layout_check as lc
    src = {("g.h", 2): "int m_rate; // +0x00", ("g.h", 3): "unsigned char m_pad[ROR_VPTR_PAD(0x38)];",
           ("g.h", 4): "char m_trg[8]; // +0x40", ("o.h", 7): "int m_x; // +0x00"}
    fields = [{"file": f, "line": n, "record": r, "vptr": True}
              for f, n, r in (("g.h", 2, "G"), ("g.h", 3, "G"), ("g.h", 4, "G"), ("o.h", 7, "O"))]
    out = list(lc.vptr_pads(fields, lambda f, n: src[(f, n)]))
    assert [e["vptr"] for e in out] == [True, False, False, True], out
    assert lc.expected({"offset": 0x40, "vptr": True}) == 0x44
    assert lc.expected({"offset": 0x40, "vptr": True}, ps2=True) == 0x40


@case
def layout_errors_of_every_compiler_are_read():
    # g++/clang++ print a column and "error:"; ee-gcc 2.96 prints neither
    import layout_check as lc
    for line, n in (("../build/layout_check/a_b.check.cpp:7:27: error: size of array is negative", 7),
                    ("a_b.check.cpp:12: size of array `ror_layout_8' is negative", 12)):
        m = lc.ERROR.match(line)
        assert m and int(m.group(2)) == n, line
    assert not lc.ERROR.match("a_b.check.cpp:12: warning: unused")
    assert lc.offset_expr({"record": "T", "member": "m_x[0].m_e", "base": "m_x[0]"}, False) == \
        "__builtin_offsetof(T, m_x[0].m_e) - __builtin_offsetof(T, m_x[0])"


@case
def layout_cache_keys_cover_comments_compilers_and_includes():
    import tempfile
    from unittest.mock import patch
    import layout_check as lc
    with tempfile.TemporaryDirectory() as tmp:
        root = Path(tmp)
        (root / "src").mkdir()
        (root / "include").mkdir()
        cpp = root / "src/a.cpp"
        header = root / "include/a.h"
        cpp.write_text("struct A { int a; // +0x0\n};\n")
        header.write_text("struct B { int b; // +0x0\n};\n")
        with patch.object(lc, "ROOT", root):
            original = lc.source_key(["a"], "compiler-A")
            for path in (cpp, header):
                saved = path.read_bytes()
                path.write_bytes(saved.replace(b"+0x0", b"+0x4"))
                assert lc.source_key(["a"], "compiler-A") != original
                path.write_bytes(saved)
                assert lc.source_key(["a"], "compiler-A") == original
            assert lc.source_key(["a"], "compiler-B") != original
            with patch.object(lc, "FLAGS", lc.FLAGS + " -DOTHER_LAYOUT"):
                assert lc.source_key(["a"], "compiler-A") != original


@case
def layout_cache_revalidates_preprocessed_inputs():
    import io
    import tarfile
    import tempfile
    from unittest.mock import patch
    import layout_check as lc

    fingerprint = "a" * 64
    previous_keys = []

    def dump(files, image, previous, **kw):
        previous_keys.append(previous)
        buf = io.BytesIO()
        with tarfile.open(fileobj=buf, mode="w") as tar:
            data = fingerprint.encode()
            info = tarfile.TarInfo("fingerprint")
            info.size = len(data)
            tar.addfile(info, io.BytesIO(data))
        buf.seek(0)
        return tarfile.open(fileobj=buf)

    with tempfile.TemporaryDirectory() as tmp:
        root = Path(tmp)
        (root / "src").mkdir()
        source = root / "src/a.cpp"
        source.write_text("struct A { int a; // +0x0\n};\n")
        entry = {"file": "src/a.cpp", "line": 1}
        result = [entry], [], {"src/a.cpp": {1: 0}}, {("src/a.cpp", 1)}
        with patch.object(lc, "ROOT", root), patch.object(lc, "OUT", root / "build"), \
                patch.object(lc, "host_image", return_value="compiler"), \
                patch.object(lc, "dump_asts", side_effect=dump), \
                patch.object(lc, "collect", return_value=result) as collect:
            assert lc.scan(["a"]) == result
            assert lc.scan(["a"]) == result
            assert collect.call_count == 1
            # A generated include changed without a source tree edit.
            fingerprint = "b" * 64
            assert lc.scan(["a"]) == result
            assert collect.call_count == 2
            # Failed preprocessing can never authorize cache reuse.
            fingerprint = "uncacheable"
            lc.scan(["a"])
            lc.scan(["a"])
            assert collect.call_count == 4
            source.write_text("struct A { int a; // +0x4\n};\n")
            lc.scan(["a"])
            assert previous_keys == ["", "a" * 64, "a" * 64, "b" * 64, "b" * 64, ""]


@case
def layout_compiler_checks_survive_a_warmed_cache():
    # Opt-in integration case (the normal selftest does not require Docker).
    import os
    import tempfile
    from unittest.mock import patch
    import layout_check as lc
    if os.environ.get("ROR_LAYOUT_INTEGRATION") != "1":
        return
    (lc.ROOT / "build").mkdir(exist_ok=True)
    with tempfile.TemporaryDirectory(dir=lc.ROOT / "build") as tmp:
        root = Path(tmp)
        (root / "src").mkdir()
        (root / "include").mkdir()
        header = root / "include/a.h"
        source = root / "src/a.cpp"
        header.write_text("struct H { int a; // +0x0\n};\n")
        source.write_text('#include "a.h"\nstruct C { int b; // +0x0\n};\n')
        with patch.object(lc, "ROOT", root), patch.object(lc, "OUT", root / "build/layout_check"):
            assert lc.run(["a"])[0] == []
            assert lc.run(["a"])[0] == []
            for path, record in ((header, "H"), (source, "C")):
                saved = path.read_bytes()
                try:
                    path.write_bytes(saved.replace(b"+0x0", b"+0x4"))
                    fails, _, _ = lc.run(["a"])
                    assert len(fails) == 1 and fails[0]["record"] == record, fails
                    assert set(fails[0]["got"]) == {"gcc", "clang"}, fails
                    assert len(lc.run(["a"])[0]) == 1
                finally:
                    path.write_bytes(saved)
                assert lc.run(["a"])[0] == []
            # A new member must be enumerated even with the old cache present.
            saved = header.read_bytes()
            try:
                header.write_bytes(saved.replace(b"};", b"int b; // +0x8\n};"))
                fails, _, _ = lc.run(["a"])
                assert len(fails) == 1 and fails[0]["member"] == "b", fails
            finally:
                header.write_bytes(saved)
            assert lc.run(["a"])[0] == []


@case
def scheduler_priorities_forward_dependences_and_luid():
    import sched_why as sw
    # A synthetic scheduler trace: the dep column counts predecessors,
    # whereas the UID list at the right contains forward dependencies.
    text = """
;;   -- basic block 0 from 1 to 50 -- after reload
;;   --- Region Dependences --- b 0 bb 0
;;      insn  code    bb   dep  prio  cost   blockage units
;;       10   188     0     0     5     1    0 -  0   alu : 60 50 40
;;       20   188     0     0     5     1    0 -  0   alu : 60 40
;;       30   188     0     0     4     1    0 -  0   alu : 40
;;       40   330     0     3     2     1    0 -  0   alu :
;;       50   248     0     1     1     1    0 -  0   alu :
;; Ready list (t =  0): 30 20 10
;; --> scheduling insn <<<10>>> on unit alu
;; --> scheduling insn <<<20>>> on unit alu
;; Ready list (t =  1): 30
;; --> scheduling insn <<<30>>> on unit alu
;;   -- basic block 1 from 2 to 60 -- after reload
;;   --- Region Dependences --- b 1 bb 0
;;       60   188     0     2     1     1    0 -  0   alu :
;; Ready list (t =  0): 60
;; --> scheduling insn <<<60>>> on unit alu
(note 1 0 10 [bb 0] NOTE_INSN_BASIC_BLOCK 0)
(insn 10 1 20 (set (reg:SI 4 a0) (const_int 1 [0x1])) 188 {move} (nil) (nil))
(insn 20 10 30 (set (reg:SI 5 a1) (const_int 2 [0x2])) 188 {move} (nil) (nil))
(insn 30 20 40 (set (reg:SI 6 a2) (const_int 3 [0x3])) 188 {move} (nil) (nil))
(call_insn 40 30 50 (parallel[
    (call (mem:SI (symbol_ref:SI ("foo")) 0) (const_int 0 [0x0]))
    (clobber (reg:SI 31 ra))]) 330 {call}
    (insn_list 10 (insn_list 20 (insn_list 30 (nil))))
    (insn_list:REG_LABEL 777 (nil))
    (expr_list (use (reg:SI 6 a2)) (expr_list (use (reg:SI 4 a0))
        (expr_list (use (reg:SI 5 a1)) (nil)))))
(jump_insn 50 40 2 (set (pc) (label_ref 2)) 248 {branch}
    (insn_list:REG_DEP_ANTI 10 (nil)) (nil))
(note 2 50 60 [bb 1] NOTE_INSN_BASIC_BLOCK 0)
(insn 60 2 0 (set (reg:SI 4 a0) (const_int 0 [0x0])) 188 {move}
    (insn_list:REG_DEP_OUTPUT 10 (insn_list:REG_DEP_OUTPUT 20 (nil))) (nil))
"""
    phase = sw.Phase(text)
    call = phase.calls[40]
    a, b, c = call.moves
    assert [m.reg for m in call.moves] == [4, 5, 6]
    assert a.value == "0x1" and phase.row(10).priority == 5
    assert phase.dependents(10) == ({50: "a", 40: "t"}, [60])
    assert phase.links[10][60] == "o" and 777 not in phase.links
    assert phase.reason(a, b) == "dependents"
    assert phase.reason(a, c) == "priority"

    tied = text.replace("alu : 60 40", "alu : 60 50 40").replace(
        "(insn_list:REG_DEP_ANTI 10 (nil))", "(insn_list:REG_DEP_ANTI 10 (insn_list:REG_DEP_ANTI 20 (nil)))")
    phase = sw.Phase(tied)
    a, b, _ = phase.calls[40].moves
    assert phase.reason(a, b) == "LUID"
    phase = sw.Phase(tied.replace(";;       20", ";;   +   20"))
    assert phase.row(20).grouped and phase.row(20).rank == 2
    assert phase.reason(*phase.calls[40].moves[:2]).startswith("unknown")
    phase = sw.Phase(text.replace("Ready list (t =  0): 30 20 10", "Ready list (t =  0): 30 10"))
    assert phase.reason(*phase.calls[40].moves[:2]).startswith("unknown")
    phase = sw.Phase(text.replace(";; --> scheduling insn <<<10>>>",
                                  ";; Ready-->Q: insn 20: queued for 1 cycles.\n"
                                  ";; --> scheduling insn <<<10>>>"))
    assert phase.reason(*phase.calls[40].moves[:2]).startswith("unknown")


@case
def scheduler_call_slots_and_repeated_targets():
    import sched_why as sw
    text = """
(note 1 0 10 [bb 0] NOTE_INSN_BASIC_BLOCK 0)
(insn 10 1 70 (set (reg:SI 4 a0) (reg:SI 16 s0)) 188 {move} (nil) (nil))
(insn 70 10 80 (sequence[
    (call_insn 40 10 20 (call (mem:SI (symbol_ref:SI ("foo")) 0)
        (const_int 0 [0x0])) 330 {call} (nil) (nil)
        (expr_list (use (reg:SI 5 a1)) (expr_list (use (reg:SI 4 a0)) (nil))))
    (insn 20 40 80 (set (reg:SI 5 a1) (const_int 3 [0x3])) 188 {move} (nil) (nil))
    ]) -1 (nil) (nil))
(insn 80 70 81 (set (reg:SI 5 a1) (const_int 4 [0x4])) 188 {move} (nil) (nil))
(insn 81 80 41 (set (reg:SF 44 f12) (reg:SF 32 f0)) 189 {move_float} (nil) (nil))
(call_insn 41 81 0 (call (mem:SI (symbol_ref:SI ("foo")) 0)
    (const_int 0 [0x0])) 330 {call} (nil) (nil)
    (expr_list (use (reg:SF 44 f12)) (expr_list (use (reg:SI 5 a1))
        (expr_list (use (reg:SI 4 a0)) (nil)))))
"""
    phase = sw.Phase(text)
    first, second = phase.calls.values()
    assert [m.reg for m in first.moves] == [4, 5]
    assert [m.source.delay for m in first.moves] == [False, True]
    assert first.missing == ()
    assert [m.source.uid for m in second.moves] == [80, 81]
    assert second.moves[1].reg == 44 and second.moves[1].value == "$f0"
    assert second.missing == (4,)
    assert sw.choose_calls([phase], "foo:2") == [(41, "foo", 2)]
    assert sw.choose_calls([phase], "foo:3") == []


@case
def nm_overlay_weakens_every_global_of_the_object():
    # ee-gcc 2.96's assembler made a draft's calls to its own file's functions
    # section-relative: they bound to .nm_dummy (never loaded) and the 15
    # breaks-boot drafts of 2026-12-13 crashed there. Weak names stay names.
    import nm_overlay as nm
    text = ('\t.globl\tfunc_A\nfunc_A:\n\tjal\tfunc_B\n'
            '\t.include "asm/nonmatchings/x/func_B.s"\n\t.include "asm/nonmatchings/x/D_1.s"\n')
    incs = {"asm/nonmatchings/x/func_B.s": "glabel func_B\nglabel func_B2, local\nalabel func_B3\n",
            "asm/nonmatchings/x/D_1.s": "dlabel D_1\njlabel L_1\n"}
    out = nm.weaken_globals(text, incs.get)
    weak = [l.split()[1] for l in out.splitlines() if l.strip().startswith(".weak")]
    assert weak == ["func_A", "func_B", "func_B3", "D_1"], weak
    assert out.startswith(text)


def _mips_binutils():
    import shutil
    if all(shutil.which("mips-linux-gnu-" + t) for t in ("as", "ld", "objcopy")):
        return True
    print("SKIP cave link cases: mips-linux-gnu binutils missing")
    return False


def _cave(tmp, draft_s, game_s="\t.text\n\t.globl target\n\t.type target,@function\ntarget:\n\tnop\n\tnop\n"):
    """A fake game ELF and a weakened draft object, as nm_overlay builds them."""
    import subprocess
    import nm_overlay as nm
    (tmp / "obj").mkdir(parents=True)
    (tmp / "g.s").write_text(game_s)
    (tmp / "d.s").write_text(draft_s)
    for n in ("g", "d"):
        subprocess.run(["mips-linux-gnu-as", "-EL", "-o", str(tmp / f"{n}.o"), str(tmp / f"{n}.s")], check=True)
    subprocess.run(["mips-linux-gnu-ld", "-EL", "-Ttext=0x100000", "-e", "target", "-o", str(tmp / "game.elf"),
                    str(tmp / "g.o")], check=True)
    w = tmp / "obj" / "d.w.o"
    subprocess.run(["mips-linux-gnu-objcopy", "--redefine-sym", "target=__nm_target", "--weaken",
                    str(tmp / "d.o"), str(w)], check=True)
    nm.GAME, nm.OUT = tmp / "game.elf", tmp
    return nm, w


DRAFT_S = """\t.section .text.target,"ax",@progbits
\t.globl target
\t.type target,@function
target:
\tjal helper
\tjr $31
\t.section .text.helper,"ax",@progbits
\t.type helper,@function
helper:
\tjr $31
\t.section .rodata
\t.word 0x12345678
"""


@case
def nm_overlay_links_each_object_once():
    # 2026-12-13 audit: the script named objects by basename and the command
    # line by absolute path, so ld loaded every object twice: two helpers,
    # .rodata and .data twice in the cave
    if not _mips_binutils():
        return
    import tempfile
    from pathlib import Path as P
    with tempfile.TemporaryDirectory() as t:
        nm, w = _cave(P(t), DRAFT_S)
        blob, end, syms = nm.link([(w, [".text.target", ".text.helper"], [])], 0x200000)
        r = __import__("subprocess").run(["mips-linux-gnu-objdump", "-h", str(P(t) / "cave.elf")],
                                         capture_output=True, text=True).stdout
        rodata = [ln.split() for ln in r.splitlines() if ".nm_rodata" in ln]
        assert rodata and int(rodata[0][2], 16) == 4, r
        assert blob.count(bytes.fromhex("78563412")) == 1
        assert 0x200000 <= syms["helper"] < end, hex(syms["helper"])


@case
def nm_overlay_keeps_functions_the_game_lacks():
    # 2026-12-13 audit: a global the draft's file defines but the game lacks
    # (a new helper, an inline never emitted out of line in the game) kept
    # only its weak copy, in the unloaded dummy: the draft jumped to 0x04...
    import nm_overlay as nm
    assert nm.cave_sections([".text.newf", ".gnu.linkonce.t.f__Fv", ".text.newf"], [".text.t"]) == \
        [".text.newf", ".gnu.linkonce.t.f__Fv"]
    g, w_, loc = "STT_FUNC", "STB_WEAK", "STB_LOCAL"
    assert nm.unloaded_calls({"a": (0x04000010, g, w_), "b": (0x200000, g, w_), "c": (0x04000020, g, w_),
                              "d": (0x04000000, "STT_OBJECT", w_), "e": (0x04000030, g, loc)}, {"c"}) == ["a"]
    if not _mips_binutils():
        return
    import tempfile
    from pathlib import Path as P
    draft = DRAFT_S.replace("jal helper", "jal newf") + (
        '\t.section .gnu.linkonce.t.newf,"ax",@progbits\n\t.weak newf\n\t.type newf,@function\n'
        'newf:\n\tjr $31\n')
    with tempfile.TemporaryDirectory() as t:
        nm_, w = _cave(P(t), draft)
        game = nm_.game_symbols()
        try:
            nm_.link([(w, [".text.target"], [])], 0x200000, game)
            ok = False
        except SystemExit as e:
            ok = True
            assert "newf" in str(e), e
        assert ok, "a call into the dummy must stop the link"
        blob, end, syms = nm_.link([(w, [".text.target"] + nm_.cave_sections([".gnu.linkonce.t.newf"], []), [])],
                                   0x200000, game)
        assert 0x200000 <= syms["newf"] < end, hex(syms["newf"])


@case
def nm_overlay_checks_drafts_before_patching():
    # 2026-12-13 audit: --list names were not normalized like positional
    # ones (src/a/b.cpp:f made a file "src/a/b.cpp"), and an alternate entry
    # (alabel, size 0) took the 8-byte jump over the code after it
    import nm_overlay as nm
    assert nm.parse_drafts(["src/a/b.cpp:f", "a/b:g", "c/d:h"]) == {"a/b": ["f", "g"], "c/d": ["h"]}
    g = {"f": (0x100000, 0x40), "alt": (0x100010, 0), "tiny": (0x100100, 4)}
    assert nm.unpatchable("f", g) is None
    assert "symbol table" in nm.unpatchable("nope", g)
    assert "8" in nm.unpatchable("alt", g) and "8" in nm.unpatchable("tiny", g)


@case
def nm_boot_finds_drafts_with_nested_conditionals():
    # 2026-12-13 audit: '#ifdef NON_MATCHING(.*?)#endif' stopped at a nested
    # #endif (an #ifdef TARGET_PS2 inside the draft): 9 of 413 drafts were
    # never boot-tested
    import nm_boot
    text = ('#ifdef NON_MATCHING\nint f() {\n#ifdef TARGET_PS2\n  a();\n#else\n  b();\n#endif\n}\n'
            '#else\nINCLUDE_ASM("asm/nonmatchings/x/y", f);\n#endif\n'
            '#ifdef NON_MATCHING\nint g() {}\n#else\nINCLUDE_ASM("asm/nonmatchings/x/y", g);\n#endif\n'
            '#ifdef NON_MATCHING\nint h() {}\n#endif\n'
            '#if 0\nINCLUDE_ASM("asm/nonmatchings/x/y", k);\n#endif\n')
    blocks = nm_boot.draft_blocks(text)
    assert [nm_boot.ASM.findall(fb) for _, fb in blocks] == [["f"], ["g"], []], blocks
    assert "b();" in blocks[0][0] and "INCLUDE_ASM" not in blocks[0][0]


@case
def nm_boot_reads_file_and_symbol_skips():
    # 2026-12-13 audit: r"SKIP (\S+?)(?::(\S+))? " read 'SKIP game/gamman: why'
    # as file "game/gamman:" (colon kept), so a file that did not build left
    # its drafts out of boot.tsv altogether instead of marking them skip
    import nm_boot
    b = [("game/gamman", "f1"), ("game/gamman", "f2"), ("unk/x", "g"), ("unk/x", "h")]
    out = ("SKIP game/gamman: failed: ee-cc ...\nSKIP unk/x:g not in the game's symbol table\n"
           "unk/x:h  game 00100000 (0x40 B) -> draft 00829000, counter 00829100\n")
    assert nm_boot.skipped_by(out, b) == {("game/gamman", "f1"), ("game/gamman", "f2"), ("unk/x", "g")}


@case
def nm_boot_confirms_a_lone_failure_and_flags_interactions():
    # 2026-12-13 audit: one failed boot of a lone draft made it breaks-boot
    # (no second try, counter not read), and a batch that failed while both
    # halves booted left every row reading ran-ok
    import nm_boot
    saved = {n: getattr(nm_boot, n) for n in ("build", "boot", "kill", "pine_read32")}
    boots = {}

    def build(batch, tag):
        return {k: i for i, k in enumerate(batch)}, set()

    def boot(tag, timeout):
        boots[tag] = boots.get(tag, 0) + 1
        return script(tag, boots[tag]), None
    import contextlib
    import io
    quiet = contextlib.redirect_stdout(io.StringIO())
    try:
        quiet.__enter__()
        nm_boot.build, nm_boot.boot, nm_boot.kill, nm_boot.pine_read32 = build, boot, lambda: None, lambda a: 1
        # x breaks the boot every time, y only on its first boot
        def script(tag, n):
            return "fail" if tag in ("t", "ta") or tag == "tb" and n == 1 else "ok"
        res = {}
        assert nm_boot.test([("f", "x"), ("f", "y")], "t", 1, res)
        assert res == {("f", "x"): ("breaks-boot", 1), ("f", "y"): ("flaky", 1)}, res
        # the pair fails, each alone boots
        boots.clear()

        def script(tag, n):  # noqa: F811
            return "fail" if tag == "t" else "ok"
        res = {}
        assert not nm_boot.test([("f", "x"), ("f", "y")], "t", 1, res)
        assert res == {("f", "x"): ("ran-ok?", 1), ("f", "y"): ("ran-ok?", 1)}, res
    finally:
        quiet.__exit__(None, None, None)
        for n, v in saved.items():
            setattr(nm_boot, n, v)


@case
def progress_subtracts_indented_include_asm():
    # 2026-12-13 audit: progress.py read only column-0 INCLUDE_ASM while
    # configure.py and merge_worker.sh read indented ones too: an indented one
    # counted its function as decompiled
    import progress
    text = ('INCLUDE_ASM("asm/nonmatchings/a/b", f);\n    INCLUDE_ASM("asm/nonmatchings/a/b", g);\n'
            '\tINCLUDE_ASM( "asm/nonmatchings/a/b" , h );\n// INCLUDE_ASM("asm/nonmatchings/a/b", k);\n'
            'INCLUDE_RODATA("asm/nonmatchings/a/b", D_1);\n')
    assert progress.asm_funcs(text) == ["f", "g", "h"]


@case
def a_file_keeps_its_bss_in_asm_with_the_marker():
    # 2026-12-23, unk/0018BD94: every function is C++, but 0x30 bytes of its
    # .bss are used by no code; the marker line keeps the section in asm
    import tempfile
    import configure
    with tempfile.TemporaryDirectory() as d:
        f = Path(d) / "x.cpp"
        for text, want in (("int f() { return 1; }\n", False),
                           ("// asm .data/.bss: 0x30 bytes nobody reads\nint f();\n", True),
                           ("// asm .data/.bss:\nint f();\n", False),
                           ('  INCLUDE_RODATA("asm/nonmatchings/x", D_1);\n', True),
                           # rx/filereq: its asm functions use C statics by name
                           ('// C .data/.bss: all here\nINCLUDE_ASM("asm/nonmatchings/x", f);\n', False),
                           ('// C .data/.bss:\nINCLUDE_ASM("asm/nonmatchings/x", f);\n', True)):
            f.write_text(text)
            assert configure.is_partial(f) == want, text


@case
def inline_asm_sees_file_scope_code_and_hidden_includes():
    # 2026-12-13 audit: a function written as a file-scope __asm__ (split over
    # lines) passed the diff's text filter, the -S count (no #APP inside a
    # function) and match.py (a plain FUNC symbol), and progress.py counted
    # it as decompiled; so did an INCLUDE_ASM behind another macro name
    import inline_asm_check as ia
    pre = ('# 1 "a/x.cpp"\n'
           '__asm__(".section .text\\n" "    .set noat\\n" "    .set noreorder\\n"\n'
           '        "    .include \\"asm/nonmatchings/a/x/f.s\\"\\n" "    .set reorder\\n" "    .set at\\n");\n'
           '__asm__(".section .text\\n" "    .set noat\\n" "    .set noreorder\\n"\n'
           '        "    .include \\"asm/nonmatchings/a/x/g.s\\"\\n" "    .set reorder\\n" "    .set at\\n");\n'
           '__asm__(".section .rodata\\n" "    .include \\"asm/nonmatchings/a/x/D_1.s\\"\\n" ".section .text");\n'
           '__asm__(".section .rodata\\n    .align 3\\n    .word 0, 0\\n.section .text");\n'
           'extern int h(int) asm("func_00100000");\n'
           'int c(int a) { __asm__ volatile("nop"); return a; }\n'
           'namespace n {\n__asm__(\n  ".text\\n"\n  "target:\\n"\n  "  jr $31\\n");\n}\n')
    tops = ia.top_level_asm(pre)
    assert len(tops) == 5, tops
    assert [ia.asm_contents(t)[1] for t in tops[:3]] == [["f"], ["g"], []]
    assert [ia.asm_contents(t)[0] for t in tops[:4]] == [[], [], [], []]
    assert ia.asm_contents(tops[4])[0] == ["target:", "jr $31"]
    code, funcs = ia.hidden_asm("a/x", pre, 'INCLUDE_ASM("asm/nonmatchings/a/x", f);\nMY_ASM(g);\n')
    assert code == ["target:", "jr $31"] and funcs == ["g"], (code, funcs)


# --- tools/shapes.py (docs/shapes-catalog.md) -------------------------------
# Listings written by hand for each shape (no game code); the instructions
# are what ee-gcc 2.96 -Os gives for tests/shapes_probes.cpp.

def _shapes(game, ours):
    import shapes
    res, _ = shapes.analyse(shapes.parse_listing(game), shapes.parse_listing(ours))
    return [f.sid for f in res]


@case
def shapes_ids_match_catalog_headings():
    # every id has a "### <id>" entry in the catalog and the reverse
    import re
    import shapes
    text = shapes.CATALOG.read_text(encoding="utf-8")
    heads = set(re.findall(r"^### ([SW]-[\w-]+)\s*$", text, re.M))
    assert heads == set(shapes.SHAPES), (sorted(heads ^ set(shapes.SHAPES)))


@case
def shapes_store_order_not_constants():
    # 1/2 stored to +0/+4 against 2/1 to +4/+0: every constant is still
    # there, so it is statements in another order, not a wrong value
    g = ("addiu $v0, $zero, 0x1\naddiu $v1, $zero, 0x2\nsw $v0, 0x0($a0)\n"
         "jr $ra\nsw $v1, 0x4($a0)")
    o = ("addiu $v0, $zero, 0x2\naddiu $v1, $zero, 0x1\nsw $v0, 0x4($a0)\n"
         "jr $ra\nsw $v1, 0x0($a0)")
    ids = _shapes(g, o)
    assert ids[0] == "S-store-order" and "S-imm" not in ids, ids


@case
def shapes_wrong_offset_is_imm():
    g = "lw $v0, 0x24($a0)\njr $ra\nnop"
    o = "lw $v0, 0x28($a0)\njr $ra\nnop"
    assert _shapes(g, o)[:1] == ["S-imm"], _shapes(g, o)


@case
def shapes_likely_branch():
    body = ("jal func_000000  # R_MIPS_26 f\nnop\n{b} $v0, $v1, . + 4 + (0x3 << 2)\n"
            "daddu $v0, $s2, $zero\nsw $s3, 0x10($s1)\njr $ra\nnop")
    ids = _shapes(body.format(b="bne"), body.format(b="bnel"))
    assert ids[0] == "S-likely", ids


@case
def shapes_movn_against_branch():
    g = ("daddu $v0, $a0, $zero\nslt $a0, $zero, $v0\nsw $zero, 0x0($a2)\n"
         "jr $ra\nmovz $v0, $a1, $a0")
    o = ("blez $a0, . + 4 + (0x4 << 2)\nnop\ndaddu $a1, $a0, $zero\nsw $zero, 0x0($a2)\n"
         "jr $ra\ndaddu $v0, $a1, $zero")
    assert _shapes(g, o)[0] == "S-movn", _shapes(g, o)


@case
def shapes_tail_call():
    g = ("addiu $sp, $sp, -0x10\naddiu $a0, $a0, 0x1\nsd $ra, 0x0($sp)\nld $ra, 0x0($sp)\n"
         "j func_000000  # R_MIPS_26 ext_int\naddiu $sp, $sp, 0x10")
    o = ("addiu $sp, $sp, -0x10\nsd $ra, 0x0($sp)\njal func_000000  # R_MIPS_26 ext_int\n"
         "addiu $a0, $a0, 0x1\nld $ra, 0x0($sp)\njr $ra\naddiu $sp, $sp, 0x10")
    assert _shapes(g, o)[0] == "S-tailcall", _shapes(g, o)


@case
def shapes_jump_table():
    g = ("sltiu $v0, $a0, 0x6\nbeqz $v0, . + 4 + (0x8 << 2)\nsll $v0, $a0, 2\n"
         "lui $at, %hi(jtbl)\naddu $at, $at, $v0\nlw $v0, %lo(jtbl)($at)\njr $v0\nnop")
    o = ("beqz $a0, . + 4 + (0x6 << 2)\naddiu $v0, $zero, 0x1\nbeq $a0, $v0, . + 4 + (0x5 << 2)\n"
         "addiu $v0, $zero, 0x2\nbeq $a0, $v0, . + 4 + (0x4 << 2)\nnop\njr $ra\nnop")
    assert _shapes(g, o)[0] == "S-switch", _shapes(g, o)


@case
def shapes_reads_match_py_diff():
    # the format of tools/match.py --diff: a function row, then
    # "    <mark> <game> | <ours>  # label"; a MATCH row is skipped
    import shapes
    text = ("unk/x: 2 of 3 functions match\n"
            "  0x00100000 func_00100000                               0x10  MATCH\n"
            "  0x00100010 func_00100010                               0x10  2/4 differ, 2 edits\n"
            "      blocks: none\n"
            "    * slt         $v0, $a0, $a1              | sltu        $v0, $a0, $a1\n"
            "      jr          $ra                        | jr          $ra\n"
            "    * nop                                    | nop\n")
    fns = shapes.parse_matchpy(text)
    assert set(fns) == {"func_00100000", "func_00100010"}, fns
    g, o, status, notes = fns["func_00100010"]
    assert [x.mn for x in g] == ["slt", "jr", "nop"] and [x.mn for x in o] == ["sltu", "jr", "nop"]
    assert status.startswith("2/4") and notes == ["blocks: none"], (status, notes)
    res, _ = shapes.analyse(g, o)
    assert res[0].sid == "S-signed", [f.sid for f in res]


@case
def shapes_raw_address_is_not_a_call_mismatch():
    # 2026-12-14 measurement: the game's call shows `0x00237F90`, ours the
    # symbol at that address (rxSndSetOutputMode): the same function, not W-call
    import shapes
    shapes._load_names()
    shapes._NAMES["rxSndSetOutputMode"] = "0x00237F90"
    shapes._NAMES["rxSndSetInputMode"] = "0x00237FE0"
    body = ("addiu $sp, $sp, -0x10\nsd $ra, 0x0($sp)\n{c}\nnop\nld $ra, 0x0($sp)\n"
            "jr $ra\naddiu $sp, $sp, 0x10")
    raw = body.format(c="jal 0x00237F90")
    named = body.format(c="jal func_000000  # R_MIPS_26 rxSndSetOutputMode")
    other = body.format(c="jal func_000000  # R_MIPS_26 rxSndSetInputMode")
    for g, o in ((raw, named), (named, raw)):
        assert "W-call" not in _shapes(g, o), _shapes(g, o)
    assert "W-call" in _shapes(raw, other), _shapes(raw, other)


@case
def shapes_unlinked_section_offset_is_not_imm():
    # ours is an unlinked object: `addiu ... # .rodata+0x4D8` holds an offset in
    # our own section, the game's the linked address; not a wrong constant
    g = "lui $a2, 0x30\naddiu $a2, $a2, -0x4C18\njr $ra\nnop"
    o = "lui $a2, 0x30  # .rodata+0x4D8\naddiu $a2, $a2, -0x4768  # .rodata+0x4D8\njr $ra\nnop"
    assert "S-imm" not in _shapes(g, o), _shapes(g, o)


@case
def shapes_likely_count_with_shifted_slot():
    # `bnez` + `addiu` in the game, `bnel` with a hoisted `lui` in its slot in
    # ours: the later instructions shift by one and the two branches are not
    # paired by position, but the count of branch-likely differs
    g = ("lw $v0, 0x0($a0)\nbnez $v0, . + 4 + (0x4 << 2)\naddiu $v1, $zero, 0x1\n"
         "lw $v0, 0x4($a0)\nsw $v1, 0x8($a0)\naddu $v0, $v0, $v1\nsw $v0, 0xC($a0)\njr $ra\nnop")
    o = ("lw $v0, 0x0($a0)\nbnel $v0, $zero, . + 4 + (0x5 << 2)\nlui $a1, 0x6F\n"
         "lw $v1, 0x4($a0)\naddiu $v0, $zero, 0x1\nsw $v0, 0x8($a0)\naddu $v0, $v1, $v0\nsw $v0, 0xC($a0)\njr $ra\nnop")
    assert "S-likely" in _shapes(g, o)[:3], _shapes(g, o)


def _fn(body):
    return ("addiu $sp, $sp, -0x20\nsd $ra, 0x0($sp)\n" + body +
            "\nnop\nld $ra, 0x0($sp)\njr $ra\naddiu $sp, $sp, 0x20")


@case
def shapes_ctor_and_library_calls():
    # 2026-12-14 catalog harvest: a constructor call only on one side is
    # S-ctor, a libc call only on one side is S-lib (not S-inline / W-call)
    ctor = _shapes(_fn("lw $v0, 0x0($a0)"), _fn("jal func_000000  # R_MIPS_26 __8DogModel"))
    assert ctor[0] == "S-ctor", ctor
    lib = _shapes(_fn("jal func_000000  # R_MIPS_26 strlen"), _fn("lbu $v0, 0x0($a0)"))
    assert lib[0] == "S-lib", lib
    # a plain callee swap is still W-call
    assert "W-call" in _shapes(_fn("jal func_000000  # R_MIPS_26 foo"), _fn("jal func_000000  # R_MIPS_26 bar"))


@case
def shapes_assert_line_differs():
    import shapes
    shapes._load_names()
    shapes._NAMES["ror_assert"] = "0x00215A30"
    shapes._ADDR_NAME.clear()
    a = "lui $a0, 0x2F\nlui $a2, 0x2F\njal func_000000  # R_MIPS_26 ror_assert\naddiu $a1, $zero, {n}\njr $ra\nnop"
    ids = _shapes(a.format(n="0x13F"), a.format(n="0x140"))
    assert ids[0] == "S-assert", ids
    assert "S-assert" not in _shapes(a.format(n="0x13F"), a.format(n="0x13F"))


@case
def shapes_dead_branch_over_its_slot():
    g = "beqz $a0, . + 4 + (0x1 << 2)\nnop\nsw $a0, 0x0($a1)\njr $ra\nnop"
    o = "sw $a0, 0x0($a1)\njr $ra\nnop"
    ids = _shapes(g, o)
    assert ids[0] == "S-dead", ids


@case
def shapes_likely_over_one_instruction_is_not_dead_code():
    # a branch-likely that skips one instruction is a conditional instruction
    # (the slot runs only when taken), not a branch over its own slot
    g = "beql $a0, $zero, . + 4 + (0x1 << 2)\nsw $a0, 0x0($a1)\njr $ra\nnop"
    o = "sw $a0, 0x0($a1)\njr $ra\nnop"
    assert "S-dead" not in _shapes(g, o), _shapes(g, o)


@case
def shapes_block_repeated_in_each_arm():
    g = ("beqz $a0, . + 4 + (0x5 << 2)\nnop\nsw $v0, 0x10($a1)\nsw $v1, 0x14($a1)\njr $ra\nsw $a2, 0x18($a1)\n"
         "sw $v0, 0x10($a1)\nsw $v1, 0x14($a1)\njr $ra\nsw $a2, 0x18($a1)")
    o = "sw $v0, 0x10($a1)\nsw $v1, 0x14($a1)\njr $ra\nsw $a2, 0x18($a1)"
    assert "S-dup-arm" in _shapes(g, o)[:3], _shapes(g, o)
# --- tools/heap_canary.py (task 24; docs/EE_GCC_TECHNIQUES.md, "Host heap addresses") ---

@case
def heap_canary_pads_are_fixed_and_functions_split():
    # task 24: the canary's pads must be the same text on every host (a pad
    # that changes is a different canary), and a function is .ent to .end
    import hashlib
    import heap_canary as hc
    assert hashlib.sha256(hc.pad(12).encode()).hexdigest()[:16] == "a2eecb9e5bb69aa8"
    assert hc.pad(12).splitlines()[0] == "extern int z6wjyax3r2o;"
    s = "\t.file 1 \"a.cpp\"\n\t.ent f\nf:\n\tjr $31\n\t.end f\n\t.ent g\ng:\n\tnop\n\t.end g\n"
    fns = hc.functions(s)
    assert list(fns) == ["f", "g"] and fns["f"] == ["f:", "\tjr $31", "\t.end f"], fns


@case
def heap_canary_failed_compiles_are_not_ok_and_files_stay_off_the_mount():
    # 2026-12-15: on a Windows bind mount every padded compile failed
    # (EOVERFLOW on /work/build/...), so the check never ran; that must exit
    # 2 and say so, and the pads must live outside the repo (the mount)
    import heap_canary as hc
    text, code = hc.summary(10, 3, 0, 60, 80)
    assert code == 2 and "NOT RUN" in text and "(OK)" not in text, text
    assert hc.summary(10, 3, 4, 0, 80)[1] == 1
    assert hc.summary(10, 3, 0, 0, 80) == ("10 files x 2 modes x 3 pads: 0 functions changed (OK)", 0)
    assert str(hc.OUT) == "/tmp/heap_canary" and hc.ROOT not in hc.OUT.parents
# ---- task 23: tools/tu_nothrow.py and tools/tu_bounds.py ----

@case
def tu_nothrow_finds_bodies_and_moves_one_late():
    # task 23: the scanner behind the nothrow test (definition order)
    import tu_nothrow as tn
    src = ('extern "C" {\nint a(int x) { return x; }\n}\n'
           'struct S { int m; int get() const { return m; } };\n'
           'S::S() : m(0) { }\n'
           'int S::f() const { /* } */ return "}"[0]; }\n'
           'static inline int g() { return 1; }\n'
           'int h() { return a(1); }\n')
    heads = [b[3].strip() for b in tn.bodies(src)]
    assert heads == ['int a(int x)', 'S::S() : m(0)', 'int S::f() const', 'static inline int g()',
                     'int h()'], heads
    cand = [b[3].strip() for b in tn.probe_candidates(src)]
    assert 'static inline int g()' not in cand and 'int a(int x)' in cand, cand
    a = tn.bodies(src)[0]
    moved = tn.moved_late(src, a)
    head, tail = moved.split('#line 1 "tu_nothrow_moved"')
    assert head.count("\n") == src.count("\n") + 1 and "int a(int x);" in head, head
    assert tail.strip() == "int a(int x) { return x; }", tail


@case
def tu_bounds_pad16_needs_a_string_after_padding():
    # task 23: >= 8 zero bytes past the 8-aligned end of a string, then a
    # 16-aligned string, is a unit start; a 16-aligned vector is not
    import tu_bounds as tb
    base = 0x2E5300
    blob = bytearray(0x60)
    blob[0:5] = b"abcd\0"               # string at +0, ends +5 -> 8-aligned end +8
    blob[0x10:0x1C] = b"xyzabcdefgh\0"  # +0x10: 16-aligned string after 8 zero bytes
    blob[0x20:0x24] = b"pq\0\0"         # +0x20 string, right after +0x10's 8-aligned end
    blob[0x30:0x40] = bytes(range(1, 17))  # +0x30: 16-aligned vector, loaded with lq
    read = lambda a, n: bytes(blob[a - base:a - base + n]) if 0 <= a - base and a - base + n <= len(blob) else None
    f = tb.Func(0x100000, "f")
    f.refs = {base, base + 0x10, base + 0x20, base + 0x30}
    f.lq = {base + 0x30}
    assert tb.pad16([f], read) == [(base, base + 0x10, "str")], tb.pad16([f], read)
    assert tb.vt_class("_vt$14MagLifeBwnCtrl") == "MagLifeBwnCtrl"
    assert [tb.bucket(d) for d in (1, 7, 8, 15, 16, 40, 99)] == [1, 7, 8, 8, 16, 32, 64]
# ---- end task 23 ----
# ---- tools/shape_perm.py (2026-12-15)

class _FakeTree:
    def __init__(self, files):
        self.files = files

    def read(self, rel):
        return self.files[rel]

    def exists(self, rel):
        return rel in self.files


_SP_FILE = """#include "h.h"
extern "C" int callee(int a) asm("func_00100000");
#ifdef NON_MATCHING
extern "C" int func_00100010(int x)
{
    int a = callee(x);
    int b = x + 1;
    ASSERT(a);
    return a + b;
}
#else
INCLUDE_ASM("asm/nonmatchings/unk/t", func_00100010);
#endif
int after;
"""


def _sp_state():
    import shape_perm as sp
    tree = _FakeTree({"src/unk/t.cpp": _SP_FILE, "src/h.h": "extern int g;\n"})
    text = sp.splice_attempt(_SP_FILE, "unk/t", "func_00100010")
    st = sp.State({"src/unk/t.cpp": text}, "src/unk/t.cpp")
    return sp, tree, st, sp.Ctx(tree, "unk/t", "func_00100010", st)


@case
def shape_perm_splices_attempt_and_finds_headers():
    sp, tree, st, ctx = _sp_state()
    lines = st.fn_lines()
    assert lines[0] == 'extern "C" int func_00100010(int x)' and lines[-1] == "}", lines
    assert ctx.headers == ["src/h.h"], ctx.headers
    assert ctx.asserts == [("ASSERT(a);", 7)], ctx.asserts       # line 7 once the #ifdef is gone


@case
def shape_perm_render_keeps_assert_lines():
    # a move that adds a line above an ASSERT must not change its __LINE__
    sp, tree, st, ctx = _sp_state()
    lines = st.fn_lines()
    new = lines[:2] + ["    int perm_c = 0;"] + lines[2:]
    child = sp.apply(st, sp.Move("temp", "t", frozenset(), lines=new))
    text = sp.render(ctx, child)["src/unk/t.cpp"]
    out = text.split("\n")
    i = next(k for k, ln in enumerate(out) if "ASSERT(a)" in ln)
    assert out[i - 1] == "#line 7", out[i - 2:i + 1]
    assert sp.effective_lines(text)[i] == 7
    assert sp.BEGIN not in text and sp.END not in text
    j = next(k for k, ln in enumerate(out) if ln == "int after;")
    assert sp.effective_lines(text)[j] == 10, sp.effective_lines(text)[j]


@case
def shape_perm_declaration_moves():
    sp, tree, st, ctx = _sp_state()
    moves = sp.decl_moves(ctx, st, sp.Decls(ctx, st))
    descs = {m[1]: m[2] for m in moves}
    f = descs["add throw() on callee"]["src/unk/t.cpp"]
    assert 'extern "C" int callee(int a) throw() asm("func_00100000");' in f, f
    assert any(d.startswith("callee returns void") for d in descs), list(descs)
    assert any(d.startswith("callee parameter 1 as unsigned short") for d in descs), list(descs)
    # and back: the throw() comes off again
    edit = sp.flip_nothrow("callee")
    assert edit('extern "C" int callee(int a) throw() asm("x");') == 'extern "C" int callee(int a) asm("x");'
    assert sp.flip_nothrow("m")("    virtual void m(int) ASM_NOTHROW;") == "    virtual void m(int);"


@case
def shape_perm_voids_unused_results_together():
    import shape_perm as sp
    src = ('extern "C" int f1(int a) asm("func_00100000");\n'
           'extern "C" int f2(int a) asm("func_00100008");\n'
           'extern "C" int f3(int a) asm("func_00100020");\n'
           '#ifdef NON_MATCHING\n'
           'extern "C" int func_00100010(int x)\n{\n    f1(x);\n    f2(x);\n    return f3(x);\n}\n'
           '#else\nINCLUDE_ASM("asm/nonmatchings/unk/u", func_00100010);\n#endif\n')
    tree = _FakeTree({"src/unk/u.cpp": src})
    text = sp.splice_attempt(src, "unk/u", "func_00100010")
    st = sp.State({"src/unk/u.cpp": text}, "src/unk/u.cpp")
    ctx = sp.Ctx(tree, "unk/u", "func_00100010", st)
    moves = sp.unused_results(ctx, st, sp.Decls(ctx, st))
    assert len(moves) == 1 and moves[0][1].startswith("void on f1, f2 "), moves
    f = moves[0][2]["src/unk/u.cpp"]
    assert 'extern "C" void f1(int a) asm' in f and 'extern "C" void f2(int a) asm' in f, f
    assert 'extern "C" int f3(int a) asm' in f, f


@case
def shape_perm_bench_names_the_function_for_smoke():
    import shape_perm_bench as spb
    assert spb.fn_name('extern "C" int func_00100010(int x) throw() asm("y")') == "func_00100010"
    assert spb.fn_name("void EffX::update(int a)") == "EffX::update"
    assert spb.fn_name("perm_M_f::perm_M_f(int a)") == "perm_M_f::perm_M_f"


@case
def shape_perm_body_moves():
    import shape_perm as sp
    loop = ["void f(int n)", "{", "    int i;", "    for (i = 0; i < n; i++) {", "        g(i);", "    }", "}"]
    got = sp.goto_loops(loop)
    assert got and "goto perm_t;" in "\n".join(got[0]) and "} while (i < n);" in "\n".join(got[0]), got
    tern = ["int f(int a)", "{", "    int x;", "    x = a ? 1 : 2;", "    return x;", "}"]
    assert ["    if (a) x = 1;", "    else x = 2;"] == sp.ternaries(tern)[0][3:5], sp.ternaries(tern)
    ctor = ['extern "C" void func_1(EffX *self)', "{", "    base(self);", "    self->m_vtbl = vt;", "}"]
    out = sp.member_fns(ctor)
    assert out and 'perm_M_func_1() asm("func_1");' in "\n".join(out[0]), out
    assert "    base(this);" in out[0] and "    m_vtbl = vt;" in out[0], out[0]


@case
def shape_perm_addr_forms_and_widen_temp():
    # addr_forms: the four rewrites of X->m[i] / &X->m[i] and the two of
    # D[i].f (review task 32, "address forms"); widen_temp: a copied local
    # widened to a 64-bit type (the daddu x,y,zero copy of func_0017FA90).
    import shape_perm as sp
    src = ["void f(S *p, D *g, int i)", "{",
           "    p->pts[i] = 1;", "    q = &p->pts[i];", "    g[i].x = 2;", "}"]
    texts = ["\n".join(c) for c in sp.addr_forms(src)]
    for want in ("(&p->pts[0])[i]", "*(p->pts + (i))", "p->pts + (i)",
                 "(&p->pts[0]) + (i)", "(&g[0] + (i))->x", "(&g[i])->x"):
        assert any(want in t for t in texts), (want, texts)
    wid = ["void f(int a, int b)", "{", "    unsigned int m = 1 << a;", "    b |= m;", "}"]
    wtexts = ["\n".join(c) for c in sp.widen_temp(wid)]
    assert any("unsigned long m = 1 << a;" in t for t in wtexts), wtexts
    assert any("u_long m = 1 << a;" in t for t in wtexts), wtexts
    # only the local's type changes, not the function's signature or other lines
    assert all("void f(int a, int b)" in t and "b |= m;" in t for t in wtexts), wtexts


@case
def configure_refuses_duplicate_symbol_addresses_and_names():
    # a union merge of two appended series can leave one name with two
    # addresses or one address with two names; configure.py must refuse
    # before splat resolves the last one silently.
    import tempfile
    from pathlib import Path
    import configure
    with tempfile.TemporaryDirectory() as d:
        p = Path(d) / "symbols.txt"
        p.write_text("foo = 0x100;\nbar = 0x200;\nfoo = 0x300;\nbaz = 0x200;\n", encoding="utf8")
        got = configure.duplicate_symbols(p)
        assert "foo: addresses 0x100, 0x300" in got, got
        assert "0x200: names bar, baz" in got, got
        ok = Path(d) / "ok.txt"
        ok.write_text("foo = 0x100;\nbar = 0x200;\n", encoding="utf8")
        assert configure.duplicate_symbols(ok) == []


@case
def rename_check_core_maps_and_applies_renames():
    # a rename-only series changes symbol names, not code: rename_check's
    # pure core builds the address-keyed map and applies it to the base .s.
    import rename_check as rc
    base = rc.parse_symbols("func_00100000 = 0x00100000;\nfunc_00100040 = 0x00100040;\n")
    head = rc.parse_symbols("I3dAppend = 0x00100000;\nfunc_00100040 = 0x00100040;\n")
    renames, errors = rc.rename_map(base, head)
    assert renames == {"func_00100000": "I3dAppend"} and not errors, (renames, errors)
    s = ("glabel func_00100000\n"
         "    lui $t7, %hi(func_00100000)\n"
         "    addiu $t7, %lo(func_00100000)\n"
         "glabel func_00100040\n")
    got = rc.apply_renames(s, renames)
    assert "glabel I3dAppend" in got and "%hi(I3dAppend)" in got, got
    # the untouched neighbour keeps its name, and no partial match
    assert "func_00100040" in got, got
    ok, _ = rc.same_after_rename(s, got, renames)
    assert ok
    # an extra instruction in the head .s is a rename that changed code
    ok2, diff = rc.same_after_rename(s, got + "    nop\n", renames)
    assert not ok2 and diff
    # one address with two names on a side is a collision, not a rename
    renames2, errs = rc.rename_map(base, rc.parse_symbols("a = 0x00100000;\nb = 0x00100000;\n"))
    assert errs and not renames2, (renames2, errs)


@case
def shape_perm_move_stats_and_ranker_env():
    import shape_perm as sp
    import os
    from types import SimpleNamespace
    mv = SimpleNamespace(family="cf", desc="branch_likely_shapes")
    parent = {"found": [SimpleNamespace(sid="S-likely")]}
    row = sp.move_stat("game/gamman", "f", mv, 4, sp.Result((2, 1), "k"), parent, 2, 7)
    assert row["shape"] == "S-likely" and row["shapes"] == ["S-likely"], row
    assert row["improved"] and row["delta"] == -2 and not row["exact"], row
    row0 = sp.move_stat("game/gamman", "f", mv, 1, sp.Result((0, 0), "k"), parent, 1, 3)
    assert row0["exact"] and row0["improved"], row0
    old = {k: os.environ.get(k) for k in ("ROR_MOVE_STATS", "ROR_RANKER")}
    old_learned = dict(sp.LEARNED)
    old_family = dict(sp.FAMILY_P)
    try:
        os.environ["ROR_MOVE_STATS"] = "build/x.jsonl"
        os.environ["ROR_RANKER"] = "learned"
        sp.LEARNED.clear()
        sp.LEARNED["S-likely"] = {"cf": 0.2}
        sp.FAMILY_P.clear()
        sp.FAMILY_P.update({"cf": 0.1, "order": 0.05})
        s = sp.Search(None, None)
        assert s.stats_path == "build/x.jsonl" and s.ranker == "learned", (s.stats_path, s.ranker)

        class T:
            def analyse(self, res):
                return [SimpleNamespace(sid="S-likely", score=3)]
        s.target = T()
        # order is not in this shape's row: the family table is the fallback
        w, found = s.weights(sp.Result((2, 1), "k", game=[1], ours=[2]))
        assert found and w["cf"] == 1.0 and w["order"] == 0.25, w
    finally:
        sp.LEARNED.clear()
        sp.LEARNED.update(old_learned)
        sp.FAMILY_P.clear()
        sp.FAMILY_P.update(old_family)
        for k, v in old.items():
            if v is None:
                os.environ.pop(k, None)
            else:
                os.environ[k] = v


@case
def shape_perm_ranker_tables_refit():
    # live queue move-stats have no shape field; FAMILY_P is fitted to them
    # and the shape rows keep their shape/family ratio at the live rate
    import shape_perm as sp
    assert len(sp.FAMILY_P) == 16 and all(p > 0 for p in sp.FAMILY_P.values())
    assert sp.FAMILY_P["paramtype"] < sp.FAMILY_P["cf"]
    assert sp.LEARNED["S-args"]["pin"] > 3 * sp.FAMILY_P["pin"]
    assert all(p > 0 for row in sp.LEARNED.values() for p in row.values())


@case
def shape_perm_stats_row_has_parent_shapes():
    # the stats writer sits after parent = nodes[pid]; it once referenced
    # the previous loop's parent (or an unbound name caught by except)
    import json
    import tempfile
    from types import SimpleNamespace
    from unittest.mock import patch
    import shape_perm as sp
    moves = {"START": [sp.Move("order", "to_a", frozenset(), lines=["A"])]}
    scores = {"START": (2, 0), "A": (1, 0)}

    class Ctx:
        main, name, fn = "src/x.cpp", "x", "f"

        def clean(self, st):
            return st

    class Target:
        def evaluate(self, files):
            cur = files["src/x.cpp"].split(sp.BEGIN, 1)[1].split(sp.END, 1)[0].strip()
            return sp.Result(scores[cur], cur)

    class S(sp.Search):
        def ranked_moves(self, st, res, depth, hot):
            return ([(res.score[0], 0.0, mv) for mv in moves.get(st.fn_lines()[0], [])],
                    [SimpleNamespace(sid="S-x")])

    def state(cur):
        return sp.State({"src/x.cpp": "pre\n" + sp.BEGIN + cur + "\n" + sp.END + "\n"}, "src/x.cpp")

    with tempfile.TemporaryDirectory() as td, \
            patch.object(sp, "render", lambda ctx, st: {ctx.main: st.files[ctx.main]}):
        stats = f"{td}/rows.jsonl"
        S(Ctx(), Target(), budget=2, jobs=1, guide=False, locality=False, stats=stats).run(state("START"))
        rows = [json.loads(ln) for ln in open(stats, encoding="utf8")]
    assert len(rows) == 1 and rows[0]["shape"] == "S-x" and rows[0]["shapes"] == ["S-x"], rows


@case
def shape_perm_anneal_accepts_worse_only_with_temperature():
    # simulated annealing: from START (2 edits) the only move goes to A
    # (3 edits), and only from A is the exact GOAL reachable; with T=0 the
    # worse move is refused, with a high T it is accepted and GOAL is found
    import shape_perm as sp
    from unittest.mock import patch
    moves = {"START": sp.Move("order", "to_a", frozenset(), lines=["A"]),
             "A": sp.Move("order", "to_goal", frozenset(), lines=["GOAL"])}
    scores = {"START": (2, 0), "A": (3, 0), "GOAL": (0, 0)}

    class Ctx:
        main, name, fn = "src/x.cpp", "x", "f"

        def clean(self, st):
            return st

    class Target:
        def evaluate(self, files):
            cur = files["src/x.cpp"].split(sp.BEGIN, 1)[1].split(sp.END, 1)[0].strip()
            return sp.Result(scores[cur], cur)

    class S(sp.AnnealSearch):
        def ranked_moves(self, st, res, depth, hot):
            mv = moves.get(st.fn_lines()[0])
            return ([(res.score[0], 0.0, mv)] if mv else []), []

    def state(cur):
        return sp.State({"src/x.cpp": "pre\n" + sp.BEGIN + cur + "\n" + sp.END + "\n"}, "src/x.cpp")

    with patch.object(sp, "render", lambda ctx, st: {ctx.main: st.files[ctx.main]}):
        cold = S(Ctx(), Target(), budget=10, jobs=1, guide=False, locality=False,
                 temp=(0.0, 0.0))
        assert cold.run(state("START"))["score"] == 2, cold.trace
        hot = S(Ctx(), Target(), budget=10, jobs=1, guide=False, locality=False,
                temp=(1e6, 1e6))
        r = hot.run(state("START"))
        assert r["score"] == 0 and r["moves"] == ["to_a", "to_goal"], r


@case
def shape_perm_block_scope():
    import shape_perm as sp
    lines = ["int f(int a)", "{", "    int x = a + 1;", "    use(x);", "    return 0;", "}"]
    out = sp.block_scope(lines)
    assert len(out) == 1 and "\n".join(out[0]) == "\n".join(
        ["int f(int a)", "{", "    {", "    int x = a + 1;", "    use(x);", "    }", "    return 0;", "}"]), out


@case
def shape_perm_branch_likely_shapes():
    import shape_perm as sp
    lines = ["int f(int a, int b)", "{",
             "    if (a == 0) return 1;",
             "    if (b == 0) return 1;",
             "    if (a < 2 || b > 5) return 2;",
             "    if (a > 3 && b < 4) return 3;",
             "}"]
    out = sp.branch_likely_shapes(lines)
    assert any("    bool perm_b0 = (a == 0);" in "\n".join(o) and "    if (perm_b0) return 1;" in "\n".join(o)
               for o in out), out
    assert any("    if (a == 0 || b == 0) return 1;" in o for o in out), out
    assert any("    if (a < 2) return 2;" in o and "    if (b > 5) return 2;" in o for o in out), out
    assert any("    if (a > 3) {" in o and "        if (b < 4) return 3;" in o for o in out), out


@case
def shape_perm_normalizes_labels_and_tables():
    import shape_perm as sp
    s = ("\t.text\n\t.globl\tf\n\t.ent\tf\nf:\n\tbeq\t$4,$0,$L5\n\tlw\t$2,$L9($3)\n$L5:\n"
         "\tj\t$31\n\t.end\tf\n\t.rdata\n$L9:\n\t.word\t$L5\n")
    norm, raw = sp.normalize(s, "f")
    assert norm[0] == "beq $4,$0,@+2", norm
    assert norm[1].startswith("lw $2,{"), norm
    assert sp.score_of(norm, norm) == (0, 0)


@case
def shape_perm_game_target_puts_headers_back():
    # a variant that changes a header compiles alone, with the header written
    # in the tree, and the header comes back (with a newer time) afterwards
    import os
    import tempfile
    import threading
    import types
    import shape_perm as sp
    root = Path(tempfile.mkdtemp())
    (root / "src/unk").mkdir(parents=True)
    (root / "src/unk/t.cpp").write_text("int f();\n")
    (root / "src/h.h").write_text("int g;\n")
    os.utime(root / "src/h.h", (1000, 1000))
    seen, lock, running = [], threading.Lock(), [0]

    class CompileError(Exception):
        pass

    def compare(name, path, diff=False, sync=True):
        with lock:
            running[0] += 1
            seen.append(((root / "src/h.h").read_text(), sync, running[0]))
        import time
        time.sleep(0.01)
        with lock:
            running[0] -= 1
        if "bad" in Path(path).read_text():
            raise CompileError("x")
        return True, ["  0x00100000 f                                        0x8  1/2 differ, 1 edits"]

    fake = types.SimpleNamespace(ROOT=root, compare=compare, CompileError=CompileError)
    t = sp.GameTarget.__new__(sp.GameTarget)
    t.match, t.work = fake, types.SimpleNamespace(score=lambda s: 0 if s.endswith("MATCH") else 1)
    t.name, t.fn = "unk/t", "f"
    t.slots = __import__("collections").deque(range(3))
    t.cv, t.rw = threading.Condition(), threading.Condition()
    t.readers, t.writing, t.dirty, t.stamp, t.compiles = 0, False, True, 0.0, 0
    t.dir = root / "build"
    t.dir.mkdir()
    jobs = [{"src/unk/t.cpp": "int f();\n"}, {"src/unk/t.cpp": "int f();\n", "src/h.h": "int g2;\n"},
            {"src/unk/t.cpp": "bad\n"}, {"src/unk/t.cpp": "int f();\n"}] * 3
    ths = [threading.Thread(target=t._report, args=(j,)) for j in jobs]
    for th in ths:
        th.start()
    for th in ths:
        th.join()
    assert (root / "src/h.h").read_text() == "int g;\n"
    assert os.stat(root / "src/h.h").st_mtime > 1000
    for text, sync, n in seen:
        if text == "int g2;\n":
            assert sync and n == 1, seen               # alone, and synced
    assert seen[0][1] and seen[0][2] == 1, seen[0]      # the first compile syncs, alone
    assert t.compiles == len(jobs) and not list(t.dir.iterdir())
    assert t.status(["  0x00100000 f                                        0x8  MATCH"]) == "MATCH"


# match.py's own --diff report (match.compare, unchanged, with its ROM, link
# map and object swapped for two toy compiles: no game code) of a function
# whose callee and stores differ, of one 6 instructions longer than the
# game's, and of one that calls the wrong function. Triborg's game backend
# never saw this shape in the bench, and broke on the first real run.
TRIBORG_SOURCE = """\
extern "C" int callee_a(int);
extern int g_counter;
struct Pair { int a; short b; };
extern "C" int func_00200000(int *p, int n, Pair *q) {
    int s = 0;
    for (int i = 0; i < n; i++) {
        if (p[i] != 0)
            s += callee_a(p[i]);
    }
    g_counter += s;
    q->b = s;
    return s;
}
extern "C" int func_002000A0(int x) { return callee_a(x + 1) * 3; }
"""  # the "game"; ours: q->b stored first / an else s--; and q->a = n / callee_b
TRIBORG_REPORT_SAME = (
    "toy/file  (.text at 0x00200000)",
    "  0x00200000 func_00200000                              0x8c  9/35 differ, 1 reloc differs, 9 edits",
    "    blocks: game 0x00200054: 1 game block(s) 14 insns vs ours 1 block(s) 14 insns (+0; starts 'lui         $a0, 0x40')",
    "      reloc at +0x58: g_counter (0x00400010), game 0x102D0010",
    "      addiu       $sp, $sp, -0x30            | addiu       $sp, $sp, -0x30",
    "      sd          $s2, 0x10($sp)             | sd          $s2, 0x10($sp)",
    "      daddu       $s2, $zero, $zero          | daddu       $s2, $zero, $zero",
    "      sd          $s3, 0x18($sp)             | sd          $s3, 0x18($sp)",
    "      daddu       $s3, $a2, $zero            | daddu       $s3, $a2, $zero",
    "      sd          $s0, 0x0($sp)              | sd          $s0, 0x0($sp)",
    "      sd          $s1, 0x8($sp)              | sd          $s1, 0x8($sp)",
    "      blez        $a1, . + 4 + (0xD << 2)    | blez        $a1, . + 4 + (0xD << 2)",
    "      sd          $ra, 0x20($sp)             | sd          $ra, 0x20($sp)",
    "      daddu       $s1, $a0, $zero            | daddu       $s1, $a0, $zero",
    "      daddu       $s0, $a1, $zero            | daddu       $s0, $a1, $zero",
    "      lw          $v0, 0x0($s1)              | lw          $v0, 0x0($s1)",
    "      addiu       $s1, $s1, 0x4              | addiu       $s1, $s1, 0x4",
    "      beqz        $v0, . + 4 + (0x4 << 2)    | beqz        $v0, . + 4 + (0x4 << 2)",
    "      daddu       $a0, $v0, $zero            | daddu       $a0, $v0, $zero",
    "      jal         func_300000                | jal         func_300000  # callee_a",
    "      nop                                    | nop",
    "      addu        $s2, $s2, $v0              | addu        $s2, $s2, $v0",
    "      addiu       $s0, $s0, -0x1             | addiu       $s0, $s0, -0x1",
    "      bnel        $s0, $zero, . + 4 + (-0x8 << 2) | bnel        $s0, $zero, . + 4 + (-0x8 << 2)",
    "      lw          $v0, 0x0($s1)              | lw          $v0, 0x0($s1)",
    "    * lui         $a0, 0x40                  | sh          $s2, 0x4($s3)",
    "    * daddu       $v0, $s2, $zero            | lui         $a0, 0x40  # g_counter",
    "      addiu       $a0, $a0, 0x10             | addiu       $a0, $a0, 0x10  # g_counter",
    "    * ld          $s0, 0x0($sp)              | daddu       $v0, $s2, $zero",
    "      lw          $v1, 0x0($a0)              | lw          $v1, 0x0($a0)",
    "    * ld          $s1, 0x8($sp)              | ld          $s0, 0x0($sp)",
    "      addu        $v1, $v1, $s2              | addu        $v1, $v1, $s2",
    "    * ld          $ra, 0x20($sp)             | ld          $s2, 0x10($sp)",
    "    * sw          $v1, 0x0($a0)              | ld          $s1, 0x8($sp)",
    "    * sh          $s2, 0x4($s3)              | ld          $s3, 0x18($sp)",
    "    * ld          $s2, 0x10($sp)             | ld          $ra, 0x20($sp)",
    "    * ld          $s3, 0x18($sp)             | sw          $v1, 0x0($a0)",
    "      jr          $ra                        | jr          $ra",
    "      addiu       $sp, $sp, 0x30             | addiu       $sp, $sp, 0x30",
    "  0x0020008C func_002000A0                              0x24  MATCH",
    "NOT MATCHING",
)
TRIBORG_REPORT_LONGER = (
    "toy/file  (.text at 0x00200000)",
    "  0x00200000 func_00200000                              0xa4  39/41 differ, 2 relocs differ (size 0xA4, game 0x8C), 17 edits",
    "    blocks: game 0x00200000: 1 game block(s) 9 insns vs ours 1 block(s) 11 insns (+2; starts 'addiu       $sp, $sp, -0x30')",
    "    blocks: game 0x0020003C: 2 game block(s) 20 insns vs ours 3 block(s) 24 insns (+4; starts 'jal         func_300000')",
    "      reloc at +0x44: callee_a (0x00300000), game 0x090A4084",
    "      reloc at +0x64: g_counter (0x00400010), game 0x00001821",
    "      addiu       $sp, $sp, -0x30            | addiu       $sp, $sp, -0x30",
    "    * sd          $s2, 0x10($sp)             | sd          $s3, 0x18($sp)",
    "    * daddu       $s2, $zero, $zero          | daddu       $s3, $a1, $zero",
    "    * sd          $s3, 0x18($sp)             | sd          $s2, 0x10($sp)",
    "    * daddu       $s3, $a2, $zero            | daddu       $s2, $zero, $zero",
    "    * sd          $s0, 0x0($sp)              | sd          $s4, 0x20($sp)",
    "    * sd          $s1, 0x8($sp)              | daddu       $s4, $a2, $zero",
    "    * blez        $a1, . + 4 + (0xD << 2)    | sd          $s0, 0x0($sp)",
    "    * sd          $ra, 0x20($sp)             | sd          $s1, 0x8($sp)",
    "    * daddu       $s1, $a0, $zero            | blez        $s3, . + 4 + (0xF << 2)",
    "    * daddu       $s0, $a1, $zero            | sd          $ra, 0x28($sp)",
    "    * lw          $v0, 0x0($s1)              | daddu       $s1, $a0, $zero",
    "    * addiu       $s1, $s1, 0x4              | daddu       $s0, $s3, $zero",
    "    * beqz        $v0, . + 4 + (0x4 << 2)    | lw          $v0, 0x0($s1)",
    "    * daddu       $a0, $v0, $zero            | addiu       $s1, $s1, 0x4",
    "    * jal         func_300000                | beqz        $v0, . + 4 + (0x5 << 2)",
    "    * nop                                    | daddu       $a0, $v0, $zero",
    "    * addu        $s2, $s2, $v0              | jal         func_300000  # callee_a",
    "      addiu       $s0, $s0, -0x1             | addiu       $s0, $s0, -0x1",
    "    * bnel        $s0, $zero, . + 4 + (-0x8 << 2) | b           . + 4 + (0x3 << 2)",
    "    * lw          $v0, 0x0($s1)              | addu        $s2, $s2, $v0",
    "    * lui         $a0, 0x40                  | addiu       $s2, $s2, -0x1",
    "    * daddu       $v0, $s2, $zero            | addiu       $s0, $s0, -0x1",
    "    * addiu       $a0, $a0, 0x10             | bnel        $s0, $zero, . + 4 + (-0xA << 2)",
    "    * ld          $s0, 0x0($sp)              | lw          $v0, 0x0($s1)",
    "    * lw          $v1, 0x0($a0)              | lui         $a0, 0x40  # g_counter",
    "    * ld          $s1, 0x8($sp)              | daddu       $v0, $s2, $zero",
    "    * addu        $v1, $v1, $s2              | addiu       $a0, $a0, 0x10  # g_counter",
    "    * ld          $ra, 0x20($sp)             | ld          $s0, 0x0($sp)",
    "    * sw          $v1, 0x0($a0)              | lw          $v1, 0x0($a0)",
    "    * sh          $s2, 0x4($s3)              | ld          $s1, 0x8($sp)",
    "    * ld          $s2, 0x10($sp)             | addu        $v1, $v1, $s2",
    "    * ld          $s3, 0x18($sp)             | ld          $ra, 0x28($sp)",
    "    * jr          $ra                        | sw          $v1, 0x0($a0)",
    "    * addiu       $sp, $sp, 0x30             | sw          $s3, 0x0($s4)",
    "    * addiu       $sp, $sp, -0x10            | sh          $s2, 0x4($s4)",
    "    * sd          $ra, 0x0($sp)              | ld          $s3, 0x18($sp)",
    "    * jal         func_300000                | ld          $s2, 0x10($sp)",
    "    * addiu       $a0, $a0, 0x1              | ld          $s4, 0x20($sp)",
    "    * sll         $v1, $v0, 1                | jr          $ra",
    "    * ld          $ra, 0x0($sp)              | addiu       $sp, $sp, 0x30",
    "  0x0020008C func_002000A0                              0x24  MATCH",
    "  .text: functions not at the game's offsets (a function's size or padding differs)",
    "  .text size 0xC8, original file spans 0xB0",
    "NOT MATCHING",
)
TRIBORG_REPORT_WRONG_CALL = (
    "toy/file  (.text at 0x00200000)",
    "  0x00200000 func_00200000                              0x8c  1 reloc differs, 1 edits",
    "      reloc at +0x3C: callee_b (0x00300040), game 0x00300000 (callee_a)",
    "      addiu       $sp, $sp, -0x30            | addiu       $sp, $sp, -0x30",
    "      sd          $s2, 0x10($sp)             | sd          $s2, 0x10($sp)",
    "      daddu       $s2, $zero, $zero          | daddu       $s2, $zero, $zero",
    "      sd          $s3, 0x18($sp)             | sd          $s3, 0x18($sp)",
    "      daddu       $s3, $a2, $zero            | daddu       $s3, $a2, $zero",
    "      sd          $s0, 0x0($sp)              | sd          $s0, 0x0($sp)",
    "      sd          $s1, 0x8($sp)              | sd          $s1, 0x8($sp)",
    "      blez        $a1, . + 4 + (0xD << 2)    | blez        $a1, . + 4 + (0xD << 2)",
    "      sd          $ra, 0x20($sp)             | sd          $ra, 0x20($sp)",
    "      daddu       $s1, $a0, $zero            | daddu       $s1, $a0, $zero",
    "      daddu       $s0, $a1, $zero            | daddu       $s0, $a1, $zero",
    "      lw          $v0, 0x0($s1)              | lw          $v0, 0x0($s1)",
    "      addiu       $s1, $s1, 0x4              | addiu       $s1, $s1, 0x4",
    "      beqz        $v0, . + 4 + (0x4 << 2)    | beqz        $v0, . + 4 + (0x4 << 2)",
    "      daddu       $a0, $v0, $zero            | daddu       $a0, $v0, $zero",
    "    * jal         func_300000                | jal         func_300040  # callee_b",
    "      nop                                    | nop",
    "      addu        $s2, $s2, $v0              | addu        $s2, $s2, $v0",
    "      addiu       $s0, $s0, -0x1             | addiu       $s0, $s0, -0x1",
    "      bnel        $s0, $zero, . + 4 + (-0x8 << 2) | bnel        $s0, $zero, . + 4 + (-0x8 << 2)",
    "      lw          $v0, 0x0($s1)              | lw          $v0, 0x0($s1)",
    "      lui         $a0, 0x40                  | lui         $a0, 0x40  # g_counter",
    "      daddu       $v0, $s2, $zero            | daddu       $v0, $s2, $zero",
    "      addiu       $a0, $a0, 0x10             | addiu       $a0, $a0, 0x10  # g_counter",
    "      ld          $s0, 0x0($sp)              | ld          $s0, 0x0($sp)",
    "      lw          $v1, 0x0($a0)              | lw          $v1, 0x0($a0)",
    "      ld          $s1, 0x8($sp)              | ld          $s1, 0x8($sp)",
    "      addu        $v1, $v1, $s2              | addu        $v1, $v1, $s2",
    "      ld          $ra, 0x20($sp)             | ld          $ra, 0x20($sp)",
    "      sw          $v1, 0x0($a0)              | sw          $v1, 0x0($a0)",
    "      sh          $s2, 0x4($s3)              | sh          $s2, 0x4($s3)",
    "      ld          $s2, 0x10($sp)             | ld          $s2, 0x10($sp)",
    "      ld          $s3, 0x18($sp)             | ld          $s3, 0x18($sp)",
    "      jr          $ra                        | jr          $ra",
    "      addiu       $sp, $sp, 0x30             | addiu       $sp, $sp, 0x30",
    "  0x0020008C func_002000A0                              0x24  MATCH",
    "NOT MATCHING",
)
TRIBORG_SYMS = {"callee_a": 0x00300000, "callee_b": 0x00300040, "g_counter": 0x00400010}


def triborg_game_target(report, syms=TRIBORG_SYMS):
    import types
    import shape_perm as sp
    import work
    t = sp.GameTarget.__new__(sp.GameTarget)
    t.match = types.SimpleNamespace(link_symbols=lambda: (syms, None))
    t.work, t.name, t.fn = work, "toy/file", "func_00200000"
    t._report = lambda files: list(report)
    return t


@case
def shape_perm_game_evaluate_reads_matchpy_reports():
    # the first real run: "sequence item 0: expected str instance, tuple found"
    t = triborg_game_target(TRIBORG_REPORT_SAME)
    r = t.evaluate({})
    assert r.score[0] == 10, r.score                      # 9 edits + 1 reloc (work.score)
    assert isinstance(r.key, str) and len(r.key) == 40
    assert len(r.game) == len(r.ours) == 35
    assert r.key == t.evaluate({}).key                      # the same code, the same key
    call = next(i for i in r.ours if i.mn == "jal")
    assert call.sym == "0x00300000", call.sym               # the label became the link map's address
    assert 15 not in r.hot and r.hot, r.hot                 # so the call is no difference
    found = [f.sid for f in t.analyse(r)]
    assert "W-call" not in found and "S-store-order" in found, found


@case
def shape_perm_game_listing_stops_at_the_games_size():
    # past the game's size match.py's game column is the next function's code
    t = triborg_game_target(TRIBORG_REPORT_LONGER)
    r = t.evaluate({})
    assert r.score[0] == 19, r.score                      # 17 edits + 2 relocs
    assert len(r.game) == 0x8C // 4 and len(r.ours) == 0xA4 // 4, (len(r.game), len(r.ours))
    assert r.game[-1].raw.startswith("addiu $sp, $sp, 0x30"), r.game[-1].raw
    assert not any(i.raw.startswith("addiu $sp, $sp, -0x10") for i in r.game)
    assert all(0 <= i < len(r.ours) for i in r.hot) and r.hot
    assert r.key != triborg_game_target(TRIBORG_REPORT_SAME).evaluate({}).key
    assert "W-call" not in [f.sid for f in t.analyse(r)]


@case
def shape_perm_game_sees_a_wrong_callee():
    t = triborg_game_target(TRIBORG_REPORT_WRONG_CALL)
    r = t.evaluate({})
    assert r.score[0] == 2 and r.hot == [15], (r.score, r.hot)
    assert "W-call" in [f.sid for f in t.analyse(r)]
    # without a link map the names stay names: no crash, the call still differs
    t2 = triborg_game_target(TRIBORG_REPORT_WRONG_CALL, syms={})
    t2.match.link_symbols = lambda: (_ for _ in ()).throw(OSError("no map"))
    assert t2.evaluate({}).hot == [15]


@case
def shape_perm_game_status_lines():
    warn = "x.cpp:3: warning: unused variable `y'\nx.cpp:9: warning: no return statement"
    t = triborg_game_target((warn,) + TRIBORG_REPORT_SAME)
    assert t.evaluate({}).score[0] == 10
    t = triborg_game_target(tuple(ln.replace("9/35 differ, 1 reloc differs, 9 edits", "MATCH")
                                  if "func_00200000" in ln else ln for ln in TRIBORG_REPORT_SAME[:2]))
    assert t.evaluate({}).score[0] == 0
    t = triborg_game_target(TRIBORG_REPORT_SAME)
    t.fn = "func_00300000"                                  # not in the object: as if it did not compile
    assert t.evaluate({}) is None
    t = triborg_game_target(())
    t.match.link_symbols = lambda: ({}, None)
    assert t.evaluate({}) is None


@case
def shape_perm_game_starts_from_the_closest_version():
    # work.py's best file can be older than the attempt in src/, or no longer compile
    import shape_perm as sp
    text = "int f(int a)\n{\n    return a + 1; // KIND\n}\n"
    cands = [(sp.mark_defined(text.replace("KIND", k), "f"), k) for k in ("best", "scratch", "src")]

    class Stub:
        def read(self, rel):
            return ""

        def exists(self, rel):
            return False

        def evaluate(self, files):
            main = files["src/unk/t.cpp"]
            return None if "best" in main else sp.Result((5 if "scratch" in main else 2, 0), main)

    logs = []
    marked, origin = sp.pick_start(Stub(), cands, "unk/t", "f", [], logs.append)
    assert origin == "src" and "src" in marked, (origin, logs)
    assert len(logs) == 3 and "does not compile" in logs[0], logs
    assert sp.pick_start(Stub(), cands[:1], "unk/t", "f", [], logs.append) == cands[0]
    assert sp.pick_start(Stub(), [], "unk/t", "f", [], logs.append) == (None, None)


@case
def nm_recheck_resumes_and_verifies_promotions():
    import tempfile
    from unittest.mock import patch
    import nm_recheck as nr
    block = lambda fn: (f'// NON_MATCHING: 2 edits\n#ifdef NON_MATCHING\nint {fn}() {{ return 1; }}\n'
                        f'#else\nINCLUDE_ASM("asm/nonmatchings/t", {fn});\n#endif\n')
    text = block("f") + block("g")
    with tempfile.TemporaryDirectory() as tmp:
        root = Path(tmp)
        src = root / "t.cpp"
        src.write_text(text, encoding="utf8")
        with patch.object(nr, "ROOT", root), patch.object(nr.match, "compare") as mock:
            # Only f passes the individual verification.
            def check(name, source=None):
                data = (source or src).read_text(encoding="utf8")
                ok = 'INCLUDE_ASM("asm/nonmatchings/t", g)' in data
                return ok, ["  0x00100000 f 0x8  MATCH", "  0x00100008 g 0x8  MATCH"]
            mock.side_effect = check
            rows = nr.check_file("t", src, b"v1", [], False)
            assert [r["result"] for r in rows] == ["object matches", "object verification failed"]
            assert src.read_text(encoding="utf8") == text and mock.call_count == 3
            # --apply never writes src/ itself: permuter_merge does (lock,
            # checks, full build, commit), here faked.
            def fake_merge(root_, patch_, name, fn, moves, finder):
                assert "+++ b/src/t.cpp" in patch_.read_text(encoding="utf8")
                src.write_text(nr.promote(src.read_text(encoding="utf8"), {fn}), encoding="utf8")
                return "merged"
            with patch.object(nr.pm, "merge", side_effect=fake_merge) as merge:
                rows = nr.check_file("t", src, b"v1", rows, True)
            assert merge.call_count == 1 and src.read_text(encoding="utf8") == nr.promote(text, {"f"})
            assert [r["result"] for r in rows] == ["promoted", "object verification failed"]
            assert mock.call_count == 5


@case
def shape_perm_clean_winner_rechecks_every_change():
    import shape_perm as sp
    original = 'extern "C" int foo(int);\n'
    text = original + ('extern "C" int X_foo(...) asm("foo");\n#define M2C_FIELD(a,b,c) a\n'
                       '#line 54\nint f(int x) {\n    __typeof__(x) perm_t1 = X_foo(x);\n'
                       '    goto perm_ret;\nperm_ret:\n    return perm_t1;\n}\n')
    seen = []
    def verify(candidate):
        seen.append(candidate)
        return "#line 54" in candidate  # the line directive is necessary
    cleaned = sp.cleanup_winner(text, original, verify)
    assert cleaned.startswith(original) and "X_foo" not in cleaned and "M2C_FIELD" not in cleaned
    assert "int value1 = foo(x);" in cleaned and "goto done;" in cleaned and "#line 54" in cleaned, cleaned
    assert len(seen) >= 5


@case
def permuter_merge_checks_real_source_and_rolls_back():
    import tempfile
    from types import SimpleNamespace
    from unittest.mock import patch
    import permuter_merge as pm
    with tempfile.TemporaryDirectory() as tmp:
        root = Path(tmp)
        src = root / "src/t.cpp"
        src.parent.mkdir()
        src.write_text("old")
        p = root / "winner.patch"
        p.write_text("--- a/src/t.cpp\n+++ b/src/t.cpp\n")
        calls = []
        def run(cwd, *args):
            calls.append(args)
            if args[:2] == ("git", "apply") and "--check" not in args:
                src.write_text("new")
            if "tools/match.py" in args and "--all" in args:
                assert src.read_text() == "new" and "--src" not in args
                return SimpleNamespace(returncode=0, stdout="  0x00100000 f 0x4  MATCH\nOK: object matches\n")
            return SimpleNamespace(returncode=int("tools/host_check.py" in args), stdout="")
        with patch.object(pm, "run", side_effect=run):
            assert pm.merge(root, p, "t", "f", "swap stores") == "host_check.py failed"
        assert src.read_text() == "old" and not (root / "build/workers/merge.lock").exists()
        assert not any(a[:2] == ("git", "commit") for a in calls)


@case
def permuter_real_verification_requires_the_target_function():
    from types import SimpleNamespace
    from permuter_merge import object_ok
    result = SimpleNamespace(returncode=0, stdout="  0x00100000 f 0x4  asm\nOK: object matches\n")
    assert not object_ok(result, "f")
    result.stdout = result.stdout.replace("asm", "MATCH")
    assert object_ok(result, "f")
    result.returncode = 1
    assert not object_ok(result, "f")


@case
def orca_batch_moves_after_one_empty_merge_and_stops_after_two():
    import shutil
    import subprocess
    script = Path(__file__).resolve().parent.parent / "tools/orca/next_batch.sh"
    if not script.exists() or not shutil.which("sh"):
        return  # operations files are also distributed in the private repo
    text = script.read_text(encoding="utf8")
    busy = text[text.index("busy_default() {"):text.index("\nbusy_default\n")]
    start = text.index('  # Log skipped functions before dropping')
    policy = text[start:text.index('\nfi\n', start)]
    setup = "NAME=antigravity; AGENT=gemini; BUSY='esc to cancel'; busy_default; "
    r = subprocess.run(["sh", "-c", busy + "\n" + setup + "printf '%s\\n' '· 2 task(s)' | grep -E \"$BUSY\""],
                       capture_output=True, text=True)
    assert r.returncode == 0, r.stderr
    for zero in (0, 1):
        setup = f"save() {{ :; }}; ZERO={zero}; STATUS=idle; ncommit=0; ROUND=1; drop_file=1; FILE=unk/t; DROPPED=; FZERO=1; NAME=test;\n"
        r = subprocess.run(["sh", "-c", setup + policy + '\nprintf "%s %s %s\\n" "$ZERO" "$DROPPED" "$FILE"'],
                           capture_output=True, text=True)
        assert r.returncode == (0 if zero == 0 else 6), r.stderr
        if zero == 0:
            assert r.stdout.strip() == "1 unk/t"


@case
def rules_check_accepts_newly_visible_debt_but_refuses_added_sites():
    import rules_check as rc
    line = "    int a = M2C_FIELD(p, int *, 0x58);\n"
    draft = "int f(void *p) {\n" + line + "    return a;\n}\n"
    before = '#ifdef NON_MATCHING\n' + draft + '#else\nINCLUDE_ASM("asm/nonmatchings/t", f);\n#endif\n'
    counts = rc.scan_text(draft)
    assert len(counts[0]) == 1 and not rc.merge_violations(before, draft, counts)
    added = draft.replace("    return a;", line + "    return a;")
    assert len(rc.merge_violations(before, added, rc.scan_text(added))) == 1
    changed = draft.replace("0x58", "0x60")
    assert len(rc.merge_violations(before, changed, rc.scan_text(changed))) == 1
    # An unchanged first line cannot hide a newly added offset on the next.
    split = draft.replace("M2C_FIELD(p, int *, 0x58)", "M2C_FIELD(p,\n        int *, 0x58)")
    split_before = before.replace(draft, split)
    split_after = split.replace("0x58", "0x64")
    assert rc.merge_violations(split_before, split_after, rc.scan_text(split_after))


@case
def shape_perm_host_compiler_syncs_previous_slot_edits():
    import tempfile
    from unittest.mock import patch
    import shape_perm as sp
    comp = sp.LocalCompiler.__new__(sp.LocalCompiler)
    comp.container, comp.docker, comp.remote_changes = "test-container", "docker", {}
    with tempfile.TemporaryDirectory() as tmp:
        slot = Path(tmp) / "s0"
        (slot / "src").mkdir(parents=True)
        (slot / "src/h.h").write_text("old")
        with patch.object(sp.subprocess, "run") as run:
            comp.remote_compile(slot, ["ee-cc", "ee-gcc2.96", "-S", "t.cpp", "-o", "host.s"], {"src/h.h": "new"})
            assert "cp /bench/s0/src/h.h /tmp/bench/s0/src/h.h" in run.call_args.args[0][-1]
            comp.remote_compile(slot, ["ee-cc", "ee-gcc2.96", "-S", "t.cpp", "-o", "host.s"], {})
            script = run.call_args.args[0][-1]
            assert "cp /bench/s0/src/h.h /tmp/bench/s0/src/h.h" in script and "host.s" not in script
            comp.remote_compile(slot, ["ee-cc", "ee-gcc2.96", "-S", "t.cpp", "-o", "host.s"], {})
            assert "cp /bench/" not in run.call_args.args[0][-1]


@case
def cyrax_results_survive_scratch_cleanup():
    import json
    import tempfile
    import shutil
    import permute as cyrax
    with tempfile.TemporaryDirectory() as tmp:
        root = Path(tmp)
        scratch = root / "build/work"
        scratch.mkdir(parents=True)
        out = cyrax.save_result(root, "unk/t", "f", "source\n", 10, 2, 31, ("swaps",))
        shutil.rmtree(scratch)
        assert (out / "best.cpp").read_text() == "source\n"
        row = json.loads((out / "summary.json").read_text())
        assert row["score"] == 2 and row["start"] == 10 and row["moves"] == ["swaps"]


@case
def permuter_launcher_respects_idle_gate_and_pid_identity():
    import json
    import tempfile
    from unittest.mock import patch
    if not (Path(__file__).resolve().parent.parent / "tools/orca/permuters.py").exists():
        return
    from orca import permuters as p
    with tempfile.TemporaryDirectory() as tmp:
        state = Path(tmp)
        (state / "triborg-queue.pid").write_text(json.dumps({"pid": 123, "created": "before"}))
        snapshot = {123: ("python shape_perm_queue.py --merge", "before")}
        assert p.queue_pids(state, snapshot) == {"triborg-queue": 123}
        assert not p.queue_pids(state, {123: ("python shape_perm_queue.py", "later")})
        assert not p.queue_pids(state, {123: ("python unrelated.py", "before")})
        with patch.object(p, "any_running", return_value=False), patch.object(p, "cpu_percent", return_value=49) as cpu:
            assert p.idle(state)
            for marker in ("PERMUTERS_OFF", "BUILD_FAILED", "merge.lock"):
                (state / marker).touch()
                assert not p.idle(state)
                (state / marker).unlink()
            cpu.return_value = 50
            assert not p.idle(state)
            assert cpu.call_count == 2
        with patch.object(p, "any_running", return_value=True), patch.object(p, "cpu_percent") as cpu:
            assert not p.idle(state) and not cpu.called


@case
def permuter_launcher_starts_once_and_stops_managed_processes():
    import tempfile
    from unittest.mock import patch
    if not (Path(__file__).resolve().parent.parent / "tools/orca/permuters.py").exists():
        return
    from orca import permuters as p
    with tempfile.TemporaryDirectory() as tmp:
        main = Path(tmp) / "main"
        main.mkdir()
        triborg = main.parent / "ror-wt-triborg"
        triborg.mkdir()
        state = main / "build/workers"
        with patch.object(p, "processes", return_value={}), patch.object(p, "launch") as launch, patch.object(p, "refresh", return_value=True) as fresh:
            p.control(main, "start")
            fresh.assert_called_once_with(main, triborg)
            assert [c.args[2:] for c in launch.call_args_list] == [("triborg-queue", triborg, p.TRIBORG_ARGS), ("cpp-perm", main, [])]
        # A worktree that cannot be updated is not searched: it would repeat finished functions.
        with patch.object(p, "processes", return_value={}), patch.object(p, "launch") as launch, patch.object(p, "refresh", return_value=False):
            p.control(main, "start")
            assert [c.args[2] for c in launch.call_args_list] == ["cpp-perm"]
        with patch.object(p, "processes", return_value={1: ("python shape_perm_queue.py", "a"), 2: ("python cpp_perm_queue.py", "b")}), patch.object(p, "launch") as launch:
            p.control(main, "start")
            assert not launch.called
        with patch.object(p, "queue_pids", return_value={"triborg-queue": 1, "cpp-perm": 2}), patch.object(p, "stop_process") as stop, patch.object(p.subprocess, "run"):
            p.control(main, "stop")
            assert [c.args[0] for c in stop.call_args_list] == [1, 2]
            assert (state / "PERMUTERS_OFF").exists()
        assert not (state / "permuters.lock").exists()


@case
def shape_perm_cleanup_types_promoted_draft_and_leaves_other_drafts_alone():
    import shape_perm as sp
    function = ('int f(A *p) {\n    __typeof__(p->m_count) perm_t0 = p->m_count;\n'
                '    return perm_t0;\n}\n')
    other = ('#ifdef NON_MATCHING\nint g(int a) { return a; /* perm_t0 */ }\n'
             '#else\nINCLUDE_ASM("asm/nonmatchings/t", g);\n#endif\n')
    original = '#ifdef NON_MATCHING\n' + function + '#else\nINCLUDE_ASM("asm/nonmatchings/t", f);\n#endif\n' + other
    cleaned = sp.cleanup_winner(function + other, original, lambda _: True, ["class A { unsigned short m_count; };"])
    assert "unsigned short value0 = p->m_count;" in cleaned and cleaned.endswith(other), cleaned
    assert sp.expression_type("foo(a)", "extern int *foo(int);") == "int *"
    assert sp.expression_type("a + b", "int a; short b;") == "int"


@case
def permuter_merge_requires_fresh_build_and_commits_only_after_success():
    import tempfile
    import subprocess
    from types import SimpleNamespace
    from unittest.mock import patch
    import permuter_merge as pm
    with tempfile.TemporaryDirectory() as tmp:
        root = Path(tmp)
        src = root / "src/t.cpp"
        src.parent.mkdir()
        src.write_text("old\n")
        def git(*args):
            return subprocess.check_output(["git", *args], cwd=root, text=True, stderr=subprocess.STDOUT)
        git("init", "-q")
        git("config", "user.name", "Tool Test")
        git("config", "user.email", "test@example.invalid")
        git("add", "src/t.cpp")
        git("commit", "-qm", "before")
        before = git("rev-parse", "HEAD").strip()
        patch_path = root / "candidate.patch"
        patch_path.write_text("--- a/src/t.cpp\n+++ b/src/t.cpp\n@@ -1 +1 @@\n-old\n+new\n", encoding="utf8", newline="\n")
        build = root / "build/ok"
        build.parent.mkdir()
        build.touch()
        good_build = False
        def run(cwd, *args):
            if args[0] == "git":
                return subprocess.run(args, cwd=cwd, capture_output=True, text=True)
            if args[0] == "sh":
                assert not build.exists(), "stale build/ok was not removed"
                if good_build or src.read_text() == "old\n":
                    build.touch()
                    return SimpleNamespace(returncode=0, stdout="")
                return SimpleNamespace(returncode=1, stdout="")
            if "--all" in args:
                assert src.read_text() == "new\n"
                return SimpleNamespace(returncode=0, stdout="  0x00100000 f 0x4  MATCH\nOK: object matches\n")
            return SimpleNamespace(returncode=0, stdout="")
        with patch.object(pm, "run", side_effect=run):
            assert pm.merge(root, patch_path, "t", "f", "swap") == "full build failed"
            assert src.read_text() == "old\n" and build.exists() and git("rev-parse", "HEAD").strip() == before
            good_build = True
            assert pm.merge(root, patch_path, "t", "f", "swap") == "merged"
        assert src.read_text() == "new\n" and build.exists()
        message = git("log", "-1", "--format=%B")
        assert "t: f" in message and "Technique: swap" in message and "Found by Triborg" in message


@case
def smoke_summary_uses_only_copied_candidate_sources():
    import cpp_perm
    import cpp_perm_queue as queue
    import json
    import tempfile
    from unittest.mock import patch
    with tempfile.TemporaryDirectory() as tmp:
        out = Path(tmp) / "build/cpp_perm/f"
        for name in ("output-0-0", "output-3-1", "output-7-2"):
            (out / "permuter_out" / name).mkdir(parents=True)
        # An interrupted copy may leave a directory with no source.
        (out / "permuter_out/output-3-1/source.cpp").write_text("closer")
        cpp_perm.save_summary(out, "unk/t", "f", 124)
        row = json.loads((out / "summary.json").read_text())
        assert row["best"] == 3 and row["outputs"] == 1 and row["returncode"] == 124
        with patch.object(queue, "ROOT", Path(tmp)):
            assert [p.name for p in queue.outputs("f")] == ["output-3-1"]


@case
def merge_lock_is_taken_over_from_a_dead_holder_only():
    import tempfile
    from unittest.mock import patch
    import permuter_merge as pm
    with tempfile.TemporaryDirectory() as tmp:
        lock = Path(tmp) / "build/workers/merge.lock"
        lock.mkdir(parents=True)
        (lock / "owner").write_text("gemini pid 99999 since 2026-12-20 10:00:00\n")
        logs = []
        with patch.object(pm, "pid_alive", return_value=False):
            assert pm.acquire(lock, "test", log=logs.append)
        assert "test pid" in (lock / "owner").read_text() and logs and "taken over" in logs[0]
        pm.release(lock)
        assert not lock.exists()
        # A live holder is waited for; stopping() ends the wait.
        lock.mkdir()
        (lock / "owner").write_text("codex pid 1 since x\n")
        with patch.object(pm, "pid_alive", return_value=True), patch.object(pm.time, "sleep"):
            n = iter(range(3))
            assert not pm.acquire(lock, "test", stopping=lambda: next(n, 9) == 9)
        assert "codex" in (lock / "owner").read_text()
    assert pm.pid_alive("no pid here") is None
    assert pm.pid_alive(f"me process {__import__('os').getpid()}") is True


@case
def permuter_verification_holds_the_merge_lock():
    import tempfile
    from types import SimpleNamespace
    from unittest.mock import patch
    import permuter_merge as pm
    with tempfile.TemporaryDirectory() as tmp:
        root = Path(tmp)
        (root / "src").mkdir()
        (root / "src/t.cpp").write_text("old")
        def run(cwd, *args):
            assert (root / "build/workers/merge.lock").is_dir() and (root / "src/t.cpp").read_text() == "new"
            return SimpleNamespace(returncode=0, stdout="  0x00100000 f 0x4  MATCH\nOK: object matches\n")
        with patch.object(pm, "run", side_effect=run):
            assert pm.verify_sources(root, "t", "f", {"src/t.cpp": "new"})
        assert (root / "src/t.cpp").read_text() == "old" and not (root / "build/workers/merge.lock").exists()


@case
def permuter_merge_accepts_inherited_debt_like_merge_worker():
    import tempfile
    from types import SimpleNamespace
    from unittest.mock import patch
    import permuter_merge as pm
    with tempfile.TemporaryDirectory() as tmp:
        root = Path(tmp)
        (root / "src").mkdir()
        (root / "src/t.cpp").write_text("old")
        p = root / "winner.patch"
        p.write_text("--- a/src/t.cpp\n+++ b/src/t.cpp\n")
        seen = []
        def run(cwd, *args):
            seen.append(args)
            if "--all" in args:
                return SimpleNamespace(returncode=0, stdout="  0x00100000 f 0x4  MATCH\nOK: object matches\n")
            if args[:2] == ("git", "rev-parse"):
                return SimpleNamespace(returncode=0, stdout="abc123\n")
            return SimpleNamespace(returncode=int("tools/host_check.py" in args), stdout="")
        with patch.object(pm, "run", side_effect=run):
            pm.merge(root, p, "t", "f", "swap")
        rules = next(a for a in seen if "tools/rules_check.py" in a)
        assert "--merge-from" in rules and "abc123" in rules and "--update" in rules


@case
def permuter_runs_logs_publishes_and_counts_false_positives():
    import tempfile
    import permuter_runs as pr
    assert pr.verdict_flags("merged") == (1, 0)
    assert pr.verdict_flags("object verification failed") == (0, 1)
    assert pr.verdict_flags("full build failed") == (0, 0) and pr.verdict_flags("") == (0, 0)
    with tempfile.TemporaryDirectory() as tmp:
        root = Path(tmp)
        (root / "notes").mkdir()
        pr.log(root, "Smoke", "unk/EffMan", "f1", start=34, end=0, seconds=180, exact=1,
               verdict="object verification failed")
        pr.log(root, "Smoke", "unk/a", "f2", start=5, end=0, seconds=180, exact=1, verdict="merged")
        pr.log(root, "Triborg", "unk/b", "f3", start=9, end=4, compiles=70, seconds=150, exact=0)
        assert pr.publish(root) == 3 and pr.publish(root) == 0
        rows = pr.read(root / "notes/permuter_runs_summary.tsv")
        smoke = next(r for r in rows if r["tool"] == "Smoke")
        assert (smoke["functions"], smoke["exact"], smoke["landed"], smoke["false_positive"]) == ("2", "2", "1", "1")
        assert smoke["hours"] == "0.10"


@case
def sdk_usage_tracks_direct_sdk_only_and_nobody():
    import tempfile
    import sdk_usage as su
    with tempfile.TemporaryDirectory() as tmp:
        root = Path(tmp)
        (root / "config").mkdir()
        (root / "config/splits.tsv").write_text(
            "text\trodata\tdata\tbss\tfile\tconfidence\n"
            "00100000\t-\t-\t-\tgame/foo\tmanual\n"
            "00101000\t-\t-\t-\tmw/i3d\tmanual\n"
            "00102000\t-\t-\t-\trx/rxsys\tmanual\n"
            "00200000\t-\t-\t-\tsdk/liba/a0\tmanual\n"
            "00201000\t-\t-\t-\tsdk/libb/b0\tmanual\n",
            encoding="utf8",
        )
        for d in ("asm/game", "asm/mw", "asm/rx", "asm/sdk/liba", "asm/sdk/libb", "asm/data/vtbl"):
            (root / d).mkdir(parents=True)
        (root / "asm/game/foo.s").write_text(
            "nonmatching caller1, 0x20\n"
            "glabel caller1\n"
            "    /* 0 00100000 00000000 */  jal        sdk_a_direct\n"
            "  alabel caller1_loop\n"
            "    /* 4 00100004 00000000 */  j          caller1_loop\n"
            "    /* 8 00100008 00000000 */  j          .L00100008\n"
            "    /* C 0010000C 00000000 */  lui        $a0, %hi(sdk_a_addr)\n"
            "    /* 10 00100010 00000000 */  addiu      $a0, $a0, %lo(sdk_a_addr)\n"
            "    /* 14 00100014 00000000 */  j          sdk_a_tail\n"
            "endlabel caller1\n",
            encoding="utf8",
        )
        (root / "asm/mw/i3d.s").write_text(
            "glabel mw_fn\n"
            "    /* 0 00101000 00000000 */  jal        sdk_a_direct\n"
            "endlabel mw_fn\n",
            encoding="utf8",
        )
        (root / "asm/rx/rxsys.s").write_text(
            "glabel rx_fn\n"
            "    /* 0 00102000 00000000 */  jal        sdk_b_direct\n"
            "endlabel rx_fn\n",
            encoding="utf8",
        )
        (root / "asm/data/vtbl/_vt_Test.data.s").write_text(
            "dlabel _vt$Test\n"
            "    .word sdk_a_word\n"
            "enddlabel _vt$Test\n",
            encoding="utf8",
        )
        (root / "asm/sdk/liba/a0.s").write_text(
            "nonmatching sdk_a_direct, 0x10\n"
            "glabel sdk_a_direct\n"
            "    /* 0 00200000 00000000 */  jal        sdk_a_helper\n"
            "    /* 4 00200004 00000000 */  j          .L_inner\n"
            "endlabel sdk_a_direct\n"
            "nonmatching sdk_a_tail, 0x8\n"
            "glabel sdk_a_tail\n"
            "    /* 10 00200010 00000000 */  jr         $ra\n"
            "endlabel sdk_a_tail\n"
            "nonmatching sdk_a_addr, 0x8\n"
            "glabel sdk_a_addr\n"
            "    /* 18 00200018 00000000 */  jr         $ra\n"
            "endlabel sdk_a_addr\n"
            "nonmatching sdk_a_word, 0x8\n"
            "glabel sdk_a_word\n"
            "    /* 20 00200020 00000000 */  jr         $ra\n"
            "endlabel sdk_a_word\n"
            "nonmatching sdk_a_helper, 0x10\n"
            "glabel sdk_a_helper\n"
            "    /* 28 00200028 00000000 */  j          sdk_b_transitive\n"
            "endlabel sdk_a_helper\n"
            "nonmatching sdk_a_dead1, 0x10\n"
            "glabel sdk_a_dead1\n"
            "    /* 38 00200038 00000000 */  jal        sdk_a_dead2\n"
            "endlabel sdk_a_dead1\n"
            "nonmatching sdk_a_dead2, 0x8\n"
            "glabel sdk_a_dead2\n"
            "    /* 48 00200048 00000000 */  jr         $ra\n"
            "endlabel sdk_a_dead2\n",
            encoding="utf8",
        )
        (root / "asm/sdk/libb/b0.s").write_text(
            "nonmatching sdk_b_direct, 0x8\n"
            "glabel sdk_b_direct\n"
            "    /* 0 00201000 00000000 */  jr         $ra\n"
            "endlabel sdk_b_direct\n"
            "nonmatching sdk_b_transitive, 0x8\n"
            "glabel sdk_b_transitive\n"
            "    /* 8 00201008 00000000 */  jr         $ra\n"
            "endlabel sdk_b_transitive\n"
            "nonmatching sdk_b_unused, 0x10\n"
            "glabel sdk_b_unused\n"
            "    /* 10 00201010 00000000 */  jr         $ra\n"
            "endlabel sdk_b_unused\n",
            encoding="utf8",
        )
        direct, summary = su.analyze(root)
        by_fn = {fn: (lib, sites, files) for lib, fn, sites, files in direct}
        assert set(by_fn) == {"sdk_a_direct", "sdk_a_tail", "sdk_a_addr", "sdk_a_word", "sdk_b_direct"}, by_fn
        assert by_fn["sdk_a_direct"] == ("liba", 2, ["game/foo", "mw/i3d"]), by_fn["sdk_a_direct"]
        assert by_fn["sdk_a_addr"] == ("liba", 1, ["game/foo"]), by_fn["sdk_a_addr"]
        assert by_fn["sdk_a_word"] == ("liba", 1, ["data/vtbl/_vt_Test.data"]), by_fn["sdk_a_word"]

        by_lib = {r["library"]: r for r in summary}
        assert by_lib["liba"] == {
            "library": "liba", "functions": 7, "direct": 4, "sdk_only": 1, "nobody": 2,
            "bytes": 80, "direct_bytes": 40, "sdk_only_bytes": 16, "nobody_bytes": 24,
        }, by_lib["liba"]
        assert by_lib["libb"] == {
            "library": "libb", "functions": 3, "direct": 1, "sdk_only": 1, "nobody": 1,
            "bytes": 32, "direct_bytes": 8, "sdk_only_bytes": 8, "nobody_bytes": 16,
        }, by_lib["libb"]
        assert su.format_callers(["f1", "f2", "f3", "f4", "f5", "f6"]) == "f1, f2, f3, f4, f5, ... (6)"
        tsv = su.format_tsv(direct, summary)
        md = su.format_markdown(direct, summary)
        assert "liba\tsdk_a_direct\t2\tgame/foo, mw/i3d" in tsv and "total\t10\t5\t2\t3\t112\t48\t24\t40" in tsv
        assert "| liba | `sdk_a_direct` | 2 | game/foo, mw/i3d |" in md and "| **total** | **10** |" in md


@case
def configure_toolchain_picks_small_sdk_libs():
    import configure
    for name in ("sdk/libvib", "sdk/libscf/libscf", "sdk/libpad2", "sdk/libdma/libdma",
                 "sdk/libgraph/graph001", "sdk/libgraph/unk_00259DF8"):
        comp, flags = configure.toolchain(name)
        assert comp == "ee-gcc2.9-991111-01-dtls13010", (name, comp)
        assert "-O2" in flags and "-G0" in flags and "-x c" in flags and "-g" not in flags, (name, flags)
        cmd = configure.compile_cmd(name, f"{name}.cpp", f"../build/{name}.o")
        assert "-DINCLUDE_ASM_WORDS" in cmd, (name, cmd)
    assert configure.toolchain("sdk/libc/exit") == (configure.COMPILER, configure.NEWLIB_FLAGS)
    assert configure.toolchain("game/main")[0] == configure.COMPILER


def _gen_link():
    sys.path.insert(0, str(Path(__file__).resolve().parent.parent / "port" / "tools"))
    import gen_link
    return gen_link


@case
def gen_link_joins_named_cpp_functions():
    # i3d's functions are C++ and their callers in C: once named, 188 of them
    # became stubs because only func_XXXXXXXX was recognized (2026-12-28)
    g = _gen_link()
    table = {"i3dNegateVector": (0x236A68, "func"), "D_x": (0x300000, "data")}
    assert g.free_address("i3dNegateVector(float*, float const*)", table) == 0x236A68
    assert g.free_address("func_00236A68(float*, float const*)", {}) == 0x236A68
    assert g.free_address("Cls::func_00236A68()", {}) == 0x236A68
    assert g.free_address("Cls::i3dNegateVector()", table) is None
    assert g.free_address("D_x(int)", table) is None and g.free_address("other()", table) is None


@case
def gen_link_structor_wrappers():
    # GCC 2 has one destructor, with flags; Itanium's three pass them
    g = _gen_link()
    assert g.structor_kind("_ZN6EmyOutD1Ev") == "D1"
    assert g.structor_kind("_ZN6EmyOutC2Ev") == "C"
    assert g.structor_kind("_$_6EmyOut") == ""
    for kind, flags in (("D0", "3"), ("D1", "2"), ("D2", "0")):
        c = "\n".join(g.wrapper_c(0, f"_ZN6EmyOut{kind}Ev", "_$_6EmyOut", None))
        assert f"ror_target_0(self, {flags})" in c, c


@case
def gen_link_vtables():
    # a missing destructor logs; one from C code gets a complete and a deleting entry
    g = _gen_link()
    table = {"_$_1A": (0x200000, "func"), "_$_1B": (0x200010, "func")}
    c = "\n".join(g.vtables_c({0x2E0000: 0}, {}, {0x200000: "_$_1A"}, table, lambda s: f'"{s}"'))
    assert "{0x002E0000u, ror_ps2_vtable_0 + 2}" in c
    assert "ror_dtor_00200000_1(void *self) { ror_dtor_00200000(self, 2); }" in c
    assert "ror_dtor_00200000_0(void *self) { ror_dtor_00200000(self, 3); }" in c
    assert 'ror_missing_virtual("_$_1B", 0)' in c


@case
def gen_link_bridge():
    # i3d's assembly runs in the port's interpreter when its signature is known
    g = _gen_link()
    decl = dict(kind="func", ret=("float", 4, "float"), params=[4, 8, 4], kinds="ilf", member=False, varargs=False)
    stub = dict(file="mw/i3d", decl=decl, addr=0x218D40, raw="f")
    c = "\n".join(g.bridge_c(7, stub))
    assert 'ror_i3d_call(7, 0x00218D40u, "filf", w)' in c and "__builtin_memcpy(w + 3, &a2, 4);" in c, c
    assert g.bridge_c(7, dict(stub, file="game/main")) is None
    assert g.bridge_c(7, dict(stub, decl=dict(decl, varargs=True))) is None


@case
def vtable_check_names():
    _gen_link()
    import vtable_check
    assert vtable_check.gcc2_method("render__7MagLifeP3Foo") == ("MagLife", "render")
    assert vtable_check.gcc2_method("renderMain__Q24Eff06EffBg1v") == ("Eff0", "renderMain")
    assert vtable_check.gcc2_method("func_00123456") is None


@case
def match_accepts_the_linkers_fill():
    # 2026-12-29: an object before one aligned to 16 or 64 (libmpeg/error,
    # libdev) read NOT MATCHING while build/ok was green
    import match
    assert match.link_fill(0x210, 0x253F98, 0x2541B0, bytes(8))
    assert match.link_fill(0x718, 0x25CD90, 0x25D4C0, bytes(0x18))
    assert not match.link_fill(0x210, 0x253F98, 0x2541B0, b"\1" + bytes(7)), "code is left out"
    assert not match.link_fill(0x210, 0x253F98, 0x2541A8, b""), "no gap"
    assert not match.link_fill(0x208, 0x253F98, 0x2541B0, bytes(16)), "a gap as long as the alignment"
    assert not match.link_fill(0x220, 0x253F98, 0x2541B0, b""), "too long"


@case
def configure_aligns_asm_pieces():
    # 2026-12-29: _ri0_000 (libmpeg/mpc), a function with a size and a comment
    # of splat's before it, kept its .align 3 and the object landed 8 bytes early
    import configure
    root = configure.ROOT
    with tempfile.TemporaryDirectory() as d:
        configure.ROOT = Path(d)
        try:
            asm = configure.ROOT / "asm/nonmatchings/x"
            asm.mkdir(parents=True)
            (configure.ROOT / "config").mkdir()
            (configure.ROOT / "config/rodata_align_manual.tsv").write_text("# symbol\nD_1\t4\twhy\nfn\t4\twhy\n")
            (asm / "D_1.s").write_text("nonmatching D_1\n")
            (asm / "fn.s").write_text(".align 3\n/* Handwritten function */\nnonmatching fn, 0x94\n\nglabel fn\n")
            configure.align_manual()
            configure.align_manual()                # a second run changes nothing
            assert (asm / "D_1.s").read_text() == ".align 4\nnonmatching D_1\n"
            assert (asm / "fn.s").read_text() == \
                ".align 4\n/* Handwritten function */\nnonmatching fn, 0x94\n\nglabel fn\n"
        finally:
            configure.ROOT = root


@case
def virtual_check_views():
    # the views' slots and argument kinds come from the `virtual` lines of src/
    _gen_link()
    import virtual_check
    with tempfile.TemporaryDirectory() as d:
        with open(d + "/a.cpp", "w") as f:
            f.write("struct MnuBase {\n    virtual int load();\n    virtual void step(float theT, const float *theP, int);\n};\n"
                    "struct Other {\n    virtual void x();\n};\n")
        assert virtual_check.source_views(d) == {"MnuBase": {0: ("load", ""), 1: ("step", "fii")}}

if __name__ == "__main__":
    sys.exit(1 if FAILS else 0)
