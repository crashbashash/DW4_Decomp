"""gamelink.py — link the game the ordinary way: whole files, in their order, with no address of a function or a variable.

`make link` (tools/linkgen.py) proves the source: it puts each function and variable at the address the original has.
This link is for changing the game (`make mod`, tools/modbuild.py): everything stands where the previous thing ends, so
a function may grow and new ones may be added. It follows the original's Metrowerks linker:

  * the files stand in the order of config/<GAMEID>/link-order.tsv, and each file's sections in the object's order;
    the sections of the program and their alignments are in config/<GAMEID>/game.ld;
  * of a function several files contain, the first file's copy stays; what nothing reaches from the start-up code is
    left out, but the functions of Sony's compiler always stay;
  * the records that say what to do with an exception are sorted by the address of their function;
  * equal float and double constants share one place, in the order in which the linker met them.

This program chooses the sections and writes the constants; GNU ld places everything and fills in the addresses.
Where the original's order cannot be had from the source, config/<GAMEID>/link-exceptions.tsv says so, by name:
with it, unchanged source gives the original's bytes. tools/modbuild.py is the program to run.
"""
import bisect
import difflib
import os
import re
import struct
import subprocess
from collections import defaultdict

import demangle
import unitobjects

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
R_32, R_26, R_HI16, R_LO16, R_GPREL16, R_LITERAL = 2, 4, 5, 6, 7, 8
LOCAL, GLOBAL, WEAK, MW_INLINE = 0, 1, 2, 13    # 13: Metrowerks' binding of a function several files may contain
PROGBITS, SYMTAB, STRTAB, NOBITS, REL = 1, 2, 3, 8, 9
ALLOC, EXEC, WRITE = 2, 4, 1
UNDEFINED, COMMON = 0, 0xFFF2
# every kind of section the program has, with the least alignment the original's linker script gave its parts
LEAST_ALIGNMENT = {".text": 1, ".vutext": 1, ".data": 8, ".rodata": 8, ".init": 1, ".ctor": 4, ".vtables": 8,
                   ".exception": 4, ".exceptix": 4, ".literals": 4, ".sdata": 4, ".sbss": 4, ".bss": 8, ".common": 4}
LITERAL_WIDTH = {".lit4": 4, ".lit8": 8}
LITERALS = "__literals"


class LinkError(Exception):
    """What keeps the program from being linked, one sentence per line."""


def spoken(name):
    """A compiler's name as a person writes it."""
    found = demangle.demangle(name)
    return found.signature if found and found.special != "rtti" else name


class Section:
    __slots__ = ("unit", "index", "kind", "type", "flags", "align", "size", "data", "relocations", "label")

    def __repr__(self):
        return "%s:%s" % (self.unit.name, self.label)


class Symbol:
    __slots__ = ("name", "value", "size", "type", "binding", "home")


class Unit:
    """One compiled file: its sections, its symbols, and for each function its exception record."""

    def __init__(self, name, path, library=False, vector_unit=False):
        """`library`: a definition of the game's own replaces one here. `vector_unit`: its data are programs."""
        self.name, self.library = name, library
        with open(path, "rb") as fh:
            data = fh.read()
        offset, = struct.unpack_from("<I", data, 0x20)
        count, names = struct.unpack_from("<HH", data, 0x30)
        headers = [struct.unpack_from("<10I", data, offset + 40 * i) for i in range(count)]

        def text(table, at):
            start = headers[table][4] + at
            return data[start:data.index(b"\0", start)].decode("latin1")

        self.sections, self.symbols, self.metrowerks = [], [], False
        for index, header in enumerate(headers):
            section = Section()
            section.unit, section.index, section.label = self, index, None
            section.kind = text(names, header[0]) if index else ""
            if vector_unit and section.kind == ".data":
                section.kind = ".vutext"
            section.type, section.flags, section.size, section.align = header[1], header[2], header[5], header[8] or 1
            section.data = b"" if header[1] == NOBITS else data[header[4]:header[4] + header[5]]
            section.relocations = []
            self.sections.append(section)
            self.metrowerks |= section.kind == ".mwcats" or (section.kind == ".comment" and b"MW MIPS" in section.data)
        for header in headers:
            if header[1] == REL:
                self.sections[header[7]].relocations += [
                    (at, info & 0xFF, info >> 8)
                    for at, info in struct.iter_unpack("<II", data[header[4]:header[4] + header[5]])]
            if header[1] != SYMTAB:
                continue
            for at in range(header[4], header[4] + header[5], 16):
                symbol = Symbol()
                name, symbol.value, symbol.size, info, _other, home = struct.unpack_from("<IIIBBH", data, at)
                # Metrowerks pads the name of a file's initialiser with blanks and leftover bytes
                symbol.name = text(header[6], name).partition(" ")[0]
                symbol.type, symbol.binding = info & 15, info >> 4
                symbol.home = self.sections[home] if 0 < home < 0xFF00 else None
                self.symbols.append(symbol)
                if home == COMMON:
                    symbol.home, symbol.value = self._common(symbol), 0
        self.records = {}
        for section in self.sections:
            if section.kind == ".exceptix" and section.relocations:
                self.records[self.symbols[section.relocations[0][2]].home] = section
        self._name_sections()

    def _common(self, symbol):
        """A section for a variable the compiler left to the linker (`int errno;`): it goes behind all others."""
        section = Section()
        section.unit, section.index, section.label, section.kind = self, len(self.sections), None, ".common"
        section.type, section.flags, section.size, section.align = NOBITS, ALLOC | WRITE, symbol.size, symbol.value
        section.data, section.relocations = b"", []
        self.sections.append(section)
        return section

    def _name_sections(self):
        """Label each section by what it holds. A text or table without a name of its own is called after the first
        thing that uses it: `<user>~<number>`."""
        named = []
        for symbol in self.symbols:
            section = symbol.home
            if section is not None and section.label is None and symbol.type != 3 and symbol.name:
                if not unitobjects.is_anonymous(symbol.name):
                    section.label = symbol.name
                    named.append(section)
        named.sort(key=lambda s: s.index)
        for section in named:                       # grows while it is read
            number = 0
            for _at, _type, symbol in section.relocations:
                target = self.symbols[symbol].home
                if target is not None and target.label is None:
                    target.label = "%s~%d" % (section.label, number)
                    number += 1
                    named.append(target)
        for section in self.sections:
            if section.label is None:
                section.label = "%s#%d" % (section.kind, section.index)


class Program:
    """The files of the program, in the order of the link, and what stays of them."""

    def __init__(self, units, exceptions=()):
        self.units, self.exceptions = units, exceptions
        self.renamed = {row[1]: row[2] for row in exceptions if row[0] == "name"}
        self.definitions, self.clashes, self.missing = {}, [], defaultdict(set)
        self.same, self.alignments, self.spaces = {}, {}, {}
        for unit in units:
            for symbol in unit.symbols:
                if symbol.binding == LOCAL or symbol.home is None or not symbol.name:
                    continue
                held = self.definitions.get(symbol.name)
                if held is None or self._rank(symbol) < self._rank(held):
                    self.definitions[symbol.name] = symbol
                    held, symbol = symbol, held
                if held is not None and symbol is not None and self._rank(symbol) == self._rank(held) == 0:
                    self.clashes.append((symbol.name, held.home.unit, symbol.home.unit))

    @staticmethod
    def _rank(symbol):
        """A real definition goes before a copy, and one of the game before one of a library."""
        return 2 if symbol.binding in (WEAK, MW_INLINE) else 1 if symbol.home.unit.library else 0

    def target(self, unit, index):
        """The symbol a relocation's symbol means, or None when no file defines it."""
        symbol = unit.symbols[index]
        if symbol.home is None or symbol.binding != LOCAL:
            found = self.definitions.get(symbol.name)
            if found is None and symbol.name in self.renamed:
                found = self.definitions.get(self.renamed[symbol.name]) or self._private(self.renamed[symbol.name])
            if found is None:
                self.missing[symbol.name].add(unit)
            return found
        return symbol

    def _private(self, name):
        """A symbol for `<file>:<label>`, a section only its own file can name."""
        section = self.by_label.get(tuple(name.split(":", 1)))
        if section is None:
            return None
        symbol = Symbol()
        symbol.name, symbol.value, symbol.size, symbol.type = "", 0, section.size, 0
        symbol.binding, symbol.home = LOCAL, section
        self.shared.setdefault(section, "__shared_%d" % len(self.shared))
        self.definitions[name] = symbol
        return symbol

    def home(self, symbol):
        """The section that holds `symbol` in the program."""
        return self.same.get(symbol.home, symbol.home)

    def global_name(self, symbol):
        """The name another file reaches `symbol` by."""
        return self.shared.get(self.home(symbol)) or symbol.name

    def reach(self, script_symbols):
        """Find the sections that stay: `self.kept`, and `self.literal_uses`, the uses of float and double constants
        in the order the original's linker met them: from the start-up code, each thing before the next one it uses."""
        start = self.definitions.get("_start")
        if start is None:
            raise LinkError("no file defines _start, the point where the program begins")
        self.by_label = {(s.unit.name, s.label): s for u in self.units for s in u.sections}
        for row in self.exceptions:
            if row[0] == "same":
                pair = [self.by_label.get(tuple(name.split(":", 1))) for name in row[1:3]]
                if None not in pair:
                    self.same[pair[0]] = pair[1]
            elif row[0] in ("align", "space"):
                section = self.by_label.get(tuple(row[1].split(":", 1)))
                if section is not None:
                    (self.alignments if row[0] == "align" else self.spaces)[section] = int(row[2])
        # {section: the name other files say for it} where they use one that is private to its file
        self.shared = {section: "__shared_%d" % i for i, section in enumerate(dict.fromkeys(self.same.values()))}
        roots = [start.home]
        roots += [s for u in self.units for s in u.sections if s.kind == ".ctor"]
        roots += [s for u in self.units if not u.metrowerks for s in u.sections if s.flags & EXEC and s.size]
        self.kept, self.literal_uses = set(), []
        for root in roots:
            if root in self.kept:
                continue
            self.kept.add(root)
            stack = [(root, iter(root.relocations + [None]))]
            while stack:
                section, uses = stack[-1]
                use = next(uses, 0)
                if use == 0:
                    stack.pop()
                    continue
                if use is None:                     # last of all the section's exception record
                    target = section.unit.records.get(section)
                else:
                    at, kind, index = use
                    if kind == R_LITERAL:
                        self.literal_uses.append((section, at, section.unit.symbols[index]))
                        continue
                    symbol = self.target(section.unit, index)
                    target = self.home(symbol) if symbol else None
                if target is not None and target not in self.kept:
                    self.kept.add(target)
                    stack.append((target, iter(target.relocations + [None])))
        missing = {name: units for name, units in self.missing.items() if name not in script_symbols}
        self.kept = {s for s in self.kept if s.size and s.kind not in LITERAL_WIDTH}
        if missing:
            raise LinkError("\n".join("%s is used in %s, but no file defines it%s" % (
                spoken(name), ", ".join(sorted(u.name for u in units)[:4]),
                " (%s)" % name if spoken(name) != name else "") for name, units in sorted(missing.items())))
        unknown = sorted({s.kind for s in self.kept} - set(LEAST_ALIGNMENT))
        if unknown:
            raise LinkError("config/<GAMEID>/game.ld has no place for the section %s" % ", ".join(unknown))

    def alignment(self, section):
        return self.alignments.get(section) or max(section.align, LEAST_ALIGNMENT[section.kind])

    def order(self):
        """{kind: [sections]}: the kept sections as they follow each other in the program."""
        out = {kind: [] for kind in LEAST_ALIGNMENT}
        for unit in self.units:
            for section in unit.sections:
                if section in self.kept and section.kind != ".exceptix":
                    out[section.kind].append(section)
        self.unused = []
        for kind, moves in self._moves().items():
            out[kind] = moved(out[kind], moves)
        # the exception index: in the order of the functions, whose addresses it is searched by
        out[".exceptix"] = [s.unit.records[s] for kind in (".text", ".init") for s in out[kind] if s in s.unit.records]
        return out

    def _moves(self):
        by_label = {(s.kind, s.unit.name, s.label): s for s in self.kept}
        moves = defaultdict(list)
        for row in self.exceptions:
            if row[0] == "move":
                kind = row[1]
                section, behind = [None if name == "-" else by_label.get((kind,) + tuple(name.split(":", 1)))
                                   for name in row[2:4]]
                if section is None or (behind is None and row[3] != "-"):
                    self.unused.append(row)
                else:
                    moves[kind].append((section, behind))
        return moves

    def constants(self):
        """[(width, [the constants], {(section, offset) of a use: its constant's number})], doubles before floats.

        As the original's linker: it looked each constant up in a table with 256 places, by the sum of its bytes, where
        a new one takes the place of an old one. So a constant can be there twice, and the very first one is never
        found again."""
        out = []
        for width in (8, 4):
            found, entries, places = {}, [], {}
            for section, at, symbol in self.literal_uses:
                if LITERAL_WIDTH[symbol.home.kind] != width:
                    continue
                start = symbol.value + (struct.unpack_from("<I", section.data, at)[0] & 0xFFFF)
                value = symbol.home.data[start:start + width]
                slot = sum(value) & 0xFF
                entry = found.get(slot)
                if not entry or entries[entry] != value:
                    entry = found[slot] = len(entries)
                    entries.append(value)
                places[section, at] = entry
            out.append((width, entries, places))
        return out

    def literals(self):
        """The constants the code reads from memory: (their bytes, {(section, offset): place})."""
        pool, places = b"", {}
        earlier = [row[1:3] for row in self.exceptions if row[0] == "literal"]
        for width, entries, uses in self.constants():
            names = [literal_name(entries, i) for i in range(len(entries))]
            order = list(names)
            for name, before in earlier:
                if name in order and before in order:
                    order.remove(name)
                    order.insert(order.index(before), name)
            for use, entry in uses.items():
                places[use] = len(pool) + width * order.index(names[entry])
            pool += b"".join(entries[names.index(name)] for name in order)
        return pool, places


def literal_name(entries, i):
    """`<bytes>`, or `<bytes>.<which>` for a constant that is there more than once."""
    which = entries[:i].count(entries[i])
    return entries[i].hex() + (".%d" % which if which else "")


def moved(sections, moves):
    """`sections` with each (section, the one it goes behind or None for the front) of `moves` carried out in turn."""
    if not moves:
        return sections
    following, first = {}, None                     # a linked list, so that a move costs the same everywhere
    previous = {}
    for section in sections:
        following[previous.get(None)] = section
        previous[section], previous[None] = previous.get(None), section
    following[previous.pop(None)] = None
    for section, behind in moves:
        if section is behind or following.get(behind) is section:
            continue
        before, after = previous[section], following[section]
        following[before] = after
        if after is not None:
            previous[after] = before
        after = following[behind]
        following[behind], previous[section], following[section] = section, behind, after
        if after is not None:
            previous[after] = section
    out, section = [], following[first]
    while section is not None:
        out.append(section)
        section = following[section]
    return out


def runs(kind, sections, spaces):
    """The lines of the linker script that name `sections` in this order, with `spaces`, {section: bytes in front}. A
    file whose sections stand together in the object's order is named whole."""
    held = defaultdict(list)
    for section in sections:
        held[section.unit].append(section)
    whole = {unit for unit, own in held.items()
             if own == sorted(own, key=lambda s: s.index) and not any(s in spaces for s in own)}
    groups = []
    for section in sections:
        if not groups or groups[-1][0] is not section.unit:
            groups.append((section.unit, []))
        groups[-1][1].append(section)
    count = defaultdict(int)
    for unit, _own in groups:
        count[unit] += 1
    for unit, own in groups:
        name = object_name(unit)
        if unit in whole and count[unit] == 1:
            yield '"%s"(%s.*)' % (name, kind)
        else:
            for section in own:
                if section in spaces:
                    yield ". = . + %d;" % spaces[section]
                yield '"%s"(%s)' % (name, section_name(section))


def section_name(section):
    return "%s.%d" % (section.kind, section.index)


def object_name(unit):
    return unit.name + ".o"


def write_object(path, unit, program, literal_places):
    """The kept sections of `unit` as an object for GNU ld: every relocation names what it means in the program, a
    constant's use reads the pool, and each section has a name of its own (`.text.12`)."""
    kept = [s for s in unit.sections if s in program.kept and s.kind != ".literals"]
    index = {section: i + 1 for i, section in enumerate(kept)}
    names, strings = {"": 0}, bytearray(1)

    def string(name):
        if name not in names:
            names[name] = len(strings)
            strings.extend(name.encode("latin1") + b"\0")
        return names[name]

    local, outer, places = [], [], {}
    for symbol in unit.symbols:
        if symbol.home in index and symbol.type != 3 and symbol.name:
            chosen = symbol.binding != LOCAL and program.definitions.get(symbol.name) is symbol
            (outer if chosen else local).append(
                (string(symbol.name), symbol.value, symbol.size, (GLOBAL if chosen else LOCAL) << 4 | symbol.type,
                 index[symbol.home]))
            places[symbol] = (chosen, len(outer if chosen else local) - 1)
    for section in kept:
        if section in program.shared:
            outer.append((string(program.shared[section]), 0, 0, GLOBAL << 4, index[section]))
    absent, relocations = {}, {}
    for section in kept:
        data, rows = None, []
        for at, kind, number in section.relocations:
            if kind == R_LITERAL:
                data = data or bytearray(section.data)
                word, = struct.unpack_from("<I", data, at)
                struct.pack_into("<I", data, at, word & ~0xFFFF | literal_places[section, at])
                rows.append((at, R_GPREL16, ("absent", LITERALS)))
                continue
            symbol = program.target(unit, number)
            if symbol is None:                      # the linker script's
                rows.append((at, kind, ("absent", unit.symbols[number].name)))
            elif program.home(symbol) in index:
                if symbol not in places:            # a section's own symbol, or one of a section left out for its double
                    local.append((0, symbol.value, 0, 0, index[program.home(symbol)]))
                    places[symbol] = (False, len(local) - 1)
                rows.append((at, kind, symbol))
            else:
                rows.append((at, kind, ("absent", program.global_name(symbol))))
        relocations[section] = rows
        if data is not None:
            section.data = bytes(data)
    for rows in relocations.values():
        for _at, _kind, target in rows:
            if isinstance(target, tuple) and target[1] not in absent:
                absent[target[1]] = len(absent)
    symbols = b"".join([struct.pack("<IIIBBH", 0, 0, 0, 0, 0, 0)]
                       + [struct.pack("<IIIBBH", n, v, z, info, 0, home) for n, v, z, info, home in local + outer]
                       + [struct.pack("<IIIBBH", string(name), 0, 0, GLOBAL << 4, 0, 0) for name in absent])

    def number(target):
        if isinstance(target, tuple):
            return 1 + len(local) + len(outer) + absent[target[1]]
        chosen, at = places[target]
        return 1 + (len(local) if chosen else 0) + at

    body, headers = bytearray(52), [(0,) * 10]
    section_names, held = {}, bytearray(1)

    def held_name(name):
        if name not in section_names:
            section_names[name] = len(held)
            held.extend(name.encode() + b"\0")
        return section_names[name]

    def add(name, kind, flags, data, size, link, info, align, entry):
        body.extend(bytes(-len(body) % 16))
        headers.append((held_name(name), kind, flags, 0, len(body), size, link, info, align, entry))
        body.extend(data)

    for section in kept:
        add(section_name(section), section.type if section.type == NOBITS else PROGBITS,
            section.flags & (ALLOC | EXEC | WRITE), section.data, section.size, 0, 0,
            program.alignment(section), 0)
    table = 1 + len(kept) + sum(1 for rows in relocations.values() if rows)
    for section in kept:
        rows = relocations[section]
        if rows:
            data = b"".join(struct.pack("<II", at, number(target) << 8 | kind) for at, kind, target in rows)
            add(".rel" + section_name(section), REL, 0, data, len(data), table, index[section], 4, 8)
    add(".symtab", SYMTAB, 0, symbols, len(symbols), table + 1, 1 + len(local), 4, 16)
    add(".strtab", STRTAB, 0, strings, len(strings), 0, 0, 1, 0)
    held_name(".shstrtab")
    add(".shstrtab", STRTAB, 0, held, len(held), 0, 0, 1, 0)
    body.extend(bytes(-len(body) % 4))
    offset = len(body)
    for header in headers:
        body.extend(struct.pack("<10I", *header))
    body[:52] = (b"\x7fELF\1\1\1" + bytes(9) + struct.pack(
        "<HHIIIIIHHHHHH", 1, 8, 1, 0, 0, offset, 0x20924000, 52, 0, 0, 40, len(headers), len(headers) - 1))
    os.makedirs(os.path.dirname(path), exist_ok=True)
    with open(path, "wb") as fh:
        fh.write(body)


def steady(values):
    """The indices of a longest rising run of `values`: what has not moved."""
    tails, ends, before = [], [], []
    for i, value in enumerate(values):
        at = bisect.bisect_left(tails, value)
        tails[at:at + 1], ends[at:at + 1] = [value], [i]
        before.append(ends[at - 1] if at else None)
    kept, i = set(), ends[-1] if ends else None
    while i is not None:
        kept.add(i)
        i = before[i]
    return kept


def misplaced(sections, at):
    """(section, the one before it in the original, the one after it) of each of `sections`, in the original's order, that
    does not stand among the others as there. `at`: the original's {section: address}; one it lacks is passed over."""
    known = [s for s in sections if s in at]
    still = steady([at[s] for s in known])
    moving = {s for i, s in enumerate(known) if i not in still}
    known.sort(key=at.get)
    for before, section, after in zip([None] + known, known, known[1:] + [None]):
        if section in moving:
            yield section, before, after


def measure(units, written, script_symbols, other_copy, places, constant_at):
    """The rows of link-exceptions.tsv that give the original's order. `written` are the rows a person wrote,
    `other_copy(section)` the copy of a function that the original has instead of the first file's, or None,
    `places(program)` the original's {section: address}, `constant_at(address)` where the instruction at an address of
    the original reads its constant."""
    program, rows = Program(units, written), list(written)
    program.reach(script_symbols)
    for unit in units:
        for section in unit.sections:
            copy = other_copy(section) if section in program.kept else None
            if copy:
                rows.append(["same", repr(section), repr(copy)])
    program = Program(units, rows)
    program.reach(script_symbols)
    at, first = places(program), {}
    for section in [s for u in units for s in u.sections if s in at]:
        held = first.setdefault(at[section], section)
        if held is not section and held.kind == section.kind and section.kind != ".exceptix":
            rows.append(["same", repr(section), repr(held)])
    program = Program(units, rows)
    program.reach(script_symbols)
    at = places(program)
    for kind, sections in program.order().items():
        if kind == ".exceptix":
            continue
        for section, behind, _after in misplaced(sections, at):
            rows.append(["move", kind, repr(section), repr(behind) if behind else "-"])
    program = Program(units, rows)
    program.reach(script_symbols)
    for kind, sections in program.order().items():
        for last, section in zip(sections, sections[1:]):
            if last not in at or section not in at or kind == ".exceptix":
                continue
            end, align = at[last] + last.size, program.alignment(section)
            if at[section] < -(-end // align) * align:
                rows.append(["align", repr(section), str(at[section] & -at[section] if at[section] % align else align)])
            elif at[section] > -(-end // align) * align:
                rows.append(["space", repr(section), str(at[section] - -(-end // align) * align)])
    for _width, entries, uses in program.constants():
        address = {}
        for (section, offset), entry in uses.items():
            if section in at:
                address[entry] = constant_at(at[section] + offset)
        still = steady([address[i] for i in range(len(entries))])
        behind = None
        for entry in sorted(address, key=address.get, reverse=True):
            if entry not in still:
                rows.append(["literal", literal_name(entries, entry), behind])
            behind = literal_name(entries, entry)
    return rows


def script_names(script):
    """The names the linker script gives to places."""
    with open(script) as fh:
        return set(re.findall(r"^\s*(?:\.\w+ : \S+ { )?(\w+)\s*=", fh.read(), re.M)) | {LITERALS}


def link(units, exceptions, script, folder, elf):
    """Link `units` into `elf` with the linker script `script`; the objects and lists it reads go to `folder`."""
    program = Program(units, exceptions)
    program.reach(script_names(script))
    order = program.order()
    pool, places = program.literals()
    for unit in units:
        write_object(os.path.join(folder, object_name(unit)), unit, program, places)
    os.makedirs(folder, exist_ok=True)
    lists = {kind: "\n".join(runs(kind, sections, program.spaces)) for kind, sections in order.items()}
    lists[".literals"] = LITERALS + " = .;\n" + "\n".join(
        "LONG(0x%08x)" % word for word, in struct.iter_unpack("<I", pool))
    for kind, lines in lists.items():
        with open(os.path.join(folder, kind[1:] + ".ld"), "w") as fh:
            fh.write(lines + "\n")
    result = subprocess.run(["mipsel-linux-gnu-ld", "-T", os.path.abspath(script), "-G0", "--no-warn-mismatch",
                             "-Map", os.path.abspath(elf) + ".map", "-o", os.path.abspath(elf)],
                            cwd=folder, capture_output=True, text=True)
    if result.returncode:
        raise LinkError((result.stdout + result.stderr).strip())
    program.sections, program.pool = order, pool
    return program


def read_exceptions(path, shared=None):
    """The rows of link-exceptions.tsv. A version's own file holds only what differs from `shared`, the USA version's rows: `not` and
    one of them, and behind it the rows that take its place. The place counts, for moves are carried out one after the other."""
    with open(path) as fh:
        rows = [line.rstrip("\n").split("\t") for line in fh if line.strip() and not line.startswith("#")]
    if shared is None:
        return rows
    instead, last = {}, []
    behind = last
    for row in rows:
        if row[0] != "not":
            behind.append(row)
        elif row[1:] in shared:
            behind = instead.setdefault(shared.index(row[1:]), [])
        else:
            raise LinkError("%s takes away a row that config/SLUS-20836/link-exceptions.tsv does not have: %s"
                            % (os.path.relpath(path, ROOT), " ".join(row[1:])))
    return [row for i, held in enumerate(shared) for row in instead.get(i, [held])] + last


VERSION_HEAD = """# What this version's link has differently from config/SLUS-20836/link-exceptions.tsv, which says what the rows mean: `not` and one of
# its rows, then the rows that take its place, if any. Written by `python3 tools/modbuild.py --exceptions --version <GAMEID>`.
"""


def write_exceptions(path, rows, shared=None):
    """Write the rows below the comment the file has; for a version's own file only what differs from `shared`."""
    head = VERSION_HEAD
    if os.path.exists(path):
        with open(path) as fh:
            head = "".join(line for line in fh if line.startswith("#"))
    if shared is not None:
        steps = difflib.SequenceMatcher(None, [tuple(row) for row in shared], [tuple(row) for row in rows], False).get_opcodes()
        own = []
        for what, lo, hi, first, end in steps:
            if what == "insert" and lo:     # stands behind a row that stays, or before the very first
                lo, first = lo - 1, first - 1
            elif what == "insert":
                hi, end = 1, end + 1
            if what != "equal":
                own += [["not"] + row for row in shared[lo:hi]] + rows[first:end]
        rows = own
    with open(path, "w") as fh:
        fh.write(head + "".join("\t".join(row) + "\n" for row in rows))
