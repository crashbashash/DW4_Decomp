"""Explicit ownership of additional functions emitted by a compiler unit.

An owner is a normal top-level source definition. Its generated members have
stable retail addresses and explicit compiler symbols. Every emitted body must
be verified and placed; unregistered additional text is still an error.

Two further declarations extend the ownership of one compiler object without
weakening that rule (see docs/engine/emitted-functions.md):

* ``duplicates`` are compiler-emitted copies of functions that retail contains
  once, placed by another unit (a destructor or inline helper that several
  translation units instantiate; the linker keeps one copy). Each copy must match
  the retail body, but is never placed or given source ownership.
* ``exceptions`` binds the unit's exception index record and exception table to
  their retail addresses so that data is verified byte for byte.
* ``anon`` lists the retail addresses of a whole-file unit's anonymous data: the
  data the compiler names by a running number (`@183`, `table$14`), which moves
  whenever an included header declares one more thing. tools/verify.py binds each
  such datum to the address its references read in retail.
* an ``emitted`` member named ``__sinit_<file>`` is the file's static initializer, compiled
  into `.init` with its static-initializer table entry in `.ctor`; tools/verify.py compares
  both with retail and the link places them. A translation unit has at most one.
* a **data-only** row is a whole file the retail linker kept no function of, only data: it is
  keyed by the retail address of its first datum (one of its own ``data`` rows), names the
  dropped functions in ``stripped`` (an empty list when the original file has none) and its ``source``, the file's path under `src/`, since no function
  definition can locate the file.
* a whole-file row names its ``source`` too when the file writes its functions' names through macros (newlib's
  `_DEFUN (puts, ...)`, a `mALLOc` that is `_malloc_r`) or is compiled once per routine with another macro defined
  (`-DDEFINE_FREE`): the text then does not say which functions it defines.
"""
from dataclasses import dataclass
from functools import lru_cache
import json
from pathlib import Path
import re

import project

ROOT = Path(__file__).resolve().parent.parent
DEFAULT_PATH = project.table("unit-objects.json")
# MWCC's numbered labels: an anonymous datum (`@183`, a string, a switch table, a type name) or a
# function-local static and its guard (`watchNames$14`, `@GUARD@translation$16608`). The number
# counts everything the translation unit declared before it, headers included.
ANONYMOUS = re.compile(r"@\d+|\S+\$\d+")


def is_anonymous(name):
    """True for a compiler label whose number depends on the whole translation unit."""
    return bool(ANONYMOUS.fullmatch(name))


@dataclass(frozen=True)
class Group:
    owner: int
    emitted: tuple
    externals: tuple
    duplicates: tuple = ()
    exceptions: tuple = ()      # (index_address, table_address, table_size) or ()
    # Destructor bodies the compiler emits out of line although every use is inlined, and
    # that the retail linker dead-stripped (no retail function has them). tools/verify.py
    # accepts them only unreferenced, absent from retail and complete; they are never linked.
    stripped: tuple = ()
    # A stock library file: the source compiles whole, never split per function. Its `stripped`
    # names are any functions the retail linker dropped, its `data` rows are the (symbol,
    # retail address) of each named datum it defines or references, and `anon` the retail
    # addresses of its anonymous data (docs/engine/emitted-functions.md).
    whole_file: bool = False
    data: tuple = ()
    # The owner's compiler symbol when it differs from symbols.txt: a C++ whole-file unit's names
    # are mangled, while the symbol map keeps the plain name that its source and callers use.
    symbol: str = ""
    anon: tuple = ()
    # The unit's file, its path under `src/`, where no function definition locates it: a data-only unit, or a
    # stock file that writes its functions' names through macros.
    source: str = ""

    @property
    def data_only(self):
        """A whole file whose functions the retail linker all dropped while it kept data: the row is
        keyed by the retail address of its first datum, not by a function."""
        return self.whole_file and any(address == self.owner for _, address in self.data)

    @property
    def addresses(self):
        return (self.owner,) + tuple(address for _, address in self.emitted)

    @property
    def members(self):
        """Every function body of the compiler object, placed or verify-only."""
        bodies = tuple(address for _, address in self.emitted + self.duplicates)
        return bodies if self.data_only else (self.owner,) + bodies


def resolve_path(path):
    path = Path(path)
    return path if path.is_absolute() else ROOT / path


def address(value):
    result = int(value, 0)
    if result <= 0 or result > 0xffffffff or result % 4:
        raise ValueError("expected an aligned, nonzero function address")
    return result


@lru_cache(maxsize=8)
def load(path=None):
    path = resolve_path(path or DEFAULT_PATH)
    if not path.exists():
        return ()
    def unique(pairs):
        result = {}
        for key, value in pairs:
            if key in result:
                raise ValueError("duplicate unit-object key")
            result[key] = value
        return result
    data = json.loads(path.read_text(), object_pairs_hook=unique)
    if not isinstance(data, dict):
        raise ValueError("unit objects must be an object keyed by owner address")
    groups, owned = [], {}      # owned: {address: label} of the functions the rows so far place
    for key, row in data.items():
        if (not isinstance(row, dict)
                or set(row) - {"emitted", "externals", "duplicates", "exceptions", "stripped",
                               "whole_file", "data", "anon", "symbol", "source"}
                or not isinstance(row.get("whole_file", False), bool)
                or not isinstance(row.get("data", {}), dict)
                or not isinstance(row.get("anon", []), list)
                or (("data" in row or "anon" in row) and not row.get("whole_file"))
                or not isinstance(row.get("stripped", []), list)
                or not isinstance(row.get("emitted", {}), dict)
                or not isinstance(row.get("duplicates", {}), dict)
                or not isinstance(row.get("externals", {}), dict)
                # A row must bind something the linker saw: an emitted or duplicate body, or
                # (a unit whose RAII helpers are out of line in retail) externals together
                # with the exception record whose table names them.
                or not (row.get("whole_file") or row.get("emitted") or row.get("duplicates") or row.get("stripped")
                        or (row.get("externals") and "exceptions" in row))):
            raise ValueError("unit object requires emitted or duplicate symbols, or externals with an "
                             "exception record, and optional externals")
        owner = address(key)
        emitted = tuple((symbol, address(value)) for symbol, value in row.get("emitted", {}).items())
        duplicates = tuple((symbol, address(value)) for symbol, value in row.get("duplicates", {}).items())
        externals = tuple((symbol, address(value)) for symbol, value in row.get("externals", {}).items())
        whole_file = row.get("whole_file", False)
        # a datum has no alignment rule: a string can start on any byte
        data = tuple((symbol, int(value, 0)) for symbol, value in row.get("data", {}).items())
        if any(not symbol or any(c.isspace() for c in symbol)
               for symbol, _ in emitted + duplicates + externals + data):
            raise ValueError("invalid compiler symbol")
        if sum(symbol.startswith("__sinit_") for symbol, _ in emitted) > 1:
            raise ValueError("a translation unit has one static initializer: a row places at most one "
                             "__sinit_ member, and a range retail serves with two is two files")
        numbered = [symbol for symbol, _ in data if is_anonymous(symbol)]
        if numbered:
            raise ValueError(f"data row {numbered[0]} is a numbered compiler label: list its retail "
                             "address under anon")
        if not all(isinstance(value, str) for value in row.get("anon", [])):
            raise ValueError("anon lists retail addresses")
        anon = tuple(int(value, 0) for value in row.get("anon", []))
        if (any(not 0 < value <= 0xffffffff for value in anon) or len(set(anon)) != len(anon)
                or list(anon) != sorted(anon)):
            raise ValueError("anon lists distinct retail addresses in ascending order")
        exceptions = ()
        if "exceptions" in row:
            record = row["exceptions"]
            if (not isinstance(record, dict) or set(record) != {"index", "table", "table_size"}
                    or not all(isinstance(value, str) for value in record.values())):
                raise ValueError("exceptions require index, table and table_size")
            size = int(record["table_size"], 0)
            if size <= 0 or size % 4:
                raise ValueError("exception table size must be a positive word multiple")
            exceptions = (address(record["index"]), address(record["table"]), size)
        stripped = tuple(row.get("stripped", []))
        if any(not isinstance(symbol, str) or not (whole_file or symbol.startswith("__dt__"))
               or any(c.isspace() for c in symbol) for symbol in stripped):
            raise ValueError("a stripped symbol must be a compiler destructor name (__dt__...)")
        group = Group(owner, emitted, externals, duplicates, exceptions, stripped, whole_file, data,
                      row.get("symbol", ""), anon, row.get("source", ""))
        source = row.get("source")
        if source is not None and (not row.get("whole_file") or not isinstance(source, str)
                                   or Path(source).is_absolute() or ".." in Path(source).parts
                                   or Path(source).suffix not in (".c", ".cpp", ".S", ".tsv")):
            raise ValueError(f"row {key}: source is a whole file's path under src/, a .c, .cpp or .S file or the .tsv "
                             "list of its VU programs")
        if group.data_only:
            if set(row) - {"whole_file", "data", "anon", "stripped", "externals", "source"}:
                raise ValueError(f"data-only row {key} places no function: it takes no emitted, duplicates, "
                                 "exceptions or symbol")
            if "stripped" not in row:
                raise ValueError(f"data-only row {key} names the functions the retail linker dropped in stripped, "
                                 "an empty list when the original file has none")
            if source is None:
                raise ValueError(f"data-only row {key} needs its .c, .cpp or .S source, or the .tsv list of "
                                 "its VU programs, a path under src/")
        # each body, labelled by its row and field: a function placed twice, or given two bodies by one row,
        # names every body that claims it (a C definition left beside the member it became is the usual one)
        # (a data-only row's key is its first datum, and it takes no emitted or duplicate body)
        labelled = [(owner, f"{row.get('symbol') or 'the owner'} (row {key})")] + [
            (address, f"{symbol} (row {key} {field})") for field, pairs in
            (("emitted", emitted), ("duplicates", duplicates)) for symbol, address in pairs]
        bodies = {}
        for at, label in labelled:
            bodies.setdefault(at, []).append(label)
        clash = next(((at, labels) for at, labels in bodies.items() if len(labels) > 1), None) or next(
            ((at, [owned[at]] + bodies[at]) for at in group.addresses if at in owned), None)
        if clash:
            raise ValueError("function 0x%08x belongs to multiple compiler bodies: %s"
                             % (clash[0], ", ".join(clash[1])))
        names = [symbol for symbol, _ in emitted + duplicates + externals + data] + list(stripped)
        if len(set(names)) != len(names):
            raise ValueError("compiler symbol is declared twice in one unit: row %s, %s"
                             % (key, ", ".join(sorted({n for n in names if names.count(n) > 1}))))
        owned.update((at, bodies[at][0]) for at in group.addresses)
        groups.append(group)
    return tuple(groups)


def group_for(va, path=None):
    groups = load(path)
    held = _ADDRESS_INDEX.get(id(groups))
    if held is None or held[0] is not groups:
        index = {}
        for group in groups:
            for address in group.addresses:
                index.setdefault(address, group)
        held = _ADDRESS_INDEX[id(groups)] = (groups, index)
    return held[1].get(va)


# {id(groups): (groups, {address: the first group placing it})} for each table `load` returned:
# `group_for` is asked once per function. Keyed by the loaded tuple, so clearing `load`'s cache
# (the tests do) reads the new table.
_ADDRESS_INDEX = {}


@lru_cache(maxsize=8)
def names(symbols=project.table("symbols.txt")):
    by_name, by_va = {}, {}
    for line in resolve_path(symbols).read_text().splitlines():
        if not line.strip() or line.startswith("#"):
            continue
        va, size, name = line.split()[:3]
        va, size = int(va, 16), int(size, 16)
        by_name[name] = (va, size)
        by_va[va] = (name, size)
    return by_name, by_va


def source_owner(name, symbols=project.table("symbols.txt"), path=None):
    by_name, by_va = names(str(symbols))
    if name not in by_name:
        return name
    group = group_for(by_name[name][0], path)
    return by_va[group.owner][0] if group else name


def source_name(name, symbols=project.table("symbols.txt"), path=None):
    """The name a whole-file source defines function `name` under: the row's `symbol` for its owner, the
    `emitted` key holding its address for a member (a static the symbol map names apart, `Copy` for
    `Copy_tlbfunc`), else `name`."""
    by_name, _ = names(str(symbols))
    if name not in by_name:
        return name
    va = by_name[name][0]
    group = group_for(va, path)
    if not group or not group.whole_file:
        return name
    if va == group.owner:
        return group.symbol or name
    return next((symbol for symbol, address in group.emitted if address == va), name)


def is_whole_file(name, symbols=project.table("symbols.txt"), path=None):
    by_name, _ = names(str(symbols))
    group = group_for(by_name[name][0], path) if name in by_name else None
    return bool(group and group.whole_file)


def defined_name(name, symbols=project.table("symbols.txt"), path=None):
    """The unqualified name a source defines `name` by: the member's when its row's `symbol` is a mangled one."""
    by_name, _ = names(str(symbols))
    group = group_for(by_name[name][0], path) if name in by_name else None
    member = _MANGLED_NAME.match(group.symbol) if group and group.symbol else None
    return member.group(1) if member else name


def is_shared_static(name, symbols=project.table("symbols.txt"), path=None):
    """True when several sources may define `name`: retail has no such symbol, or a whole-file
    row owns it and places it in one of them."""
    by_name, _ = names(str(symbols))
    return name not in by_name or is_whole_file(name, symbols, path)


_MANGLED_NAME = re.compile(r"(__ct|__dt|[A-Za-z][A-Za-z0-9_]*?)__(?=Q\d|\d)")


def _member_scope(symbol):
    """(name, (class or namespace, ...)) of MWCC's mangled name of a function in a scope, else None. A template
    class is spelled without its arguments, as its members' one definition is found."""
    m = _MANGLED_NAME.match(symbol or "")
    if not m:
        return None
    at, count, scope = m.end(), 1, []
    if symbol[at] == "Q":
        count, at = int(symbol[at + 1]), at + 2
    for _ in range(count):
        length = re.match(r"\d+", symbol[at:])
        if not length:
            return None
        at += length.end()
        part = symbol[at:at + int(length.group())]
        at += int(length.group())
        if len(part) != int(length.group()) or not re.fullmatch(r"[A-Za-z_]\w*(?:<.*>)?", part):
            return None
        scope.append(part.partition("<")[0])
    return m.group(1), tuple(scope)


def special_member(symbol):
    """`Class::Class` / `Class::~Class` for MWCC's mangled constructor or destructor name, else None:
    the name tools/units.py gives such a definition, since it has no plain name of its own."""
    found = _member_scope(symbol)
    if not found or found[0] not in ("__ct", "__dt"):
        return None
    return "%s::%s%s" % (found[1][-1], "~" if found[0] == "__dt" else "", found[1][-1])


def member_name(symbol):
    """`Class::method` for MWCC's mangled name of an ordinary member function, else None: the key
    tools/units.py also files a member definition under, since every class defining a method of that
    name shares its bare one."""
    found = _member_scope(symbol)
    if not found or found[0] in ("__ct", "__dt"):
        return None
    return "%s::%s" % (found[1][-1], found[0])


def _namespace_function(symbol):
    """The bare name of a function of `Gap` or `Gap::<library>`, else None: its mangled name does not tell a library
    from a class of `Gap`, so its caller asks for the member first."""
    found = _member_scope(symbol)
    return found[0] if found and found[1][0] == "Gap" and len(found[1]) <= 2 else None


def data_only_units(path=None):
    """The data-only rows: files the retail linker kept data of and no function. No function
    definition reaches them, so the tools verify and link them from the row's `source`."""
    return tuple(group for group in load(path) if group.data_only)


def augment_sources(index, symbols=project.table("symbols.txt"), path=None, overridable=frozenset()):
    """Add the functions unit rows emit to `index`. A name in `overridable` (only `static` overloads define it,
    such as a C++ forwarder kept beside a member that took the retail name) goes to the emitting unit."""
    _, by_va = names(str(symbols))
    for group in load(path):
        if group.data_only:
            continue        # no function of its file is in the index
        owner = by_va[group.owner][0]
        if owner not in index:
            # a C++ owner written as a constructor or destructor is defined under that name, and the
            # row's `symbol` (its mangled name) says which
            special = special_member(group.symbol)
            # a whole file whose owner is a `static` other files define too (`setup`) is the file
            # defining its members
            places = ({index[special]} if special in index else set()) if special is not None else (
                {index[symbol] for symbol, _ in group.emitted if symbol in index} if group.whole_file else set())
            if not places:
                # an ordinary member owner of a file of members alone, under its `Class::method` key, or a
                # function of a namespace, under its own name
                key = next((key for key in (member_name(group.symbol), _namespace_function(group.symbol))
                            if key in index), None)
                places = {index[key]} if key else set()
            if len(places) != 1:
                continue
            index[owner] = places.pop()
        for _, va in group.emitted:
            name = by_va[va][0]
            if index.get(name, index[owner]) != index[owner] and name not in overridable:
                raise ValueError(f"{name} has both an explicit and emitted definition")
            index[name] = index[owner]
    return index
