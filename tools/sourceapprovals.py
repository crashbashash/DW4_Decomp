#!/usr/bin/env python3
"""sourceapprovals.py — owner approval of inline `asm` and `volatile` in C and C++ sources.

An `asm` statement or a `volatile` passes the byte check whether or not plain C could have produced
the same bytes, so either can force a match the original source did not have. A function using one
counts as matched only once the project owner has reviewed the evidence and added a row to
config/source-approvals.tsv. Until then `make check` files it as `unapproved`: its source stays and
links byte-identically, but it counts in no matched figure (docs/engine/source-approvals.md).

A row is `kind <TAB> symbol <TAB> count <TAB> evidence`: `asm`, `volatile`, `asm-function` or `local-decl`,
the function, how many uses reach it, and the anchor of the evidence in docs/engine/source-approvals.md. `asm-function`
approves a whole MWCC `asm` function, written in assembly in the original source (its count is 1); without
the row such a function is an asm body, which counts in no matched figure. In an EE GCC unit the same row
approves a file-scope `__asm__` block defining one function (tools/asmsources.py `gcc_functions`); without
it that function is `unapproved`. The count voids the
approval when another use appears. A call of an MWCC `__I_<mnemonic>` instruction builtin emits the
instruction it names, so it counts as an `asm` use. `sync` and `ei` need no row, since C cannot spell
them, and stock source under src/third_party/ is out of scope, as it is for tools/inline_asm.py.

A `local-decl` row is the odd one out: its symbol is the declared symbol, not a function, and its count is the
number of local declarations of it outside its home that the owner approved, in the whole tree (the copy a
unit keeps because the header form changes its bytes, tools/declarations.py). Those copies leave
`decl.local_externs` and the readable `declarations` check. Another copy, or none left, voids the row:
`--stale` reports it and the copies count as debt again.

A `volatile-member` row approves a declaration instead of its readers: its symbol is a type (struct tag or typedef
name) and its count the `volatile` keywords in the type's definition. A type whose definition holds exactly that
many leaves them out of every function's count, so a function that only reaches the type needs no row, and one that
writes a `volatile` of its own still does. Another keyword in the type, or one less, voids the row: the members then
count for each function that reaches the type, as without it, and `--stale` reports the row.

A function row names the symbols.txt symbol. A function that became a C++ member keeps its row: the
source defines it as `igTraversal::apply`, and config/SLUS-20836/compiler-names.tsv binds its compiler name
(`apply__Q33Gap2Sg11igTraversalFP6igNode`) to the symbol, so the row counts what reaches that member (class
and method: a library unit defines many an `apply`).

The kernel patches' functions (tools/kpatch.py) are no image functions, but their `asm` and `volatile`
need rows all the same, keyed by the patch function's name (`<name>_<patch>` when several patches define
one name, tools/kpatch.py `functions`).

  python3 tools/sourceapprovals.py --list     # the unapproved queue, for the owner to review
  python3 tools/sourceapprovals.py --stale    # rows whose function no longer uses what they approve
"""
import argparse
import bisect
import functools
import srctext
import os
import re
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(HERE)
sys.path.insert(0, HERE)
import asmsources  # noqa: E402
import compiler_names  # noqa: E402
from demangle import demangle  # noqa: E402
import kpatch  # noqa: E402
import inline_asm  # noqa: E402
import units  # noqa: E402
import unitprofiles  # noqa: E402
import unitobjects  # noqa: E402

TABLE = os.path.join(ROOT, "config", "source-approvals.tsv")
INCLUDE = os.path.join(ROOT, "include")
FUNCTION_KINDS = ("asm", "volatile", "asm-function")   # rows keyed by the function that uses the construct
LOCAL_DECL = "local-decl"                              # rows keyed by the symbol declared outside its home
VOLATILE_MEMBER = "volatile-member"                     # rows keyed by the type that declares the members
KINDS = FUNCTION_KINDS + (LOCAL_DECL, VOLATILE_MEMBER)
_STRING = re.compile(r'"(?:\\.|[^"\\\n])*"')
_VOLATILE = re.compile(r"\b(?:__volatile__|volatile)\b")
_INCLUDE = re.compile(r'^\s*#\s*include\s*"([^"]+)"', re.M)
_WORD = re.compile(r"[A-Za-z_]\w*")
_USE_WORD = re.compile(r"asm|volatile|__I_")
# an MWCC instruction builtin (`__I_mfc0(3, 12)`, `__I_nop()`): inline assembly by another name
_BUILTIN = re.compile(r"(?<!\w)__I_\w+\s*\(")
# `inline`, or GCC's `__inline` and `__inline__`, which Sony's headers spell
_INLINE = re.compile(r"\b(?:__)?inline(?:__)?\b")
_header_cache = {}
_defined_cache = {}
_source_cache = {}


def load(path=TABLE):
    """{(kind, symbol): (count, evidence)} from the approval table."""
    rows = {}
    if not os.path.exists(path):
        return rows
    for n, line in enumerate(open(path), 1):
        if not line.strip() or line.startswith("#"):
            continue
        cols = [c.strip() for c in line.rstrip("\n").split("\t")]
        if len(cols) != 4 or not all(cols) or cols[0] not in KINDS or not cols[2].isdigit() or int(cols[2]) < 1:
            raise ValueError("%s:%d: expected `%s<TAB>symbol<TAB>count<TAB>evidence`" % (path, n, "|".join(KINDS)))
        key = (cols[0], cols[1])
        if key in rows:
            raise ValueError("%s:%d: %s %s is listed twice" % (path, n, cols[0], cols[1]))
        rows[key] = (int(cols[2]), cols[3])
    return rows


def in_scope(path):
    rel = os.path.relpath(os.path.abspath(path), ROOT)
    return not asmsources.is_assembly(path) and "third_party" not in rel.split(os.sep)


def _blank(text):
    """The text with comments and string contents gone, so only code is counted. `asm("nop")` keeps
    its parentheses, and what its string held decides whether it is hardware, so the strings of asm
    statements are read before this."""
    return _STRING.sub('""', inline_asm.blank_comments(text))


def _count(text):
    """(asm statements and instruction builtin calls C could spell, volatile keywords) in a source text."""
    asm = sum(1 for _s, _e, body in inline_asm.statements(text) if not inline_asm.is_hardware(body))
    blank = _blank(text)
    return asm + len(_BUILTIN.findall(blank)), len(_VOLATILE.findall(blank))


@functools.lru_cache(maxsize=4096)
def _holds_use(text):
    """Whether the text of one file holds anything `_count` counts: hundreds of sources read the same headers."""
    return bool(_USE_WORD.search(text)) and _count(text) != (0, 0)


@functools.lru_cache(maxsize=64)
def _use_sites(text):
    """(offsets of the asm statements and builtin calls `_count` counts, offsets of its volatile keywords)."""
    spaced = _spaced(text)
    asm = [start for start, _e, body in inline_asm.statements(text) if not inline_asm.is_hardware(body)]
    asm += [m.start() for m in _BUILTIN.finditer(spaced)]
    return tuple(asm), tuple(m.start() for m in _VOLATILE.finditer(spaced))


@functools.lru_cache(maxsize=1024)
def _member_sites(text):
    """{type name: [the offsets of the `volatile` keywords in one definition of it, per definition]} of the types
    one file defines at file scope. A type answers to its tag and its typedef name."""
    out = {}
    if "volatile" not in text:
        return out
    volatile, spaced = _use_sites(text)[1], _spaced(text)
    for start, end in _file_scope_statements(text, [(s, e) for _key, _nm, s, e in _definition_keys(text)]):
        inside = volatile[bisect.bisect_left(volatile, start):bisect.bisect_left(volatile, end)]
        body = spaced[start:end]
        if not inside or not _TYPE_DEF.match(body) or "{" not in body:
            continue
        opening, closing = start + body.index("{"), start + body.rindex("}")
        members = tuple(at for at in inside if opening < at < closing)
        if members:
            for name in set(_NAME.findall(_unnest(body, "{}"))) - _C_KEYWORDS:
                out.setdefault(name, []).append(members)
    return out


@functools.lru_cache(maxsize=64)
def _approved_members(text, starts, members):
    """The offsets in `text` of the `volatile` keywords the `volatile-member` rows approve: those of each
    definition of a row's type that holds as many as the row counts. `text` joins the files that begin at `starts`
    (`_source`), and `members` holds the rows' (type name, count)."""
    approved = set()
    for start, end in zip(starts, starts[1:] + (len(text),)):
        sites = _member_sites(text[start:end])
        approved.update(start + at for name, count in members for found in sites.get(name, ())
                        if len(found) == count for at in found)
    return frozenset(approved)


def _members(rows):
    return {symbol: count for (kind, symbol), (count, _evidence) in rows.items() if kind == VOLATILE_MEMBER}


def _reaching_count(text, name, approved=()):
    """`_count(_reachable_text(text, name))` without scanning the text again for each of a library unit's
    thousands of members: a use reaches the function when the reachable text still holds its first character.
    `approved` holds the offsets of the `volatile` keywords left out (`_approved_members`)."""
    reach = _Reach(text, name)
    asm, volatile = _use_sites(text)
    return (sum(1 for at in asm if _reachable_slice(text, reach, at, at + 1) == text[at]),
            sum(1 for at in volatile
                if at not in approved and _reachable_slice(text, reach, at, at + 1) == text[at]))


def _reachable_text(text, name):
    """The text of function `name` with every other top-level definition blanked, except the inline
    helpers it reaches by name: those are compiled into it. A file-scope declaration or macro
    stays only when the function or a kept helper names something it declares, directly or through
    a type definition or macro it reaches (C keywords aside, so a shared type name keeps it): a `volatile`
    global reaches the functions that use it, and a `volatile` member the functions that reach its type.
    Blanking keeps newlines and spaces out every other character, so offsets still index `text`."""
    return _reachable_slice(text, _Reach(text, name), 0, len(text))


def _reachable_slice(text, reach, start, end):
    """`_reachable_text(text, name)[start:end]`, given `_Reach(text, name)`, without building the whole text: a
    library unit's thousands of members each ask about a few offsets of a text of megabytes."""
    if reach.plan is None:
        return text[start:end]
    starts, spans, reach_end = reach.plan[4]
    out, at = [], max(0, start)
    end = min(end, len(text))
    while at < end:
        # the spans that can hold `at` start at or before it and end after it: walk back from the last
        # one starting at or before it while some span so far still ends after it
        k = bisect.bisect_right(starts, at) - 1
        gone_to = None
        while k >= 0 and reach_end[k] > at:
            s, e, definition, statement = spans[k]
            if e > at and (definition not in reach.keep if statement is None else statement not in reach.reached()):
                gone_to = e if gone_to is None else max(gone_to, e)
            k -= 1
        if gone_to is None:
            # kept up to the next span's start
            k = bisect.bisect_right(starts, at)
            stop = min(end, starts[k]) if k < len(starts) else end
            out.append(text[at:stop])
        else:
            stop = min(end, gone_to)
            out.append(_NOT_NEWLINE.sub(" ", text[at:stop]))
        at = stop
    return "".join(out)


class _Reach:
    """What function `name` reaches in `text` (see `_reachable_text`): `keep`, the definitions kept (itself and
    the inline helpers it names), and `reached()`, the file-scope statements reached, worked out on first
    use (a use inside a definition needs only `keep`). `plan` is None when the text defines nothing. `name` is
    a definition key (`_definition_keys`); a bare member name stands for every member of that name."""

    def __init__(self, text, name):
        self.plan = _reach_plan(text)
        self._reached = None
        defs, bodies = self.plan[:2]
        if not defs:
            self.plan, self.keep = None, set()
            return
        by_name = self.plan[5]
        start = [name] if name in bodies else by_name.get(name)
        if not start:
            raise KeyError("%s is not defined here" % name)
        keep, pending = set(start), list(start)
        while pending:
            for word in bodies[pending.pop()][2]:
                for key in by_name.get(word, ()):
                    if key not in keep and bodies[key][4]:
                        keep.add(key)
                        pending.append(key)
        self.keep = keep

    def reached(self):
        if self._reached is None:
            bodies, statements, by_key = self.plan[1:4]
            # a statement is reached when one of its keys is used; reaching it uses what it passes on
            used, pending, reached = set(), [], set()
            for nm in self.keep:
                for word in bodies[nm][3]:
                    if word not in used:
                        used.add(word)
                        pending.append(word)
            while pending:
                for k in by_key.get(pending.pop(), ()):
                    if k not in reached:
                        reached.add(k)
                        for word in statements[k][3]:
                            if word not in used:
                                used.add(word)
                                pending.append(word)
            self._reached = reached
        return self._reached


_NOT_NEWLINE = re.compile(r"[^\n]")


@functools.lru_cache(maxsize=64)
def _definition_keys(text):
    """((key, name, start, end)) of `units.definitions(text)`. A member defined outside its class
    (`void igTraversal::apply(igNode *root)`) is keyed `igTraversal::apply`, since a library unit defines many
    an `apply`; any other definition by its name."""
    out = []
    for name, start, end in units.definitions(text):
        head = text[start:text.index("{", start)] if "::" not in name else ""
        m = re.search(r"(\w+)\s*::\s*%s\s*\(" % re.escape(name), head)
        out.append(("%s::%s" % (m.group(1), name) if m else name, name, start, end))
    return tuple(out)


@functools.lru_cache(maxsize=None)
def _member_key(name):
    """The definition key (`igTraversal::apply`) of a member's compiler name, else None."""
    if "__" not in name:
        return None
    found = demangle(name)
    return "%s::%s" % (found.class_name, found.name) if found and found.class_name and not found.data else None


def _bound():
    """{retail name: [compiler names]} from config/SLUS-20836/compiler-names.tsv."""
    table = compiler_names.load()
    if _bound_cache.get("table") is not table:
        out = {}
        for name, (_va, retail) in table.items():
            out.setdefault(retail, []).append(name)
        _bound_cache.update(table=table, out=out)
    return _bound_cache["out"]


_bound_cache = {}


@functools.lru_cache(maxsize=64)
def _reach_plan(text):
    """What `_reach` needs of one source text, built once: a library unit's thousands of members each
    ask about the same text. -> (`_definition_keys(text)`, {key: (start, end, words, names, is inline)}, the
    file-scope statements as (start, end, keys, passes), {key: [statement indices]}, the spans `_reachable_slice`
    looks an offset up in: (their starts, [(start, end, definition key, None) or (start, end, None, statement
    index)] in start order, the furthest end of each span and those before it), {name: [definition keys]})."""
    defs = _definition_keys(text)
    if not defs:
        return defs, {}, [], {}, ([], [], []), {}
    bodies, by_name = {}, {}
    for key, nm, s, e in defs:
        body = _blank(text[s:e])
        bodies[key] = (s, e, frozenset(_WORD.findall(body)), frozenset(_NAME.findall(body)),
                       bool(_INLINE.search(text[s:text.index("{", s)])))
        if key not in by_name.setdefault(nm, []):
            by_name[nm].append(key)
    statements = []
    for s, e in _file_scope_statements(text, [(s, e) for _key, _nm, s, e in defs]):
        body = _blank(text[s:e])
        words = set(_NAME.findall(body)) - _C_KEYWORDS
        # a type definition is reached by its tag or typedef name, not by a member's name
        if _TYPE_DEF.match(body):
            keys, passes = set(_NAME.findall(_unnest(body, "{}"))) - _C_KEYWORDS, words
        elif _PROPAGATES.match(body):
            # a macro is reached by its name, and passes on the names it uses, its parameters aside
            macro = _MACRO.match(body)
            keys = {macro.group(1)}
            passes = words - keys - set(_NAME.findall(macro.group(2) or ""))
        else:
            # a variable or function declaration passes on its type names, not its parameter names
            keys, passes = words, set(_NAME.findall(_unnest(body, "()"))) - _C_KEYWORDS
        statements.append((s, e, keys, passes))
    by_key = {}
    for k, (_s, _e, keys, _passes) in enumerate(statements):
        for key in keys:
            by_key.setdefault(key, []).append(k)
    spans = sorted([(s, e, key, None) for key, _nm, s, e in defs]
                   + [(s, e, None, k) for k, (s, e, _keys, _passes) in enumerate(statements)],
                   key=lambda span: (span[0], span[1]))
    reach_end, furthest = [], -1
    for span in spans:
        furthest = max(furthest, span[1])
        reach_end.append(furthest)
    return defs, bodies, statements, by_key, ([span[0] for span in spans], spans, reach_end), by_name


_C_KEYWORDS = frozenset(
    "auto break case char const continue default do double else enum extern float for goto if inline int long "
    "register restrict return short signed sizeof static struct switch typedef union unsigned void volatile while "
    "__volatile__ __inline__ __inline __attribute__ __restrict__ __extension__ bool class asm __asm__ __asm "
    "define undef include ifdef ifndef elif endif pragma defined".split())
_NAME = re.compile(r"(?<![\w])[A-Za-z_]\w*")
# A type definition is reached by its tag or typedef name and passes on every name it uses (a member's
# type); a macro is reached by its name and passes on the names it uses, its parameters aside; a variable or function declaration is reached
# by its names and passes on only those outside parentheses, so a parameter's name links nothing.
_TYPE_DEF = re.compile(r"\s*(?:typedef\b|struct\b|union\b|enum\b)")
_PROPAGATES = re.compile(r"\s*#\s*define\b")
_MACRO = re.compile(r"\s*#\s*define\s+(\w+)(\([^)]*\))?")


def _unnest(text, pair):
    """The text with every bracketed span of `pair`, and what it holds, spaced out."""
    opening, closing = pair
    out, depth, at = [], 0, 0
    for bracket in re.finditer("[%s]" % re.escape(pair), text):
        if bracket.group() == opening:
            if depth == 0:
                out.append(text[at:bracket.start()])
                at = bracket.start()
            depth += 1
        elif depth:
            depth -= 1
            if depth == 0:
                out.append(" " * (bracket.end() - at))
                at = bracket.end()
    out.append(" " * (len(text) - at) if depth else text[at:])
    return "".join(out)


def _spaced(text):
    """The text with comments and string contents spaced out, so offsets still index the original."""
    return _STRING.sub(lambda m: '"' + " " * (len(m.group(0)) - 2) + '"', inline_asm.blank_comments(text))


_IN_STATEMENT = re.compile(r"[{}();]")
_NOT_SPACE = re.compile(r"\S")
_SCOPE_BLOCK = re.compile(r'(?:extern\s*"\s*"|\bnamespace(?:\s+[A-Za-z_]\w*)?)\s*\{')


def _file_scope_statements(text, kept):
    """[(start, end)] of the declarations a file makes outside its definitions (`kept`): each runs to its
    `;` at brace and parenthesis depth 0, and a preprocessor line, continuations included, is one statement.
    An `extern "C" { … }` linkage block and a `namespace N { … }` are transparent, as in `units.definitions`:
    their declarations are statements of their own (a header's `#ifdef __cplusplus` wrapping opens the first on
    one line and closes it on another), and what follows the closing brace is none of theirs. A file-scope `volatile` reaches a function only through a name the function uses, so the
    text of the other statements is what `_reachable_text` may blank."""
    clean = _spaced(text)
    inside = sorted(kept)
    out, i, n, start, depth, scopes = [], 0, len(clean), None, 0, 0
    at = 0   # the definitions are sorted and disjoint, and `i` only grows: the first one not yet behind it
    while i < n:
        while at < len(inside) and inside[at][1] <= i:
            at += 1
        hit = inside[at] if at < len(inside) and inside[at][0] <= i else None
        if hit:
            if start is not None and depth == 0:
                out.append((start, i))
            start = None
            i = hit[1]
            continue
        c = clean[i]
        if start is None and c == "#" and not clean[clean.rfind("\n", 0, i) + 1:i].strip():
            end = i
            while True:
                end = clean.find("\n", end)
                if end < 0:
                    end = n
                    break
                if clean[end - 1] != "\\":
                    break
                end += 1
            out.append((i, end))
            i = end
            continue
        if start is None and depth == 0:
            block = _SCOPE_BLOCK.match(clean, i)
            if block:
                scopes += 1
                i = block.end()
                continue
            if c == "}" and scopes:
                scopes -= 1
                i += 1
                continue
        if start is None and not c.isspace():
            start = i
        if c in "{(":
            depth += 1
        elif c in "})":
            depth -= 1
        elif c == ";" and depth == 0 and start is not None:
            out.append((start, i + 1))
            start = None
        # inside a statement only a bracket, a `;` or the next definition changes anything; before one, only
        # what is no space
        stop = (_IN_STATEMENT if start is not None else _NOT_SPACE).search(clean, i + 1)
        i = min(stop.start() if stop else n, inside[at][0] if at < len(inside) else n)
    if start is not None:
        out.append((start, n))
    return out


def _read(path):
    return srctext.read(path, errors="surrogateescape")


def _header(path):
    """(text, the headers it includes) of one project header, read once per run."""
    if path not in _header_cache:
        text = _read(path)
        _header_cache[path] = (text, _includes(text, os.path.dirname(path)))
    return _header_cache[path]


def _includes(text, directory):
    found = []
    for name in _INCLUDE.findall(inline_asm.blank_comments(text)):
        for base in (directory, INCLUDE):
            path = os.path.normpath(os.path.join(base, name))
            if os.path.isfile(path):
                found.append(path)
                break
    return found


def _header_texts(includes, seen):
    """[(path, text)] of the project headers a source includes and what they include, each once, a
    header's own includes ahead of it as the preprocessor reads them."""
    out = []
    for path in includes:
        if path in seen:
            continue
        seen.add(path)
        text, nested = _header(path)
        out += _header_texts(nested, seen)
        out.append((path, text))
    return out


def defines(path, name):
    """Whether `path` holds a top-level definition of `name` (see `definition`): a whole-file member does, while
    a function the compiler emits from another definition (an out-of-line copy) does not."""
    return definition(path, name) is not None


def definition(path, name):
    """The top-level definition in `path` that answers for `name`, or None: `name` itself; the member a compiler
    name names (`igTraversal::apply` for `apply__Q33Gap2Sg11igTraversalFP6igNode`); or the member
    config/SLUS-20836/compiler-names.tsv binds a symbols.txt name to (`Gap__Bec__beHitLandModelTraversal__vfunc_23`,
    that compiler name's symbol)."""
    if path not in _defined_cache:
        _defined_cache[path] = ({key for key, _nm, _s, _e in _definition_keys(_read(path))}
                                | {nm for _key, nm, _s, _e in _definition_keys(_read(path))}
                                | asmsources.gcc_function_names(path))
    defined = _defined_cache[path]
    if name in defined:
        return name
    for compiler_name in [name] + _bound().get(name, []):
        key = _member_key(compiler_name)
        if key in defined:
            return key
    return None


def uses(path, name, members=None):
    """{"asm": n, "volatile": n} reaching function `name` as defined in `path` (see `definition`). `members`,
    {type name: count}, leaves out the `volatile` members the `volatile-member` rows approve."""
    if not in_scope(path):
        return {"asm": 0, "volatile": 0, "asm-function": 0}
    if name in asmsources.gcc_function_names(path):
        # a file-scope `__asm__` block that defines the function: it is the one use, and reaches no C
        return {"asm": 0, "volatile": 0, "asm-function": 1}
    # blanking only removes text, so a source with nothing to count has nothing to count for any of its
    # functions; a whole library unit holds thousands, and its reachable text is costly to build
    text, offsets, asm_bodies, counted = _source(path)
    if not counted:
        a, v = 0, 0
    else:
        approved = _approved_members(text, tuple(sorted(offsets.values())), tuple(members.items())) if members else ()
        a, v = _reaching_count(text, definition(path, name) or name, approved)
    return {"asm": a, "volatile": v, "asm-function": int(name in asm_bodies)}


def _source(path):
    """(text, {header: offset}, its asm bodies' names, whether any of its files holds a use) of one source, read
    once per version of the file: its project headers come first, as the preprocessor reads them, so a header's
    helpers, macros and declarations reach a function the same way the file's own do, and the offsets place each
    header, and the file itself after them, in the text. A library unit's thousands of members would each expand it again (and stat each of its
    fragments again for `unitprofiles.asm_body_names`)."""
    st = os.stat(path)
    stamp = (st.st_mtime_ns, st.st_size)
    hit = _source_cache.get(path)
    if hit is None or hit[0] != stamp:
        own = _read(path)
        parts, offsets, at = [], {}, 0
        for header, header_text in _header_texts(_includes(own, os.path.dirname(os.path.abspath(path))), set()):
            offsets[header] = at
            parts.append(header_text + "\n")
            at += len(header_text) + 1
        offsets[path] = at
        text = "".join(parts) + own
        hit = _source_cache[path] = (stamp, (text, offsets, unitprofiles.asm_body_names(path),
                                             any(map(_holds_use, parts + [own]))))
    return hit[1]


def approved_asm_function(path, name, rows=None):
    """Whether `name` is an MWCC `asm` function, or an EE GCC unit's file-scope `__asm__` function, in `path`
    with a current `asm-function` row."""
    rows = load() if rows is None else rows
    row = rows.get(("asm-function", name))
    return row is not None and row[0] == 1 and (name in unitprofiles.asm_body_names(path)
                                                or name in asmsources.gcc_function_names(path))


def problem(path, name, rows=None, row=None):
    """Why function `name` is not approved, or None. `name` is the definition in the source: an
    emitted member's owner. `row` is the symbol its approval row names when that differs (a static
    the symbol map names apart)."""
    rows = load() if rows is None else rows
    found = uses(path, name, _members(rows))
    missing = []
    for kind in FUNCTION_KINDS:
        count = found[kind]
        if not count:
            continue
        row_found = rows.get((kind, row or name))
        if row_found is None:
            missing.append("%d %s without an approval row" % (count, kind))
        elif row_found[0] != count:
            missing.append("%d %s, but its approval row covers %d" % (count, kind, row_found[0]))
    return "; ".join(missing) or None


def _covered(path, name, rows, aliases=None):
    """Whether an `asm` row names function `name` (or the symbol `aliases` gives the static it is in `path`)
    and still counts what reaches it."""
    row = rows.get(("asm", (aliases or {}).get((os.path.abspath(path), name), name)))
    return row is not None and row[0] == uses(path, name)["asm"]


def _aliases(rows, index=None):
    """{(path, definition): symbol} for rows naming a static by the symbol the symbol map gives it
    (`Copy_tlbfunc` for `tlbfunc.c`'s `Copy`), a C++ member by its symbol (`definition`), and a patch function
    several patches define by its key (`kGetEntryAddress_osdsrc`). `index` is `units.scan`'s, read from the
    tree when a row needs it and it is None."""
    out = {}
    patch_functions = kpatch.functions()
    for kind, symbol in rows:
        if kind not in FUNCTION_KINDS:
            continue
        if symbol in patch_functions:
            path, name = patch_functions[symbol]
            if name != symbol:
                out[(os.path.abspath(path), name)] = symbol
            continue
        name = unitobjects.source_name(symbol)
        if name == symbol and symbol not in _bound():
            continue
        index = _index() if index is None else index
        path = index.get(symbol)
        if path is None:
            continue
        found = definition(path, symbol) or definition(path, name) or name
        if found != symbol:
            out[(os.path.abspath(path), found)] = symbol
        # a unity-built unit's statements are counted in the fragment that holds them
        for fragment in srctext.included(path):
            fragment = os.path.join(ROOT, fragment)
            found = definition(fragment, symbol) or definition(fragment, name)
            if found not in (None, symbol):
                out[(os.path.abspath(fragment), found)] = symbol
    return out


def _callers(text):
    """{definition key: name} of the definitions in a source that a row can name (`_definition_keys`): an
    inline helper is compiled into its callers."""
    return {key: name for key, name, start, _end in _definition_keys(text)
            if not _INLINE.search(text[start:text.index("{", start)])}


def approved_statements(paths, rows=None, index=None):
    """{(path, offset)} of the `asm` statements C could spell whose every function has a current row.
    A statement that reaches no function, or one function without a row, stays out. `index` as for `_aliases`."""
    rows = load() if rows is None else rows
    aliases = _aliases(rows, index)
    sources = [(path, _read(path)) for path in paths]
    approved = set()
    for path, text in sources:
        found = [start for start, _end, body in inline_asm.statements(text) if not inline_asm.is_hardware(body)]
        if not found:
            continue
        # a file-scope `__asm__` block defining a function is approved with that function's row
        blocks = {start: name for name, start, _end in asmsources.gcc_functions(text)} if "__asm__" in text else {}
        for start in [start for start in found if start in blocks]:
            found.remove(start)
            if approved_asm_function(path, blocks[start], rows):
                approved.add((path, start))
        if not found:
            continue
        # each caller's reachable text is built once and tested against every statement: a library unit has
        # thousands of callers, and rebuilding the text per statement dominated the run
        if path.endswith((".h", ".hpp")):
            header = os.path.normpath(os.path.abspath(path))
            reach = {start: [] for start in found}
            for source, source_text in sources:
                if source.endswith((".h", ".hpp")) or not in_scope(source):
                    continue
                combined, offsets, _asm_bodies, _counted = _source(source)
                at = offsets.get(header)
                if at is None:
                    continue
                for name in _callers(source_text):
                    reaching = _Reach(combined, name)
                    for start in found:
                        if _reachable_slice(combined, reaching, at + start, at + start + 3) == text[start:start + 3]:
                            reach[start].append((source, name))
            for start in found:
                if reach[start] and all(_covered(source, name, rows, aliases) for source, name in reach[start]):
                    approved.add((path, start))
            continue
        reach = {start: [] for start in found}
        for name in _callers(text):
            reaching = _Reach(text, name)
            for start in found:
                if _reachable_slice(text, reaching, start, start + 3) == text[start:start + 3]:
                    reach[start].append(name)
        for start in found:
            if reach[start] and all(_covered(path, name, rows, aliases) for name in reach[start]):
                approved.add((path, start))
    return approved


def _index():
    return units.scan(os.path.relpath(os.path.join(ROOT, "src"), os.getcwd()))


def _volatile_types(root=ROOT):
    """{type name: {the number of `volatile` keywords in a definition of it}} of the types the project's headers
    and sources define with one."""
    out = {}
    for top in ("include", "src"):
        for directory, _dirs, files in os.walk(os.path.join(root, top)):
            for name in files:
                path = os.path.join(directory, name)
                if not name.endswith((".h", ".hpp", ".inc", ".c", ".cpp")) or not in_scope(path):
                    continue
                text = _read(path)
                if "volatile" not in text:
                    continue
                for type_name, found in _member_sites(text).items():
                    out.setdefault(type_name, set()).update(map(len, found))
    return out


def stale(rows=None, index=None, declared=None):
    """["kind symbol: reason"] for rows that no longer describe their function, or, for a `local-decl` row,
    their symbol. `declared` is {symbol: local declarations outside its home}
    (tools/declarations.py `Index.local_declared`), read from the tree when it is None."""
    rows = load() if rows is None else rows
    index = _index() if index is None else index
    patch_functions = kpatch.functions()
    members, types = _members(rows), None
    out = []
    for (kind, symbol), (count, _evidence) in sorted(rows.items()):
        if kind == VOLATILE_MEMBER:
            types = _volatile_types() if types is None else types
            found = types.get(symbol)
            if not found:
                out.append("%s %s: no definition of the type has a volatile member" % (kind, symbol))
            elif found != {count}:
                out.append("%s %s: the row covers %d, the type has %s"
                           % (kind, symbol, count, " and ".join(map(str, sorted(found)))))
            continue
        if kind == LOCAL_DECL:
            if declared is None:
                import declarations                  # imports this module: not at the top
                declared = declarations.index(ROOT).local_declared
            found = declared.get(symbol, 0)
            if not found:
                out.append("%s %s: no local declaration left" % (kind, symbol))
            elif found != count:
                out.append("%s %s: the row covers %d, the source has %d" % (kind, symbol, count, found))
            continue
        if symbol in patch_functions and symbol not in index:
            path, name = patch_functions[symbol]
            found = uses(path, name, members)[kind]
            if found != count:
                out.append("%s %s: the row covers %d, the source has %d" % (kind, symbol, count, found))
            continue
        path = index.get(symbol) or index.get(unitobjects.source_owner(symbol))
        if path is None:
            out.append("%s %s: no definition in src/" % (kind, symbol))
            continue
        name = symbol if defines(path, symbol) else unitobjects.source_name(symbol)
        if not defines(path, name):
            out.append("%s %s: no definition in %s" % (kind, symbol, path))
            continue
        found = uses(path, name, members)[kind]
        if found != count:
            out.append("%s %s: the row covers %d, the source has %d" % (kind, symbol, count, found))
    return out


def patch_problems(rows=None):
    """[(key, path, reason)] for the kernel patches' functions awaiting approval (tools/kpatch.py)."""
    rows = load() if rows is None else rows
    out = []
    for key, (path, name) in sorted(kpatch.functions().items()):
        why = problem(path, name, rows, row=None if key == name else key)
        if why:
            out.append((key, os.path.relpath(path, ROOT), why))
    return out


def awaiting(index, rows=None):
    """[(name, path, reason)] of the functions in `index` awaiting approval, then the kernel patches'. An
    inline helper is not listed: it is compiled into its callers, whose rows cover it (`approved_statements`)."""
    rows = load() if rows is None else rows
    callers, by_name = {}, {}

    def listed(path):
        if path not in callers:
            callers[path] = _callers(_read(path))
            by_name[path] = {}
            for key, name in callers[path].items():
                by_name[path].setdefault(name, []).append(key)
        return callers[path]

    # what each name answers for: a static the symbol map names apart is counted under its source name, a
    # C++ member under its symbol (`definition`); an emitted copy answers through its owner, which the index
    # lists itself
    answers = {name: definition(path, name) or definition(path, unitobjects.source_name(name))
               for name, path in index.items()}
    # a member a symbol answers for is not listed again under its bare name
    claimed = {(index[name], key) for name, key in answers.items()
               if key not in (None, name) and listed(index[name]).get(key, key) != key}
    waiting = []
    for name, path in sorted(index.items()):
        key = answers[name]
        if key == name:
            # every definition of the name: a library unit defines many an `apply`
            listed(path)
            for member in by_name[path].get(name, ()):
                if member == name or (path, member) not in claimed:
                    waiting.append((name, path, problem(path, member, rows, row=name)))
        elif key is not None and key in listed(path):
            waiting.append((name, path, problem(path, key, rows, row=name)))
    # the kernel patches' functions are listed under their keys
    return [w for w in waiting if w[2]] + patch_problems(rows)


def main(argv=None):
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--list", action="store_true", help="print the functions awaiting approval")
    ap.add_argument("--stale", action="store_true", help="print rows that no longer match their function")
    a = ap.parse_args(argv)
    os.chdir(ROOT)
    index = units.scan("src")
    if a.stale:
        lines = stale(index=index)
        print("\n".join(lines) if lines else "source approvals: no stale rows")
        return 1 if lines else 0
    if a.list:
        waiting = awaiting(index)
        for name, path, why in waiting:
            print("%s\t%s\t%s" % (name, path, why))
        print("%d functions await approval" % len(waiting))
        return 0
    ap.print_help()
    return 2


if __name__ == "__main__":
    sys.exit(main())
