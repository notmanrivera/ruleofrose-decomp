#!/usr/bin/env python3
"""Check every `// +0xNN` offset comment on a struct/class member against the
layout a compiler gives that member, so a layout that drifts (a wrong type,
a missing pad, a PC-only difference) fails the check instead of silently
moving every member after it.

    tools/.venv/bin/python tools/layout_check.py                 # every file
    tools/.venv/bin/python tools/layout_check.py mag/magscene    # the members these files see
    tools/.venv/bin/python tools/layout_check.py --list [<file>...]  # the members it checks
    tools/.venv/bin/python tools/layout_check.py --ps2 [<file>...]   # against ee-gcc 2.96 (ror-build)

CI runs it as a step of its own; tools/host_check.py runs it after its own
pass on the files it checks (so merge_worker.sh does). How it works:

1. clang++ dumps each source file's AST (TARGET_PC, as host_check) and the
   member whose line carries a `// +0xNN` (or `// +0xNN..+0xMM`) comment is
   found from the AST, never by parsing C++ here. The comment counts for the
   first member declared on its line, and is relative to the record whose
   body it is in (for `struct { ... } m_x[4];`, to an element of m_x).
   Members of a record defined inside a function or a template, and
   bitfields, are not checked (offsetof cannot name them); --list counts
   them.
2. For every such member it writes `typedef char x[(offsetof(T, m) == N) ? 1
   : -1];` after the source file and compiles it with g++ and clang++
   (-m32, TARGET_PC). A failing line is a layout drift; a second compile
   prints the offset the compiler gave it. In `// +0x2C..+0x3F` only the
   first offset is checked (ranges often describe a region, not a size).
3. The comments are PS2 offsets. On a PC they must be the same, with one
   exception that no header can change: g++ 2.96 puts the vtable pointer of
   the class that introduces it after that class's own data members, and
   the Itanium C++ ABI of every modern compiler puts it first. So a member
   declared in a class that has virtual functions and no polymorphic base
   is at the comment + 4 on a PC (the vptr is 4 bytes with -m32), unless it
   comes after a member whose line has ROR_VPTR_PAD (a pad the vptr takes on
   a PC: then the comment holds as it is). The offsets in derived classes
   stay the same (target.h: ROR_VPTR_PAD, ROR_PC_TAIL).

ASTs are compressed inside the compiler container and parsed in parallel.
The member list is cached under build/layout_check, keyed by source bytes,
compiler image, flags and current preprocessed input. Both compilers still
check the offsets on every run.

--ps2 compiles the same checks with ee-gcc 2.96 in the ror-build image
(TARGET_PS2, no +4: there the comments are exact). It needs no game data.
The members still come from the TARGET_PC AST, so a record declared only
under #ifdef TARGET_PS2 is not checked.
"""
import argparse
import gzip
import hashlib
import io
import json
import os
import re
import shlex
import subprocess
import sys
import tarfile
import tempfile
from concurrent.futures import ProcessPoolExecutor
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
OUT = ROOT / "build/layout_check"
sys.path.insert(0, str(Path(__file__).resolve().parent))

# The host_check flags (tools/host_check.py COMMON), plus -fno-access-control:
# offsetof checks access, and a private member is still laid out.
FLAGS = ("-m32 -std=gnu++98 -fsyntax-only -w -fno-exceptions -fno-access-control "
         "-DTARGET_PC -DNON_MATCHING -DAVOID_UB -I. -I../include")
COMPILERS = {"gcc": "g++", "clang": "clang++ -Wno-everything"}
# ee-gcc 2.96 in ror-build, like the matching build (tools/configure.py CFLAGS).
PS2_CC = "ee-cc ee-gcc2.96 -Os -G0 -fno-exceptions -fno-strict-aliasing -x c++ -I. -I../include -fsyntax-only -w -fno-access-control -DNON_MATCHING"
PTR = 4  # the vptr's size with -m32 (and on the PS2, the Vita)

# `// +0x2920`, `// +0x2920: note` or `// +0x2C..+0x3F`: the offset right
# after the `//` (an offset later in a note is not the member's).
COMMENT = re.compile(r"//\s*\+0x([0-9A-Fa-f]+)\b")


def comment_offsets(text):
    """{line number: offset} for each line with an offset comment; a `//`
    inside a string is not a comment."""
    out = {}
    for n, line in enumerate(text.splitlines(), 1):
        code = re.sub(r'"(?:\\.|[^"\\])*"', '""', line)
        m = COMMENT.search(code)
        if m and code.find("//") == m.start():
            out[n] = int(m.group(1), 16)
    return out


def bare(qual):
    """A base's record name from its qualType: "class Foo" -> "Foo"."""
    return re.sub(r"^(class|struct|union)\s+", "", qual).strip()




SKIP_KINDS = {  # their records cannot be named by offsetof from file scope
    "FunctionDecl": "function", "CXXMethodDecl": "function", "CXXConstructorDecl": "function",
    "CXXDestructorDecl": "function", "CXXConversionDecl": "function",
    "ClassTemplateDecl": "template", "ClassTemplateSpecializationDecl": "template",
    "ClassTemplatePartialSpecializationDecl": "template", "FunctionTemplateDecl": "template",
}


class Walker:
    """Walks clang's JSON AST in document order and lists every member.

    Its locations are delta coded: "file" and "line" appear only when they
    differ from the location printed before, so the current file and line
    are state carried through every location of the walk (loc, range,
    spellingLoc, expansionLoc), including those of subtrees whose members
    are not listed."""

    def __init__(self):
        self.file = None
        self.line = None
        self.fields = []            # dicts: file line record member bitfield vptr skip
        self.poly = {}              # record name -> polymorphic

    def _loc(self, d):
        for k, v in d.items():
            if k == "file":
                self.file = v
            elif k == "line":
                self.line = v
            elif k in ("spellingLoc", "expansionLoc") and isinstance(v, dict):
                self._loc(v)

    def _locs(self, node):
        """Consume a node's own locations; (file, line) of its "loc"."""
        pos = None
        for k in ("loc", "range"):
            v = node.get(k)
            if not isinstance(v, dict):
                continue
            if k == "loc":
                self._loc(v)
                pos = (self.file, self.line)
            else:
                for kk in ("begin", "end"):
                    if isinstance(v.get(kk), dict):
                        self._loc(v[kk])
        return pos

    def run(self, ast):
        self._node(ast, {"ns": "", "rec": None, "skip": None}, None)
        return self

    def _children(self, inner, ctx):
        for i, c in enumerate(inner):
            nxt = inner[i + 1] if i + 1 < len(inner) else None
            self._node(c, ctx, nxt)

    def _node(self, node, ctx, nxt):
        if not isinstance(node, dict):
            return
        kind = node.get("kind")
        pos = self._locs(node)
        inner = node.get("inner") or []
        if kind in SKIP_KINDS:
            self._children(inner, {"ns": ctx["ns"], "rec": None, "skip": ctx["skip"] or SKIP_KINDS[kind]})
        elif kind in ("CXXRecordDecl", "RecordDecl") and node.get("completeDefinition") \
                and not node.get("isImplicit"):
            self._record(node, ctx, nxt, inner)
        elif kind == "NamespaceDecl":
            ns = ctx["ns"] + (node["name"] + "::" if node.get("name") else "")
            self._children(inner, {"ns": ns, "rec": None, "skip": ctx["skip"]})
        elif kind == "FieldDecl" and ctx["rec"] and not node.get("isImplicit"):
            rec = ctx["rec"]
            self.fields.append({"file": pos[0], "line": pos[1], "record": rec["name"],
                                "member": rec["prefix"] + node.get("name", ""), "base": rec["base"],
                                "bitfield": bool(node.get("isBitfield")), "vptr": rec["vptr"],
                                "skip": ctx["skip"]})
            self._children(inner, {"ns": ctx["ns"], "rec": None, "skip": ctx["skip"]})
        elif kind == "FieldDecl" and ctx["skip"]:
            self.fields.append({"file": pos[0], "line": pos[1], "record": None, "member": node.get("name", ""), "base": None,
                                "bitfield": bool(node.get("isBitfield")), "vptr": False, "skip": ctx["skip"]})
            self._children(inner, {"ns": ctx["ns"], "rec": None, "skip": ctx["skip"]})
        else:
            keep = kind in ("TranslationUnitDecl", "LinkageSpecDecl")
            self._children(inner, ctx if keep else {"ns": ctx["ns"], "rec": None, "skip": ctx["skip"]})

    def _record(self, node, ctx, nxt, inner):
        """A record definition. offsetof names it by its own name (qualified
        by the records and namespaces around it), by its typedef's, or, for
        an unnamed record that is an anonymous member or types a member, by
        the record around it and that member."""
        name = node.get("name")
        dd = node.get("definitionData") or {}
        bases = [bare(b["type"]["qualType"]) for b in node.get("bases") or []]
        poly = bool(dd.get("isPolymorphic"))
        intro = poly and not any(self.poly.get(re.sub(r"<.*", "", b), False) for b in bases)
        outer = ctx["rec"]
        if name:
            self.poly[name] = poly
            qual = (outer["name"] + "::" if outer else ctx["ns"]) + name
            rec = {"name": qual, "prefix": "", "base": None, "vptr": intro}
        elif nxt and nxt.get("kind") == "TypedefDecl" and not outer:
            self.poly[nxt["name"]] = poly
            rec = {"name": ctx["ns"] + nxt["name"], "prefix": "", "base": None, "vptr": intro}
        elif nxt and nxt.get("kind") == "FieldDecl" and outer:
            if nxt.get("isImplicit"):            # anonymous struct/union: its members are the outer's
                rec = outer
            else:                                # struct { ... } m_x; or m_x[4]: offsets within m_x
                arr = "[0]" if "[" in nxt.get("type", {}).get("qualType", "") else ""
                base = outer["prefix"] + nxt["name"] + arr
                rec = {"name": outer["name"], "prefix": base + ".", "base": base, "vptr": False}
        else:
            rec = None
        skip = ctx["skip"] or (None if rec else "unnamed")
        self._children(inner, {"ns": ctx["ns"], "rec": rec if not ctx["skip"] else None, "skip": skip})


# Compile a copy: clang can map a stale version of a just-edited file from
# Docker Desktop's bind mount (see host_check.check).
COPY = "W=$(mktemp -d) && cp -r /work/src /work/include $W && ln -s /work/build $W/build && cd $W/src"


def in_image(script, image="ror-host", binary=False):
    """Run a shell script in the image, the repo at /work (as host_check)."""
    import match  # noqa: E402  (docker's path)
    return subprocess.run([match.docker(), "run", "--rm", "--platform", "linux/amd64", "-v", f"{ROOT}:/work",
                           image, "sh", "-c", script], capture_output=True, text=not binary)


def tag(f):
    return f.replace("/", "_")


def host_image():
    """The immutable image ID identifies the exact compiler binaries, flags
    aside. Run that image even if the tag is subsequently rebuilt."""
    import match
    r = subprocess.run([match.docker(), "image", "inspect", "--format", "{{.Id}}", "ror-host"],
                       capture_output=True, text=True)
    if r.returncode or not r.stdout.strip():
        sys.exit("layout check: no ror-host image:\n" + r.stderr)
    return r.stdout.strip()


def source_key(files, image):
    """Hash all source and include bytes (including comments), the tool and
    the compiler configuration. Include order and conditional declarations
    can depend on any of these files, even for a one-file layout check."""
    h = hashlib.sha256()
    h.update(json.dumps([files, image, FLAGS]).encode())
    h.update(Path(__file__).read_bytes())
    for directory in ("src", "include"):
        for p in sorted((ROOT / directory).rglob("*")):
            if p.is_file():
                h.update(p.relative_to(ROOT).as_posix().encode() + b"\0")
                h.update(hashlib.sha256(p.read_bytes()).digest())
    return h.hexdigest()


def dump_asts(files, image, previous="", jobs=4):
    """Return a tar of compressed JSON ASTs, or just a fingerprint on a hit.

    Keep large compiler writes in the container, away from Docker Desktop's
    bind mount. Hash preprocessed inputs too: this covers generated includes
    outside src/include, macro expansion, and the compiler's system headers.
    Never reuse a cache if preprocessing failed for any TU.
    """
    names = " ".join(shlex.quote(f"{f}.cpp") for f in files)
    preprocess = (
        'tag=$(echo "$1" | sed "s|/|_|g; s|\\.cpp$||"); '
        f'if clang++ {FLAGS} -E -CC -dD "$1" > "$T/$tag.pp" 2>/dev/null; then '
        'sha256sum "$T/$tag.pp" | cut -d " " -f1 > "$T/$tag.key"; '
        'else echo uncacheable > "$T/$tag.key"; fi; rm -f "$T/$tag.pp"'
    )
    ast = (
        'tag=$(echo "$1" | sed "s|/|_|g; s|\\.cpp$||"); '
        f'clang++ {FLAGS} -Xclang -ast-dump=json "$1" > "$T/$tag.json" 2>/dev/null || true; '
        'test -s "$T/$tag.json" && gzip -1 "$T/$tag.json"'
    )
    script = (
        f"set -e; {COPY} || exit 1; T=$(mktemp -d); export T; "
        f"printf '%s\\n' {names} | xargs -P {jobs} -I{{}} sh -c {shlex.quote(preprocess)} _ {{}}; "
        'if grep -q uncacheable "$T"/*.key; then echo uncacheable > "$T/fingerprint"; '
        'else cat "$T"/*.key | sha256sum | cut -d " " -f1 > "$T/fingerprint"; fi; '
        f'if [ "$(cat "$T/fingerprint")" = {shlex.quote(previous)} ]; then '
        'tar -cf - -C "$T" fingerprint; else '
        f"printf '%s\\n' {names} | xargs -P {jobs} -I{{}} sh -c {shlex.quote(ast)} _ {{}}; "
        '(cd "$T" && tar -cf - fingerprint ./*.json.gz); fi'
    )
    r = in_image(script, image, binary=True)
    if r.returncode:
        sys.exit(f"layout check: AST dump failed (exit {r.returncode}):\n"
                 + r.stderr[-2000:].decode(errors="replace"))
    return tarfile.open(fileobj=io.BytesIO(r.stdout))


def norm(path):
    """A location's file as a repo path (src/ files relative to src/,
    include/ files as include/...), or None outside the repo."""
    p = (ROOT / "src" / path).resolve()
    try:
        rel = p.relative_to(ROOT)
    except ValueError:
        return None
    return rel.as_posix()


def vptr_pads(fields, source_line):
    """The fields (in declaration order), with "vptr" cleared from the
    ROR_VPTR_PAD member of a record on, and the members after it: on a PC
    the vptr takes 4 bytes of that pad (target.h), so they keep their PS2
    offsets. source_line(file, line) is the text of a field's line."""
    padded = set()
    for fd in fields:
        if fd["vptr"] and "ROR_VPTR_PAD" in source_line(fd["file"], fd["line"]):
            padded.add(fd["record"])
        yield {**fd, "vptr": False} if fd["vptr"] and fd["record"] in padded else fd


def ast_fields(item):
    """Decode one TU's AST in a worker; preserve the full location walk."""
    f, compressed = item
    try:
        return Walker().run(json.loads(gzip.decompress(compressed))).fields
    except (ValueError, OSError, EOFError) as exc:
        raise ValueError(f"no valid AST for {f}: {exc}") from exc


def ast_inputs(files, archive):
    for f in files:
        try:
            with archive.extractfile(f"./{tag(f)}.json.gz") as stream:
                yield f, stream.read()
        except (KeyError, OSError) as exc:
            sys.exit(f"layout check: no AST for {f}: {exc}")


def collect(files, archive):
    """(entries, skipped): each member with an offset comment once, with the
    first of `files` whose AST shows it; skipped: those offsetof cannot name."""
    comments, texts, paths = {}, {}, {}
    entries, skipped, seen = [], [], set()
    # Process in the original TU order even though parsing is parallel: the
    # first TU/field that names a comment determines which check we generate.
    if len(files) < 4:
        results = list(map(ast_fields, ast_inputs(files, archive)))
    else:
        with ProcessPoolExecutor(max_workers=4) as pool:
            results = list(pool.map(ast_fields, ast_inputs(files, archive)))
    for f, ast in zip(files, results):
        fields = []
        for fd in ast:
            path = fd["file"]
            if path not in paths:
                paths[path] = norm(path) if path else None
            rp = paths[path]
            if rp is None:
                continue
            if rp not in comments:
                texts[rp] = (ROOT / rp).read_text(errors="replace").splitlines()
                comments[rp] = comment_offsets("\n".join(texts[rp]))
            fields.append({**fd, "file": rp})
        for fd in vptr_pads(fields, lambda f, n: texts[f][n - 1] if 0 < n <= len(texts[f]) else ""):
            rp = fd["file"]
            key = (rp, fd["line"])
            if key in seen or fd["line"] not in comments[rp]:
                continue
            seen.add(key)
            e = {**fd, "file": rp, "tu": f, "offset": comments[rp][fd["line"]]}
            if fd["skip"] or fd["bitfield"] or not fd["record"]:
                e["why"] = "bitfield" if fd["bitfield"] else (fd["skip"] or "unnamed")
                skipped.append(e)
            else:
                entries.append(e)
    return entries, skipped, comments, seen


def scan(files):
    """Reuse only the member enumeration, never the compiler's verdict.
    The cache must match both the source tree and current preprocessed input."""
    OUT.mkdir(parents=True, exist_ok=True)
    image = host_image()
    key = source_key(files, image)
    cache = OUT / ("members-" + hashlib.sha256(json.dumps(files).encode()).hexdigest() + ".json")
    cached = {}
    try:
        cached = json.loads(cache.read_text(encoding="utf-8"))
    except (OSError, ValueError):
        pass
    previous = cached.get("fingerprint", "") if cached.get("key") == key else ""
    if not re.fullmatch(r"[0-9a-f]{64}", previous):
        previous = ""
    with dump_asts(files, image, previous) as archive:
        fingerprint = archive.extractfile("fingerprint").read().decode().strip()
        if fingerprint == previous and previous:
            entries, skipped = cached["entries"], cached["skipped"]
            comments = {f: {int(n): offset for n, offset in c.items()}
                        for f, c in cached["comments"].items()}
            seen = {(e["file"], e["line"]) for e in entries + skipped}
        else:
            entries, skipped, comments, seen = collect(files, archive)
    if source_key(files, image) != key:
        sys.exit("layout check: source files changed during AST collection; run again")
    if fingerprint != previous and re.fullmatch(r"[0-9a-f]{64}", fingerprint):
        data = {"key": key, "fingerprint": fingerprint, "entries": entries,
                "skipped": skipped, "comments": comments}
        temp = cache.with_suffix(f".{os.getpid()}.tmp")
        temp.write_text(json.dumps(data), encoding="utf-8")
        temp.replace(cache)
    return entries, skipped, comments, seen


def expected(e, ps2=False):
    """The offset the comment means for this compiler: the comment on the
    PS2, +4 on a PC for a member of a class that introduces the vptr."""
    return e["offset"] + (PTR if e["vptr"] and not ps2 else 0)


def offset_expr(e, ps2):
    """offsetof(record, member), minus offsetof(record, base) for a member
    of an unnamed struct that types a member (its comments are relative)."""
    def one(m):
        if ps2:  # 2.96 has no __builtin_offsetof; this is <stddef.h>'s offsetof
            return f"((unsigned int)&((({e['record']} *)0)->{m}))"
        return f"__builtin_offsetof({e['record']}, {m})"
    return one(e["member"]) + (f" - {one(e['base'])}" if e.get("base") else "")


def check_source(tu, entries, ps2=False, show=False):
    """The check file for one source file: the file itself, then one line
    per member (entries[i] is line i + 4), then a line that
    must fail, so a compile that stopped early is never a pass."""
    lines = [f"// Generated by tools/layout_check.py: the offset comments seen by {tu}.cpp",
             f'#include "{tu}.cpp"',
             "template <unsigned int N> struct ror_offset_is;" if show else "// (one line per member)"]
    for i, e in enumerate(entries):
        x = offset_expr(e, ps2)
        if show:
            lines.append(f"ror_offset_is<({x})> ror_layout_{i};")
            continue
        lines.append(f"typedef char ror_layout_{i}[({x} == {expected(e, ps2):#x}) ? 1 : -1]; "
                     f"// {e['file']}:{e['line']}")
    lines.append("typedef char ror_layout_end[-1]; // must fail: the compile got here")
    return "\n".join(lines) + "\n"


# "f.check.cpp:12:5: error: ..." (g++, clang++) or "f.check.cpp:12: ..." (2.96,
# which prints no column and no "error:"); warnings are off (-w).
ERROR = re.compile(r"^(\S+?\.check\.cpp):(\d+):(?:\d+:)? (?:error: )?(?!warning)(.*)")


def compile_checks(groups, ps2=False, show=False, jobs=4):
    """{tu: {compiler: {line: [errors]}}} for the check files of groups
    ({tu: entries}); exits if a compile did not reach the end of its file."""
    suffix = ".show" if show else ""
    if not groups:
        return {}
    names = " ".join(shlex.quote(f"{tag(tu)}{suffix}.check.cpp") for tu in groups)
    comps = {"ee-gcc": PS2_CC} if ps2 else {t: c + (" -ferror-limit=0" if t == "clang" else "")
                                              for t, c in COMPILERS.items()}
    runs = "; ".join(f'printf "@@@ %s {t}\\n" "$1"; {c} {"" if ps2 else FLAGS} "$1" 2>&1' for t, c in comps.items())
    run_checks = f'out=$({runs}); printf "%s\\n" "$out" > "$1.out"'
    with tempfile.TemporaryDirectory(dir=OUT, prefix="checks-") as tmp:
        for tu, ents in groups.items():
            (Path(tmp) / f"{tag(tu)}{suffix}.check.cpp").write_text(check_source(tu, ents, ps2, show))
        source = shlex.quote("/work/" + Path(tmp).relative_to(ROOT).as_posix())
        script = (f"set -e; {COPY} || exit 1; cp -r {source} ../checks; "
                  f"printf '%s\\n' {names} | xargs -P {jobs} -I{{}} sh -c "
                  f"{shlex.quote(run_checks)} _ ../checks/{{}}; cat ../checks/*.out")
        r = in_image(script, "ror-build" if ps2 else "ror-host")
    res = {tu: {t: {} for t in comps} for tu in groups}
    cur = None
    for line in r.stdout.splitlines():
        m = re.match(r"^@@@ \S*/(\S+?)\.check\.cpp (\S+)$", line)
        if m:
            cur = (m.group(1).removesuffix(".show"), m.group(2))
            continue
        m = ERROR.match(line)
        if m and cur:
            tu = next((t for t in groups if f"{tag(t)}{suffix}.check.cpp" == Path(m.group(1)).name), None)
            if tu:
                res[tu][cur[1]].setdefault(int(m.group(2)), []).append(m.group(3))
    stopped = [f"{tu} [{t}]" for tu in groups for t in comps
               if (len(groups[tu]) + 4) not in res[tu][t] and not show]
    if r.returncode or stopped:
        sys.exit("layout check: these compiles stopped before the end of their check file "
                 "(not counted as passing):\n  " + "\n  ".join(stopped[:20]) + "\n" + r.stdout[-1500:] + r.stderr[-1500:])
    return res


def all_files():
    return sorted(p.relative_to(ROOT / "src").with_suffix("").as_posix()
                  for p in (ROOT / "src").rglob("*.cpp")
                  # newlib (C, as published): the PC has its own C library
                  if "sdk" not in p.relative_to(ROOT / "src").parts[:1])


def run(files, ps2=False, quiet=False):
    """Check the offset comments the files see. Returns the failures, each
    an entry with "got" ({compiler: offset or error text})."""
    entries, skipped, comments, seen = scan(files)
    groups = {}
    for e in entries:
        groups.setdefault(e["tu"], []).append(e)
    res = compile_checks(groups, ps2)
    bad = {}
    for tu, ents in groups.items():
        for comp, errs in res[tu].items():
            for i, e in enumerate(ents):
                if i + 4 in errs:
                    bad.setdefault((tu, i), {})[comp] = errs[i + 4]
    if bad:  # second compile: the offsets the compiler gave the failing members
        show = {}
        for (tu, i) in bad:
            show.setdefault(tu, []).append(groups[tu][i])
        sres = compile_checks(show, ps2, show=True)
        index = {}
        for tu, ents in show.items():
            for j, e in enumerate(ents):
                for comp, errs in sres[tu].items():
                    m = re.search(r"ror_offset_is<(\d+)u?>", " ".join(errs.get(j + 4, [])))
                    index.setdefault(id(e), {})[comp] = int(m.group(1)) if m else None
    fails = []
    for (tu, i), errs in sorted(bad.items()):
        e = dict(groups[tu][i])
        got = index.get(id(groups[tu][i]), {})
        e["got"] = {c: (f"{got[c]:#x}" if got.get(c) is not None else "; ".join(errs[c])[:160])
                    for c in errs}
        fails.append(e)
    if not quiet:
        mode = "ee-gcc 2.96 (TARGET_PS2)" if ps2 else "g++/clang++ -m32 (TARGET_PC)"
        for e in sorted(fails, key=lambda e: (e["file"], e["line"])):
            what = f"{e['record']}::{e['member']}"
            print(f"{e['file']}:{e['line']}: {what}: comment +{e['offset']:#x}"
                  + (f" (PC +{expected(e):#x}: vptr first)" if e["vptr"] and not ps2 else "")
                  + "; " + ", ".join(f"{c} {g}" for c, g in sorted(e["got"].items())))
        print(f"layout check, {mode}: {len(entries)} members checked in {len(groups)} files, "
              f"{len(skipped)} offset comments on members offsetof cannot name, "
              f"{len(fails)} wrong")
    return fails, entries, skipped


def main():
    ap = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    ap.add_argument("files", nargs="*")
    ap.add_argument("--ps2", action="store_true", help="check with ee-gcc 2.96 (ror-build image)")
    ap.add_argument("--list", action="store_true", help="list the members checked and those skipped")
    a = ap.parse_args()
    files = [f.removeprefix("src/").removesuffix(".cpp") for f in a.files] or all_files()
    if a.list:
        entries, skipped, comments, seen = scan(files)
        for e in entries:
            print(f"{e['file']}:{e['line']}\t{e['record']}\t{e['member']}\t{e['offset']:#x}"
                  + ("\tvptr+4" if e["vptr"] else ""))
        for e in skipped:
            print(f"{e['file']}:{e['line']}\tskipped ({e['why']})\t{e['member']}\t{e['offset']:#x}")
        loose = [f"{f}:{n}" for f, c in comments.items() for n in c if (f, n) not in seen]
        print(f"# {len(entries)} checked, {len(skipped)} skipped, {len(loose)} offset comments on no member "
              f"(a note such as `// +0x94: vtable`): " + " ".join(loose[:40]))
        return
    fails, _, _ = run(files, a.ps2)
    sys.exit(1 if fails else 0)


if __name__ == "__main__":
    main()
