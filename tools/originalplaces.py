"""originalplaces.py — where the original has each section of the linked program, and what that says.

The rows of config/<GAMEID>/unit-objects.json and symbols.txt give the address of every function. From there each
reference in a function's original code names the address of what it uses, and so on through the data. Nothing here
takes part in a link: tools/gamelink.py --exceptions uses it to compare the order with the original's, and
tools/modbuild.py to say what a changed game changes.
"""
import struct
from collections import defaultdict, deque

import gamelink
import unitobjects
import unitprofiles
from gamelink import EXEC, NOBITS, R_26, R_32, R_GPREL16, R_HI16, R_LITERAL, R_LO16, spoken


def signed(value):
    return (value & 0xFFFF) - ((value & 0x8000) << 1)


class Original:
    """The original executable's program: its bytes, its end in memory and its gp."""

    def __init__(self, path):
        with open(path, "rb") as fh:
            self.file = fh.read()
        header, = struct.unpack_from("<I", self.file, 0x1C)
        _kind, offset, self.start, _physical, size, memory = struct.unpack_from("<6I", self.file, header)
        self.image = self.file[offset:offset + size]
        self.end = self.start + memory
        sections, = struct.unpack_from("<I", self.file, 0x20)
        count, = struct.unpack_from("<H", self.file, 0x30)
        self.gp = next(struct.unpack_from("<I", self.file, struct.unpack_from("<I", self.file, sections + 40 * i + 16)[0]
                                          + 20)[0] for i in range(count)
                       if struct.unpack_from("<I", self.file, sections + 40 * i + 4)[0] == 0x70000006)

    def bytes(self, address, size):
        at = address - self.start
        return self.image[at:at + size] if at >= 0 else b""

    def constant_at(self, address):
        """Where the instruction at `address` reads its float or double constant."""
        return self.gp + signed(self.word(address)) & 0xFFFFFFFF

    def word(self, address):
        held = self.bytes(address, 4)
        return struct.unpack("<I", held)[0] if len(held) == 4 else 0


def references(section, base, original):
    """[(relocation, the address the original's code at `base` gives its symbol)]."""
    out, halves = [], []
    for relocation in section.relocations:
        at, kind, symbol = relocation
        if at + 4 > len(section.data):
            continue
        own, = struct.unpack_from("<I", section.data, at)
        word = original.word(base + at)
        if kind == R_HI16:
            halves.append(relocation)
        elif kind == R_32:
            out.append((relocation, word - own & 0xFFFFFFFF))
        elif kind == R_26:
            out.append((relocation, ((word & 0x3FFFFFF) - (own & 0x3FFFFFF)) * 4 & 0xFFFFFFF))
        elif kind == R_GPREL16:
            out.append((relocation, original.gp + signed(word) - signed(own) & 0xFFFFFFFF))
        elif kind == R_LO16:
            for half in [h for h in halves if h[2] == symbol]:
                upper, = struct.unpack_from("<I", section.data, half[0])
                address = (original.word(base + half[0]) - upper << 16) + signed(word) - signed(own)
                out.append((half, address & 0xFFFFFFFF))
            halves = [h for h in halves if h[2] != symbol]
    return out


def masked(section, data):
    """`data` with what a relocation of `section` fills in left out, to compare two copies at two addresses."""
    data = bytearray(data)
    for at, kind, _symbol in section.relocations:
        if at + 4 <= len(data):
            word, = struct.unpack_from("<I", data, at)
            struct.pack_into("<I", data, at, word & {R_32: 0, R_26: 0xFC000000}.get(kind, 0xFFFF0000))
    return bytes(data)


class Places:
    """The original's address of the functions of `rows`, link-order.tsv's, and of what they use."""

    def __init__(self, original, rows, table, unit_objects, symbols):
        self.original, self.index = original, original_index(original)
        by_name, by_address = unitobjects.names(symbols)
        labels = defaultdict(list)
        for _source, unit, label in rows:
            labels[unit].append(label)
        self.shared, self.own, self.variables = {}, defaultdict(dict), defaultdict(dict)
        self.sizes = {address: size for address, size in by_name.values()}
        self.names = {address: name for address, (name, _size) in by_address.items()}
        duplicates = {}
        for group in unitobjects.load(unit_objects):
            functions = dict(group.emitted)
            if not group.data_only:
                functions[group.symbol or by_address[group.owner][0]] = group.owner
            self.shared.update(functions)
            duplicates.update(group.duplicates)
            for label in labels[unitprofiles.unit_for(group.owner, table).name]:
                self.own[label].update(functions)
                self.variables[label].update(pair for pair in group.data if not pair[0].startswith("@"))
        for name, address in duplicates.items():
            self.shared.setdefault(name, address)
        for name, (address, _size) in by_name.items():
            self.shared.setdefault(name, address)

    def functions(self, units):
        """(symbol, its address in the original) of every function a name gives one, linked or not."""
        for unit in units:
            own = self.own[unit.name]
            for symbol in unit.symbols:
                if symbol.home is None or symbol.type == 3 or not symbol.home.flags & EXEC:
                    continue
                address = own.get(symbol.name)
                if address is None and symbol.binding != gamelink.LOCAL:
                    address = self.shared.get(symbol.name)
                if address is not None:
                    yield symbol, address

    def same_bytes(self, section, address):
        return masked(section, section.data) == masked(section, self.original.bytes(address, section.size))

    def other_copies(self, units):
        """other_copy(section) of gamelink.measure: a function several files contain can be compiled with other
        settings in each, and the original has the bytes of one, and its exception record or none."""
        address, held = {}, defaultdict(list)
        for symbol, at in self.functions(units):
            address[symbol.home] = at - symbol.value
            held[at - symbol.value].append(symbol.home)

        def other_copy(section):
            def fits(copy):
                return (self.same_bytes(copy, address[section])
                        and (copy in copy.unit.records) == (address[section] in self.index))
            if section not in address or fits(section):
                return None
            return next((copy for copy in held[address[section]] if fits(copy)), None)
        return other_copy

    def of(self, program):
        """{section: address} of the kept sections that are in the original with the same bytes."""
        original, at, queue = self.original, {}, deque()

        def put(section, address):
            if section in at or section not in program.kept or not original.start <= address < original.end:
                return
            if section.type == NOBITS or self.same_bytes(section, address):
                at[section] = address
                queue.append(section)

        def follow():
            while queue:
                section = queue.popleft()
                if section.type == NOBITS:
                    continue
                for (_at, kind, index), address in references(section, at[section], original):
                    symbol = program.target(section.unit, index) if kind != R_LITERAL else None
                    if symbol is not None and symbol.home is not None:
                        put(program.home(symbol), address - symbol.value & 0xFFFFFFFF)

        for symbol, address in self.functions(program.units):
            put(symbol.home, address - symbol.value)
        for unit in program.units:
            for symbol in unit.symbols:
                if symbol.home is not None and symbol.name in self.variables[unit.name]:
                    put(symbol.home, self.variables[unit.name][symbol.name] - symbol.value)
        follow()
        # an exception record stands in the index under its function's address, and names its table
        for section in list(at):
            record = section.unit.records.get(section)
            if record is not None and at[section] in self.index:
                put(record, self.index[at[section]])
        follow()
        return at


def original_index(original):
    """{function: address of its record} of the original's exception index: the longest run of 12-byte records (the
    function, a size, the table or flags) whose first words rise through the code."""
    best, words = (0, 0), struct.unpack("<%dI" % (len(original.image) // 4), original.image)
    code = range(original.start, original.start + len(original.image))
    for phase in range(3):
        run = begin = phase
        for i in range(phase, len(words) - 5, 3):
            if words[i] in code and words[i + 3] in code and words[i] < words[i + 3] and words[i] % 4 == 0 \
                    and words[i + 1] < original.start:
                run = i + 3
            else:
                best = max(best, (run - begin, begin))
                run = begin = i + 3
        best = max(best, (run - begin, begin))
    length, begin = best
    return {words[i]: original.start + 4 * i for i in range(begin, begin + length + 1, 3)}


def report(program, places, original, image, end, most=40):
    """Lines that say what of a changed game differs from the original."""
    at = places.of(program)
    addresses = {}
    for symbol, address in places.functions(program.units):
        if symbol.home in program.kept:
            addresses.setdefault(symbol.home, []).append((symbol, address))
    # a changed function is still where its name says
    at_or_named = {home: held[0][1] - held[0][0].value for home, held in addresses.items()} | at
    changed, new, data = [], [], []
    for kind, sections in program.sections.items():
        for section in sections:
            if section.kind in (".exception", ".exceptix", ".ctor", ".common"):
                continue
            if not section.flags & EXEC:
                if section not in at and not known(section, original):
                    data.append("%s, %d bytes (%s)" % (what(section), section.size, section.unit.name))
                continue
            if section in at:
                if any(at_or_named.get(program.home(target)) != address - target.value & 0xFFFFFFFF
                       for target, address in named_references(program, section, at[section], original)):
                    changed.append("%s: uses something else (%s)" % (spoken(section.label), section.unit.name))
                continue
            held = addresses.get(section)
            if not held:
                new.append("%s, %d bytes (%s)" % (spoken(section.label), section.size, section.unit.name))
            for symbol, address in held or ():
                size, before = symbol.size or section.size, places.sizes.get(address, 0)
                own = masked(section, section.data)[symbol.value:symbol.value + size]
                if len(held) > 1 and own == masked(section, original.bytes(address - symbol.value, section.size))[
                        symbol.value:symbol.value + size]:
                    continue
                changed.append("%s: %d bytes, before %d (%s)" % (spoken(symbol.name), size, before, section.unit.name))
    present = {address for held in addresses.values() for _symbol, address in held}
    present |= {address for section, address in at.items() if section.flags & EXEC}
    gone = [spoken(name) for address, name in sorted(places.names.items())
            if address not in present]
    lines = []
    for title, found in (("changed", changed), ("new", new), ("left out, since nothing uses them any more", gone)):
        if found:
            lines.append("Functions %s: %d" % (title, len(found)))
            lines += ["    " + line for line in found[:most]]
            if len(found) > most:
                lines.append("    and %d more" % (len(found) - most))
    if data:
        lines.append("Variables, tables and texts changed or new: %d" % len(data))
        lines += ["    " + line for line in data[:most]]
        if len(data) > most:
            lines.append("    and %d more" % (len(data) - most))
    if not lines:
        lines.append("Every function and variable is the original's, but not every one is at its place. If you changed no rule of "
                     "the game, measure the order again: python3 tools/modbuild.py --exceptions")
    longer, more = len(image) + -len(image) % 128 - len(original.image), end - original.end
    lines.append("The program is %s the original's%s." % (
        "%d bytes %s than" % (abs(longer), "longer" if longer > 0 else "shorter") if longer else "as long as",
        ", and leaves the game %d bytes %s memory" % (abs(more), "less" if more > 0 else "more") if more else ""))
    return lines


def known(section, original):
    """Whether a text or constant that only a changed function uses is one the original has too. What belongs to that
    function itself, such as the table of a `switch`, changes with it and is not told apart."""
    return "~" in section.label and (section.relocations != [] or section.data in original.image) or (
        section.label.startswith("@STRING@") and section.data in original.image)


def named_references(program, section, base, original):
    """(the symbol, the address the original has there) of each thing `section` uses and a file defines."""
    for (_at, kind, index), address in references(section, base, original):
        symbol = program.target(section.unit, index) if kind != R_LITERAL else None
        if symbol is not None and symbol.home is not None:
            yield symbol, address


def what(section):
    """A variable's name, or the text it is."""
    text = section.data.rstrip(b"\0")
    if ("~" in section.label or section.label.startswith("@")) and text and all(31 < c < 127 or c in (9, 10) for c in text):
        return repr(text.decode())
    name, _tilde, number = section.label.partition("~")
    return "table %s of %s" % (number, spoken(name)) if number else spoken(name)
