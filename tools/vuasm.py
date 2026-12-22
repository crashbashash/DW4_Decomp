#!/usr/bin/env python3
"""vuasm.py -- assembles the PS2 renderer's VU1 programs (src/engine/gfx/vu1/) and needs nothing but Python.

The sources are VU assembly in Sony's syntax, the one `ee-dvp-as` reads behind the C preprocessor. A line is an instruction
pair, the upper instruction first:

    MULAx.xyzw ACC, row0, position        LQ.xyzw row1, 1(matrix)      ; comment
    NOP[E]                                NOP

* `#define` names registers, addresses, numbers and whole instructions; `#include`, `#undef`, `#if`, `#ifdef`, `#ifndef`,
  `#elif`, `#else` and `#endif` work as in C. A comment behind a `#define` is a C comment.
* A component is `VF05x`, or `position[x]` for a register with a name, as in Sony's VCL. Behind a broadcast mnemonic the
  component may be left out: `MULAx.xyz ACC, row0, position` takes the x of `position`.
* `LOI number` in the lower column loads the I register, a decimal number as a float and a hexadecimal one as it is. Flags
  of the upper word stand behind its mnemonic: `[E]`, `[M]`, `[D]`, `[T]`.
* `.align 4` fills with zero words up to the next 16 bytes.
* `label:` marks a pair and holds in its own program; a branch takes a label.
* Two mistakes the VU would run are errors here: a pair whose instructions write the same register, and a branch in the pair
  behind a branch. Nothing checks that a flag, Q or P is read late enough (docs/engine/vu1-programs.md, Reading a source).

The programs file (programs.tsv) lists the programs in the order of the image: the source file, the options it is assembled
with, and the names the renderer finds the program by. Each program is assembled by itself and starts on a 16-byte boundary.
A name gives the labels `vu1_entry_<name>` and `vu1_end_<name>`; a source may hold further ones for programs inside it,
and `vu1_end_UCODE_END` closes the image.

    vuasm.py programs.tsv -o microcode.o      a MIPS object that defines p2VuMicrocode in .data (how tools/cc.py runs it)
    vuasm.py programs.tsv --labels            the labels with their offsets
    vuasm.py programs.tsv --compare ELF       compares with the executable; names the program and the line of a difference
    vuasm.py file.vsm [-D OPTION]... -o out   the plain words of one source
"""
import argparse
import os
import re
import struct
import sys

SYMBOL = "p2VuMicrocode"
ADDRESS = 0x00467180            # where the retail executable holds it
ALIGNMENT = 128
COMPONENTS = "xyzw"
DEST_BIT = {"x": 8, "y": 4, "z": 2, "w": 1}
FLAG_BITS = {"E": 1 << 30, "M": 1 << 29, "D": 1 << 28, "T": 1 << 27}
IMMEDIATE = 1 << 31             # the I bit: the lower word is a number
BRANCHES = range(0x20, 0x30)    # the opcodes of the lower instructions that jump
UPPER_NOP = 0x000002FF
LOWER_NOP = 0x8000033C


class VuError(Exception):
    pass


def special(index):
    """The low eleven bits of an instruction numbered in the second opcode table."""
    return (index >> 2) << 6 | 0x3C | (index & 3)


# -------------------------------------------------------------------------------------------------- instruction tables
# mnemonic -> (fixed bits, takes components, operands); an operand is (form, bit position)

UPPER = {}
LOWER = {}


def _build_upper():
    def add(name, bits, dest, *operands):
        UPPER[name] = (bits, dest, operands)

    three = (("vf", 6), ("vf", 11), ("vf", 16))
    accumulate = (("ACC", 0), ("vf", 11), ("vf", 16))
    for name, op in (("ADD", 0x28), ("MADD", 0x29), ("MUL", 0x2A), ("MAX", 0x2B), ("SUB", 0x2C), ("MSUB", 0x2D),
                     ("OPMSUB", 0x2E), ("MINI", 0x2F)):
        add(name, op, True, *three)
    for name, op in (("ADDA", 0x28), ("MADDA", 0x29), ("MULA", 0x2A), ("SUBA", 0x2C), ("MSUBA", 0x2D),
                     ("OPMULA", 0x2E)):
        add(name, special(op), True, *accumulate)
    for name, op in (("ADD", 0x00), ("SUB", 0x04), ("MADD", 0x08), ("MSUB", 0x0C), ("MAX", 0x10), ("MINI", 0x14),
                     ("MUL", 0x18)):
        for i, c in enumerate(COMPONENTS):
            add(name + c, op + i, True, ("vf", 6), ("vf", 11), ("vf:" + c, 16))
    for name, op in (("ADDA", 0x00), ("SUBA", 0x04), ("MADDA", 0x08), ("MSUBA", 0x0C), ("MULA", 0x18)):
        for i, c in enumerate(COMPONENTS):
            add(name + c, special(op + i), True, ("ACC", 0), ("vf", 11), ("vf:" + c, 16))
    for name, op, reg in (("MULq", 0x1C, "Q"), ("MAXi", 0x1D, "I"), ("MULi", 0x1E, "I"), ("MINIi", 0x1F, "I"),
                          ("ADDq", 0x20, "Q"), ("MADDq", 0x21, "Q"), ("ADDi", 0x22, "I"), ("MADDi", 0x23, "I"),
                          ("SUBq", 0x24, "Q"), ("MSUBq", 0x25, "Q"), ("SUBi", 0x26, "I"), ("MSUBi", 0x27, "I")):
        add(name, op, True, ("vf", 6), ("vf", 11), (reg, 0))
    for name, op, reg in (("MULAq", 0x1C, "Q"), ("MULAi", 0x1E, "I"), ("ADDAq", 0x20, "Q"), ("MADDAq", 0x21, "Q"),
                          ("ADDAi", 0x22, "I"), ("MADDAi", 0x23, "I"), ("SUBAq", 0x24, "Q"), ("MSUBAq", 0x25, "Q"),
                          ("SUBAi", 0x26, "I"), ("MSUBAi", 0x27, "I")):
        add(name, special(op), True, ("ACC", 0), ("vf", 11), (reg, 0))
    for name, op in (("ITOF0", 0x10), ("ITOF4", 0x11), ("ITOF12", 0x12), ("ITOF15", 0x13), ("FTOI0", 0x14),
                     ("FTOI4", 0x15), ("FTOI12", 0x16), ("FTOI15", 0x17), ("ABS", 0x1D)):
        add(name, special(op), True, ("vf", 16), ("vf", 11))
    add("CLIPw", special(0x1F), True, ("vf", 11), ("vf:w", 16))
    add("NOP", UPPER_NOP, False)


def _build_lower():
    def add(name, bits, dest, *operands):
        LOWER[name] = (bits, dest, operands)

    vf_t, vf_s = ("vf", 16), ("vf", 11)
    vi_t, vi_s, vi_d = ("vi", 16), ("vi", 11), ("vi", 6)
    fsf, ftf = ("vfc", 11), ("vfc", 16)
    p, q, r = ("P", 0), ("Q", 0), ("R", 0)

    def op7(op):
        return op << 25

    add("LQ", op7(0x00), True, vf_t, ("mem", 11))
    add("SQ", op7(0x01), True, vf_s, ("mem", 16))
    add("ILW", op7(0x04), True, vi_t, ("mem", 11))
    add("ISW", op7(0x05), True, vi_t, ("mem", 11))
    add("IADDIU", op7(0x08), False, vi_t, vi_s, ("imm15", 0))
    add("ISUBIU", op7(0x09), False, vi_t, vi_s, ("imm15", 0))
    add("FCEQ", op7(0x10), False, ("VI01", 0), ("imm24", 0))
    add("FCSET", op7(0x11), False, ("imm24", 0))
    add("FCAND", op7(0x12), False, ("VI01", 0), ("imm24", 0))
    add("FCOR", op7(0x13), False, ("VI01", 0), ("imm24", 0))
    add("FSEQ", op7(0x14), False, vi_t, ("imm12", 0))
    add("FSSET", op7(0x15), False, ("imm12", 0))
    add("FSAND", op7(0x16), False, vi_t, ("imm12", 0))
    add("FSOR", op7(0x17), False, vi_t, ("imm12", 0))
    add("FMEQ", op7(0x18), False, vi_t, vi_s)
    add("FMAND", op7(0x1A), False, vi_t, vi_s)
    add("FMOR", op7(0x1B), False, vi_t, vi_s)
    add("FCGET", op7(0x1C), False, vi_t)
    add("B", op7(0x20), False, ("branch", 0))
    add("BAL", op7(0x21), False, vi_t, ("branch", 0))
    add("JR", op7(0x24), False, vi_s)
    add("JALR", op7(0x25), False, vi_t, vi_s)
    add("IBEQ", op7(0x28), False, vi_t, vi_s, ("branch", 0))
    add("IBNE", op7(0x29), False, vi_t, vi_s, ("branch", 0))
    add("IBLTZ", op7(0x2C), False, vi_s, ("branch", 0))
    add("IBGTZ", op7(0x2D), False, vi_s, ("branch", 0))
    add("IBLEZ", op7(0x2E), False, vi_s, ("branch", 0))
    add("IBGEZ", op7(0x2F), False, vi_s, ("branch", 0))

    top = op7(0x40)
    add("IADD", top | 0x30, False, vi_d, vi_s, vi_t)
    add("ISUB", top | 0x31, False, vi_d, vi_s, vi_t)
    add("IADDI", top | 0x32, False, vi_t, vi_s, ("imm5", 6))
    add("IAND", top | 0x34, False, vi_d, vi_s, vi_t)
    add("IOR", top | 0x35, False, vi_d, vi_s, vi_t)
    add("MOVE", top | special(0x30), True, vf_t, vf_s)
    add("MR32", top | special(0x31), True, vf_t, vf_s)
    add("LQI", top | special(0x34), True, vf_t, ("mem++", 11))
    add("SQI", top | special(0x35), True, vf_s, ("mem++", 16))
    add("LQD", top | special(0x36), True, vf_t, ("--mem", 11))
    add("SQD", top | special(0x37), True, vf_s, ("--mem", 16))
    add("DIV", top | special(0x38), False, q, fsf, ftf)
    add("SQRT", top | special(0x39), False, q, ftf)
    add("RSQRT", top | special(0x3A), False, q, fsf, ftf)
    add("WAITQ", top | special(0x3B), False)
    add("MTIR", top | special(0x3C), False, vi_t, fsf)
    add("MFIR", top | special(0x3D), True, vf_t, vi_s)
    add("ILWR", top | special(0x3E), True, vi_t, ("(mem)", 11))
    add("ISWR", top | special(0x3F), True, vi_t, ("(mem)", 11))
    add("RNEXT", top | special(0x40), True, vf_t, r)
    add("RGET", top | special(0x41), True, vf_t, r)
    add("RINIT", top | special(0x42), False, r, fsf)
    add("RXOR", top | special(0x43), False, r, fsf)
    add("MFP", top | special(0x64), True, vf_t, p)
    add("XTOP", top | special(0x68), False, vi_t)
    add("XITOP", top | special(0x69), False, vi_t)
    add("XGKICK", top | special(0x6C), False, vi_s)
    # The vector forms of the elementary function unit carry the components they read in the dest bits.
    for name, op, dest in (("ESADD", 0x70, 0xE), ("ERSADD", 0x71, 0xE), ("ELENG", 0x72, 0xE), ("ERLENG", 0x73, 0xE),
                           ("EATANxy", 0x74, 0xC), ("EATANxz", 0x75, 0xA), ("ESUM", 0x76, 0xF)):
        add(name, top | dest << 21 | special(op), False, p, vf_s)
    for name, op in (("ESQRT", 0x78), ("ERSQRT", 0x79), ("ERCPR", 0x7A), ("ESIN", 0x7C), ("EATAN", 0x7D),
                     ("EEXP", 0x7E)):
        add(name, top | special(op), False, p, fsf)
    add("WAITP", top | special(0x7B), False)


_build_upper()
_build_lower()
UPPER_NAMES = {name.upper(): name for name in UPPER}
LOWER_NAMES = {name.upper(): name for name in LOWER}


# ------------------------------------------------------------------------------------------------------- one pair

NUMBER = re.compile(r"[-+]?(?:0[xX][0-9a-fA-F]+|\d+)(?![\w.])")
FLOAT = re.compile(r"[-+]?(?:0[xX][0-9a-fA-F]+|(?:\d+\.?\d*|\.\d+)(?:[eE][-+]?\d+)?)")
LABEL = re.compile(r"[A-Za-z_]\w*")
MNEMONIC = re.compile(r"([A-Za-z]+\d*[A-Za-z]*)((?:\[[^\]]*\])?)((?:\.\w*)?)")
VF = re.compile(r"[vV][fF](\d+)(?:\[([xyzw]+)\]|([xyzw]*))(?![\w\[])")
VI = re.compile(r"[vV][iI](\d+)(?!\w)")


class Cursor:
    """A line of text read from the left."""

    def __init__(self, text):
        self.text, self.at = text, 0

    def skip(self):
        while self.text[self.at:self.at + 1] in (" ", "\t"):
            self.at += 1

    def rest(self):
        self.skip()
        return self.text[self.at:]

    def match(self, pattern, what):
        found = pattern.match(self.text, self.at + len(self.text[self.at:]) - len(self.rest()))
        if not found:
            raise VuError("expected %s at '%s'" % (what, self.rest()))
        self.at = found.end()
        return found

    def literal(self, text):
        if not self.rest().upper().startswith(text.upper()):
            raise VuError("expected '%s' at '%s'" % (text, self.rest()))
        self.at += len(text)


def register(cursor, pattern, count):
    found = cursor.match(pattern, "a floating-point register" if pattern is VF else "an integer register")
    number = int(found.group(1))
    if number >= count:
        raise VuError("no register " + found.group(0))
    return number, "".join(part for part in found.groups()[1:] if part)


def number(cursor, low, high):
    value = int(cursor.match(NUMBER, "a number").group(0), 0)
    if not low <= value <= high:
        raise VuError("%d is not between %d and %d" % (value, low, high))
    return value


def operand(cursor, form, shift, dest, pc, labels):
    """The bits of one operand."""
    if form.startswith("vf"):
        reg, part = register(cursor, VF, 32)
        if form == "vfc":
            if len(part) != 1:
                raise VuError("one component of the register is needed")
            return reg << shift | COMPONENTS.index(part) << (21 if shift == 11 else 23)
        if part and part != (form[3:] or dest):
            raise VuError("the component '%s' is not the instruction's; the mnemonic names the one component it spreads, as in "
                          "MUL%s" % (part, part[0]))
        return reg << shift
    if form == "vi":
        return register(cursor, VI, 16)[0] << shift
    if form == "mem":
        offset = 0 if cursor.rest().startswith("(") else number(cursor, -1024, 1023)
        cursor.literal("(")
        reg = register(cursor, VI, 16)[0]
        cursor.literal(")")
        return reg << shift | offset & 0x7FF
    if form in ("mem++", "--mem", "(mem)"):
        cursor.literal("(--" if form == "--mem" else "(")
        reg = register(cursor, VI, 16)[0]
        cursor.literal("++)" if form == "mem++" else ")")
        return reg << shift
    if form == "imm5":
        return (number(cursor, -16, 15) & 31) << 6
    if form == "imm15":
        value = number(cursor, 0, 0x7FFF)
        return (value & 0x7800) << 10 | value & 0x7FF
    if form == "imm12":
        value = number(cursor, 0, 0xFFF)
        return (value & 0x800) << 10 | value & 0x7FF
    if form == "imm24":
        return number(cursor, 0, 0xFFFFFF)
    if form == "branch":
        label = cursor.match(LABEL, "a label").group(0)
        if label not in labels:
            raise VuError("no label " + label)
        distance = labels[label] - (pc + 1)
        if not -1024 <= distance <= 1023:
            raise VuError("%s is %d pairs away; a branch reaches 1024 back and 1023 on" % (label, distance))
        return distance & 0x7FF
    cursor.literal(form)
    return 0


def instruction(cursor, table, names, pc, labels):
    """(word, the floating-point register it writes or 0) of one instruction."""
    found = cursor.match(MNEMONIC, "an instruction")
    name = names.get(found.group(1).upper())
    if name is None:
        column, other, others = ("upper", "lower", LOWER_NAMES) if table is UPPER else ("lower", "upper", UPPER_NAMES)
        hint = "; it is %s one: a pair has the upper first" % ("an upper" if table is LOWER else "a lower")
        raise VuError("no %s instruction '%s'%s" % (column, found.group(1), hint if found.group(1).upper() in others else ""))
    word, takes_dest, operands = table[name]
    if found.group(2):
        if table is LOWER:
            raise VuError("a lower instruction has no flags")
        for flag in found.group(2)[1:-1].split(","):
            if flag.strip().upper() not in FLAG_BITS:
                raise VuError("no flag '%s'" % flag.strip())
            word |= FLAG_BITS[flag.strip().upper()]
    dest = found.group(3)[1:]
    if takes_dest:
        if not dest:
            raise VuError("%s needs its components, as in %s.xyz" % (name, name))
        if "".join(c for c in COMPONENTS if c in dest) != dest:
            raise VuError("the components '%s' are not some of xyzw in this order" % dest)
        word |= sum(DEST_BIT[c] for c in dest) << 21
    elif found.group(3):
        raise VuError("%s takes no components" % name)
    target = 0
    for i, (form, shift) in enumerate(operands):
        if i:
            cursor.literal(",")
        bits = operand(cursor, form, shift, dest, pc, labels)
        if i == 0 and form == "vf" and shift != 11:         # a first operand at bit 11 is read: CLIPw, SQ
            target = bits >> shift
        word |= bits
    return word, target


def pair(text, pc=0, labels=()):
    """(lower word, upper word) of the instruction pair `text`, which stands at pair `pc` of its program."""
    cursor = Cursor(text)
    upper, target = instruction(cursor, UPPER, UPPER_NAMES, pc, labels)
    if not cursor.rest():
        raise VuError("a pair has two instructions; the lower one is missing (NOP when there is none)")
    if cursor.rest()[:4].upper() == "LOI ":
        cursor.at += 4
        value = cursor.match(FLOAT, "a number").group(0)
        upper |= IMMEDIATE
        lower = int(value, 16) if "x" in value.lower() else struct.unpack("<I", struct.pack("<f", float(value)))[0]
        if not 0 <= lower <= 0xFFFFFFFF:
            raise VuError("%s is not a 32-bit word" % value)
    elif cursor.rest().upper() == "NOP":
        cursor.at = len(cursor.text)
        lower = LOWER_NOP
    else:
        lower, second = instruction(cursor, LOWER, LOWER_NAMES, pc, labels)
        if second and second == target:
            raise VuError("both instructions write VF%02d; the VU drops what the lower one gives" % target)
    if cursor.rest():
        raise VuError("text left over: '%s'" % cursor.rest())
    return lower, upper


# ---------------------------------------------------------------------------------------------------- preprocessor

WORD = re.compile(r"[A-Za-z_]\w*")
TEST = re.compile(r"\s*(defined\s*\(\s*\w+\s*\)|\w+|&&|\|\||[!=]=|[<>]=?|!|\(|\))")
PYTHON = {"&&": " and ", "||": " or ", "!": " not "}


def holds(test, defines):
    """Whether the condition of an `#if` holds. A name without a definition is 0, as in C."""
    out, at = [], 0
    test = test.strip()
    while at < len(test):
        found = TEST.match(test, at)
        if not found:
            raise VuError("cannot read the condition '%s'" % test)
        token, at = found.group(1), found.end()
        if token.startswith("defined"):
            token = str(int(re.search(r"\(\s*(\w+)", token).group(1) in defines))
        elif WORD.match(token):
            token = defines.get(token, "0")
            if not token.isdigit():
                raise VuError("%s in the condition '%s' is not a number" % (token, test))
        out.append(PYTHON.get(token, token))
    try:
        return bool(eval("".join(out), {"__builtins__": {}}))           # only the tokens above get here
    except SyntaxError:
        raise VuError("cannot read the condition '%s'" % test) from None


def expanded(line, defines):
    seen = 0
    while True:
        new = WORD.sub(lambda m: defines.get(m.group(0), m.group(0)), line)
        if new == line:
            return line
        line, seen = new, seen + 1
        if seen > 16:
            raise VuError("a name is defined by itself")


def read(path):
    with open(path, encoding="utf-8") as handle:
        return handle.read()


def lines(path, defines, files=None):
    """(path, line number, text) of every line that is not empty once preprocessed. `files` collects the files read."""
    if files is not None:
        files.append(path)
    taken = []                          # for each open #if: [this branch, some branch before it, #else seen]
    for count, line in enumerate(read(path).split("\n"), 1):
        try:
            line = re.sub(r"/\*.*?\*/", " ", line)
            if "/*" in line or "*/" in line:
                raise VuError("a C comment has to end on its line")
            if not line.lstrip().startswith("#"):
                if all(branch[0] for branch in taken):
                    line = expanded(line.split(";")[0], defines).strip()
                    if line:
                        yield path, count, line
                continue
            word, _, rest = line.strip().partition(" ")
            rest = rest.strip()
            live = all(branch[0] for branch in taken)
            if word in ("#if", "#ifdef", "#ifndef"):
                test = live and (holds(rest, defines) if word == "#if" else (rest in defines) == (word == "#ifdef"))
                taken.append([test, test or not live, False])
            elif word in ("#elif", "#else", "#endif"):
                if not taken or (word != "#endif" and taken[-1][2]):
                    raise VuError("%s without its #if" % word)
                if word == "#endif":
                    taken.pop()
                    continue
                _, before, _ = taken[-1]
                test = not before and (word == "#else" or holds(rest, defines))
                taken[-1] = [test, before or test, word == "#else"]
            elif not live:
                continue
            elif word == "#define":
                name, _, text = rest.partition(" ")
                if not WORD.fullmatch(name):
                    raise VuError("cannot define '%s'" % name)
                text = text.strip()
                if defines.get(name, text) != text:
                    raise VuError("%s is defined already, as '%s'" % (name, defines[name]))
                defines[name] = text
            elif word == "#undef":
                defines.pop(rest, None)
            elif word == "#include":
                if not re.fullmatch(r'"\w+\.inc"', rest):
                    raise VuError("%s: an include is an .inc file of the same folder" % rest)
                other = os.path.join(os.path.dirname(path), rest.strip('"'))
                if not os.path.exists(other):
                    raise VuError("no file " + rest)
                yield from lines(other, defines, files)
            else:
                raise VuError("no directive " + word)
        except VuError as error:
            raise error if error.args[1:] else VuError("%s:%d: %s" % (path, count, error), True) from None
    if taken:
        raise VuError("%s: an #if without its #endif" % path, True)


# ------------------------------------------------------------------------------------------- programs and the image

class Program:
    """One program: its words, its labels (in pairs from its start) and the source line of each pair."""

    def __init__(self, path, options=()):
        self.files, self.labels, self.places = [], {}, []
        texts = []
        for source, count, text in lines(path, {option: "1" for option in options}, self.files):
            place = (source, count)
            found = re.match(r"([A-Za-z_]\w*):$", text)
            if found:
                if found.group(1) in self.labels:
                    raise VuError("%s:%d: the label %s stands twice" % (*place, found.group(1)), True)
                self.labels[found.group(1)] = len(texts)
                continue
            if text == ".align 4":                  # zero words up to the next 16 bytes
                if len(texts) % 2:
                    texts.append(None)
                    self.places.append(place)
                continue
            texts.append(text)
            self.places.append(place)
        code, follows = bytearray(), False              # follows: the pair before was a branch
        for pc, text in enumerate(texts):
            if text is None:
                code += bytes(8)
                follows = False
                continue
            try:
                lower, upper = pair(text, pc, self.labels)
                branch = lower >> 25 in BRANCHES and not upper & IMMEDIATE
                if branch and follows:
                    raise VuError("a branch behind a branch: this pair runs before the jump")
                follows = branch
                code += struct.pack("<II", lower, upper)
            except VuError as error:
                raise VuError("%s:%d: %s\n    %s" % (*self.places[pc], error, text), True) from None
        self.code = bytes(code)


def program_rows(path):
    """[(source file, options, names)] of a programs file."""
    rows = []
    for count, line in enumerate(read(path).split("\n"), 1):
        if not line.strip() or line.startswith("#"):
            continue
        cells = line.split("\t")
        if len(cells) != 3 or not cells[2].split():
            raise VuError("%s:%d: expected file, options and names, with tabs between them" % (path, count), True)
        if not re.fullmatch(r"\w+\.vsm", cells[0]):
            raise VuError("%s:%d: %s: a source is a .vsm file of the same folder" % (path, count, cells[0]), True)
        rows.append((cells[0], [] if cells[1] == "-" else cells[1].split(), cells[2].split()))
    return rows


class Image:
    """All programs of a programs file, one behind the other."""

    def __init__(self, path):
        self.files, self.labels, self.programs = [path], {}, []         # programs: (offset, first name, Program)
        folder, out = os.path.dirname(path), bytearray()
        for source, options, names in program_rows(path):
            full = os.path.join(folder, source)
            if not os.path.exists(full):
                raise VuError("%s: no file %s" % (path, source), True)
            program = Program(full, options)
            text = "".join(read(name) for name in program.files)
            for option in options:
                if not re.search(r"\b%s\b" % re.escape(option), text):
                    raise VuError("%s: %s knows no option %s" % (path, source, option), True)
            start = len(out)
            out += program.code + bytes(-len(program.code) % 16)
            at = {"vu1_entry_" + name: start for name in names}
            at.update({"vu1_end_" + name: len(out) for name in names})
            at.update({label: start + pc * 8 for label, pc in program.labels.items() if label.startswith("vu1_")})
            for label, place in at.items():
                if label in self.labels:
                    raise VuError("%s: %s stands twice" % (path, label), True)
                self.labels[label] = place
            self.programs.append((start, names[0], program))
            self.files += [name for name in program.files if name not in self.files]
        self.labels["vu1_end_UCODE_END"] = len(out)
        self.code = bytes(out)

    def place(self, offset):
        """What the byte at `offset` belongs to: the program, the offset in it and the source line."""
        start, name, program = max((row for row in self.programs if row[0] <= offset), key=lambda row: row[0])
        pc = (offset - start) // 8
        where = "%s:%d" % program.places[pc] if pc < len(program.places) else "the fill behind it"
        return "%s + 0x%x, %s" % (name, offset - start, where)

    def difference(self, other):
        """None when `other` holds the same bytes, else a line that names the first program that differs."""
        if other == self.code:
            return None
        at = next((i for i, (a, b) in enumerate(zip(self.code, other)) if a != b), min(len(self.code), len(other)))
        if at >= len(self.code):
            return "%d bytes, where retail has %d" % (len(self.code), len(other))
        return "%s (byte 0x%x of %d)" % (self.place(at), at, len(self.code))


def is_programs(path):
    return os.path.basename(str(path)) == "programs.tsv"


def sources(path):
    """Every file the programs file `path` names, itself first; the files these include are not followed."""
    return [path] + sorted({os.path.join(os.path.dirname(path), row[0]) for row in program_rows(path)})


# ------------------------------------------------------------------------------------------------- the object file

def object_file(code, symbol=SYMBOL):
    """A relocatable little-endian MIPS object: `code` in .data, aligned to 128, with one global symbol at its start."""
    names, sections = b"\0", []

    def section(name, kind, flags, data, link=0, info=0, align=1, size=0):
        nonlocal names
        sections.append((len(names), kind, flags, data, link, info, align, size))
        names += name.encode() + b"\0"

    strings = b"\0" + symbol.encode() + b"\0"
    symbols = bytes(16) + struct.pack("<IIIBBH", 1, 0, len(code), 1 << 4 | 1, 0, 1)       # global, object, section 1
    section(".data", 1, 3, code, align=ALIGNMENT)
    section(".symtab", 2, 0, symbols, link=3, info=1, align=4, size=16)
    section(".strtab", 3, 0, strings)
    section(".shstrtab", 3, 0, b"")
    out, headers = bytearray(52), [bytes(40)]
    for name, kind, flags, data, link, info, align, size in sections:
        data = data or names
        out += bytes(-len(out) % align)
        headers.append(struct.pack("<10I", name, kind, flags, 0, len(out), len(data), link, info, align, size))
        out += data
    out += bytes(-len(out) % 4)
    # e_flags of the EE's objects: -mips3 code for the R5900, 32-bit addresses in 64-bit registers
    out[:52] = b"\x7fELF\x01\x01\x01" + bytes(9) + struct.pack("<HHIIIIIHHHHHH", 1, 8, 1, 0, 0, len(out), 0x20924001, 52,
                                                               0, 0, 40, len(headers), len(headers) - 1)
    return bytes(out) + b"".join(headers)


def retail_code(path, size):
    """`size` bytes of the executable at the microcode's address."""
    with open(path, "rb") as handle:
        data = handle.read()
    table, count = struct.unpack_from("<I", data, 28)[0], struct.unpack_from("<H", data, 44)[0]
    for i in range(count):
        kind, offset, address, _, held = struct.unpack_from("<IIIII", data, table + 32 * i)
        if kind == 1 and address <= ADDRESS < address + held:
            return data[offset + ADDRESS - address:][:size]
    raise VuError("%s has nothing at 0x%x" % (path, ADDRESS), True)


def difference(path, elf):
    """Where the image of the programs file `path` differs from the executable, "" when it does not."""
    try:
        image = Image(path)
        return image.difference(retail_code(elf, len(image.code))) or ""
    except (OSError, VuError) as error:
        return str(error.args[0])


def main():
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("source", help="a programs file, or one .vsm file")
    parser.add_argument("-o", "--output")
    parser.add_argument("-D", dest="options", action="append", default=[], metavar="OPTION")
    parser.add_argument("--labels", action="store_true")
    parser.add_argument("--compare", metavar="ELF")
    args = parser.parse_args()
    try:
        if args.source.endswith(".vsm"):
            out = Program(args.source, args.options).code
        else:
            image = Image(args.source)
            out = object_file(image.code)
            if args.labels:
                print("\n".join("%6d %s" % (at, label) for label, at in sorted(image.labels.items(), key=lambda x: x[1])))
            if args.compare:
                difference = image.difference(retail_code(args.compare, len(image.code)))
                if difference:
                    raise VuError("differs from the executable at " + difference, True)
                print("vuasm: all %d bytes are the executable's" % len(image.code))
        if args.output:
            with open(args.output, "wb") as handle:
                handle.write(out)
    except VuError as error:
        sys.exit("vuasm: %s" % error.args[0])


if __name__ == "__main__":
    main()
