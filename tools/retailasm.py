"""retailasm.py — a retail function as symbolic assembly.

`disassemble` reads the image's words with objdump, and `asm_for` prints one function's from them with
names in place of addresses: a call names its target, a branch a local label, and a `lui` pair or a `$gp`
displacement the object it reaches (`%hi(SYM)`, `%lo(SYM)`, `%gp_rel(SYM)`). tools/target_asm.py builds
objdiff's target objects from it; tools/jumptables.py reads the
instruction table and the address rule.
"""
import os
import re
import struct
import subprocess
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import cc  # noqa: E402
import project  # noqa: E402

VADDR_BASE, FILE_BASE = project.IMAGE["start"], project.IMAGE["file_offset"]


def load_symbols(path):
    out = []
    for ln in open(path):
        if ln.startswith("#") or not ln.strip():
            continue
        p = ln.split()
        out.append((int(p[0], 16), int(p[1], 16), p[2]))
    return out


def disassemble(img, lo, hi):
    """{va: (mnemonic, operands, word)} over the whole code range in one pass.

    `-z` (--disassemble-zeroes) is required: without it objdump elides every run of
    four or more zero words as `...`, those addresses never reach the table, and any
    function containing a nop block looks truncated (it is skipped as "missing").
    """
    binpath = os.path.join(cc.scratch_dir(), "retailasm.bin")
    open(binpath, "wb").write(img[lo - VADDR_BASE + FILE_BASE:hi - VADDR_BASE + FILE_BASE])
    out = subprocess.run(["mipsel-linux-gnu-objdump", "-D", "-z", "-b", "binary",
                          "-m", "mips:5900", "-EL", "--adjust-vma", hex(lo),
                          binpath], capture_output=True, text=True).stdout
    table = {}
    for ln in out.splitlines():
        m = re.match(r"^\s*([0-9a-f]+):\s+([0-9a-f]{8})\s+(\S+)\s*(.*)$", ln)
        if m:
            table[int(m.group(1), 16)] = (m.group(3), m.group(4).strip(),
                                          int(m.group(2), 16))
    return table


def imm(tok):
    """Parse an immediate operand ('0x57', '-8392', '8936')."""
    tok = tok.strip().rstrip(",")
    try:
        return int(tok, 0)
    except ValueError:
        return None


def eff_addr(hi, off, is_addiu):
    """Effective address of a `lui`/`addiu`-or-`ori` pair.

    objdump prints an `addiu` immediate already sign-extended (`-24064`) but an
    `ori` immediate as the raw 16-bit value (`0x52b0`, and 0xa200 for what is really
    -24064). Applying the sign correction to both shifts every address whose `%lo` half has
    bit 15 set down by 0x10000, silently misnaming half the globals.
    """
    if is_addiu:
        return (hi << 16) + off
    return (hi << 16) + (off & 0xFFFF)


REGS = ("zero", "at", "v0", "v1", "a0", "a1", "a2", "a3", "t0", "t1", "t2", "t3",
        "t4", "t5", "t6", "t7", "s0", "s1", "s2", "s3", "s4", "s5", "s6", "s7",
        "t8", "t9", "k0", "k1", "gp", "sp", "fp", "s8", "ra")
REG_RE = re.compile(r"\b(" + "|".join(REGS) + r")\b")
BRANCH = re.compile(r"^(b|bal|beq|bne|blez|bgtz|bltz|bgez|bltzal|bgezal)")
# instructions whose last operand is a memory reference, i.e. the ones a `lui`/`%hi`
# pair (or a `gp` displacement) can complete.
LOADS = ("lw", "lb", "lbu", "lh", "lhu", "sw", "sb", "sh", "lwc1",
         "swc1", "ld", "sd", "lq", "sq", "lwl", "lwr", "swl", "swr")

# opcodes that do not write a GPR (stores, branches/jumps, hi/lo and cop moves).
# Everything else writes its first operand, which is what invalidates a tracked
# `lui` high half. `move` is `addu rd,rs,zero` and is caught as an ordinary write.
_NO_DST = re.compile(
    r"^(s[bwdhql]|sq|sw[lr]|s[dw]c[01]|b|j|jr|jalr|mult|multu|div|divu|nop|syscall|"
    r"break|sync|cache|pref|eret|tlb|mtc|ctc|mthi|mtlo|lwc[23]|swc[23]|gt|ge|lt|le|eq)\b")


def _written_reg(mn, ops):
    """The GPR an instruction writes (its first operand), or None."""
    if _NO_DST.match(mn) or not ops:
        return None
    first = ops.split(",", 1)[0].strip()
    return first if first.startswith("$") else None


def _reg_use_offset(mn, ops, reg):
    """The numeric displacement/addend for `reg`, or (None, None).

    Returns `(off, "base")` for a load/store `off($reg)` and `(off, "addiu")` for a
    `$reg,$reg,off` address completion. A *symbolic* displacement (`%lo(...)`,
    `%gp_rel(...)`) already carries its address, so it is reported as `(None, form)`
    only when it does not name `reg` at all.
    """
    if mn in LOADS and ops.endswith("(%s)" % reg):
        disp = ops.rsplit(",", 1)[-1][:-len("(%s)" % reg)].strip()
        try:
            return int(disp, 0), "base"
        except ValueError:
            return None, None
    if mn in ("addiu", "ori") and "," in ops:
        p = [x.strip() for x in ops.split(",")]
        if len(p) == 3 and p[0] == reg and p[1] == reg:
            try:
                return int(p[2], 0), "addiu"
            except ValueError:
                return None, None
    return None, None


def load_gp(elf):
    """gp from the ELF's `.reginfo` (`verify.reginfo_gp` owns the parse)."""
    import verify
    return verify.reginfo_gp(elf)


def load_bounds(elf):
    """(lo, hi) of the loadable image, from the ELF program headers.

    The relinked section is only 0x100000..0x554b00, but the globals the C
    references run to the first PT_LOAD's memsz (0x58d280): `.sbss` starts at
    0x554b00.
    """
    img = open(elf, "rb").read()
    phoff, = struct.unpack_from("<I", img, 0x1C)
    phentsize, phnum = struct.unpack_from("<HH", img, 0x2A)
    lo, hi = None, 0
    for i in range(phnum):
        o = phoff + i * phentsize
        if struct.unpack_from("<I", img, o)[0] != 1:          # PT_LOAD
            continue
        vaddr, = struct.unpack_from("<I", img, o + 8)
        memsz, = struct.unpack_from("<I", img, o + 20)
        lo = vaddr if lo is None else min(lo, vaddr)
        hi = max(hi, vaddr + memsz)
    return lo, hi


def asm_for(va, name, size, table, names_by_va, bounds=None, gp=None):
    """The assembly text of one function: `glabel NAME`, a line per word
    (`/* <offset> <address> <word> */ mnemonic operands`), `endlabel NAME`.

    `table` is what `disassemble` returned for a range that holds the function and `names_by_va` the
    symbols. An address without a symbol is named `DAT_<address>`. `gp` (`load_gp`) turns a small-data
    access or address into `%gp_rel(GPR_<address>)`; without it the displacement stays a number.
    """
    lo_bound, hi_bound = bounds or (VADDR_BASE, project.SECTIONS["end"])
    labels = {}
    ins = []
    for i in range(size // 4):
        a = va + 4 * i
        mn, ops, word = table[a]
        op = word >> 26
        if op in (2, 3):                                    # j / jal
            tgt = ((word & 0x3FFFFFF) << 2) | (a & 0xF0000000)
            ops = names_by_va.get(tgt) or ("func_%08X" % tgt)
        elif BRANCH.match(mn):                              # pc-relative branch
            off = word & 0xFFFF
            if off & 0x8000:
                off -= 0x10000
            tgt = a + 4 + 4 * off
            labels.setdefault(tgt, ".L%08X" % (tgt & 0xFFFFFF))
            ops = (ops.rsplit(",", 1)[0] + "," if "," in ops else "") + labels[tgt]
        ops = REG_RE.sub(r"$\1", ops)
        ins.append([a, mn, ops, word])

    def sym_for(addr):
        return names_by_va.get(addr) or ("DAT_%08x" % addr)

    # A register loaded by `lui $r,HIGH` keeps that high half until it is written again, so every
    # load, store or address completion through it, across branches too, adds the `%lo` of an object.
    hi_by_reg = {}
    for i, (a, mn, ops, word) in enumerate(ins):
        if mn == "lui" and "," in ops:
            dst, high = [x.strip() for x in ops.split(",", 1)]
            try:
                hi = int(high, 0)
            except ValueError:
                hi = None
            if hi is not None:
                # Name the object from the first use while the register is intact. The completion
                # `addiu $dst,$dst,lo` itself writes dst, so it is recognised before the test for
                # a write that ends the lifetime.
                sym, use, form = None, None, None
                for j in range(i + 1, len(ins)):
                    mn2, ops2 = ins[j][1], ins[j][2]
                    addr = None
                    if mn2 in LOADS and ops2.endswith("(%s)" % dst):
                        base_off = ops2.rsplit(",", 1)[-1][:-len("(%s)" % dst)]
                        try:
                            off = int(base_off, 0)
                        except ValueError:
                            break
                        # a load displacement is already sign-extended by objdump
                        addr, form = (hi << 16) + off, "base"
                    elif mn2 in ("addiu", "ori") and "," in ops2:
                        p = [x.strip() for x in ops2.split(",")]
                        if len(p) == 3 and p[0] == dst and p[1] == dst:
                            try:
                                off = int(p[2], 0)
                            except ValueError:
                                break
                            addr = eff_addr(hi, off, mn2 == "addiu")
                            form = "addiu"
                        elif _written_reg(mn2, ops2) == dst:
                            break
                    elif _written_reg(mn2, ops2) == dst:
                        # `addu $dst,$dst,$idx` keeps the high half — the classic
                        # `lui; addu; lw %lo($dst)` jump-table base — so keep looking.
                        p = [x.strip() for x in ops2.split(",")]
                        if mn2 in ("add", "addu", "daddu") and len(p) == 3 \
                                and p[0] == dst and p[1] == dst:
                            continue
                        break
                    if addr is None:
                        continue
                    if lo_bound <= addr < hi_bound:
                        sym, use = sym_for(addr), j
                    break
                if sym is not None:
                    ins[i][2] = "%s, %%hi(%s)" % (dst, sym)
                    mn2, ops2 = ins[use][1], ins[use][2]
                    if form == "base":
                        ins[use][2] = (ops2.rsplit(",", 1)[0]
                                       + ",%%lo(%s)(%s)" % (sym, dst))
                    else:
                        p = [x.strip() for x in ops2.split(",")]
                        ins[use][2] = "%s, %s, %%lo(%s)" % (p[0], p[1], sym)
                    hi_by_reg[dst] = hi
                continue
        # any later use of a still-live `lui` register completes a `%lo`
        for reg, hi in hi_by_reg.items():
            off, form = _reg_use_offset(mn, ops, reg)
            if off is None:
                continue
            addr = (hi << 16) + off if form == "base" else eff_addr(hi, off, mn == "addiu")
            if not (lo_bound <= addr < hi_bound):
                continue
            sym = sym_for(addr)
            if form == "base":
                ins[i][2] = ops.rsplit(",", 1)[0] + ",%%lo(%s)(%s)" % (sym, reg)
            else:
                p = [x.strip() for x in ops.split(",")]
                ins[i][2] = "%s, %s, %%lo(%s)" % (p[0], p[1], sym)
        d = _written_reg(mn, ops)
        if d is not None:
            hi_by_reg.pop(d, None)

    if gp:
        # `lbu $v1,-32476($gp)` is a small-data access: the displacement is `symbol - gp`. The name
        # is `GPR_<addr>`, not `DAT_<addr>`, because it carries the addressing mode.
        for i, (a, mn, ops, word) in enumerate(ins):
            if mn not in LOADS or not ops.endswith("($gp)"):
                continue
            head, _, disp = ops[:-len("($gp)")].rpartition(",")
            try:
                addr = gp + int(disp.strip(), 0)
            except ValueError:
                continue
            if not (lo_bound <= addr < hi_bound):
                continue
            ins[i][2] = "%s,%%gp_rel(GPR_%08x)($gp)" % (head, addr)

        # `addiu $a3,$gp,-31940` computes a small-data object's address.
        for i, (a, mn, ops, word) in enumerate(ins):
            if mn not in ("addiu", "addi", "daddiu", "daddi"):
                continue
            parts = [x.strip() for x in ops.split(",")]
            if len(parts) != 3 or parts[1] != "$gp":
                continue
            try:
                addr = gp + int(parts[2], 0)
            except ValueError:
                continue
            if not (lo_bound <= addr < hi_bound):
                continue
            ins[i][2] = "%s,$gp,%%gp_rel(GPR_%08x)" % (parts[0], addr)

    out = [".set noat", ".set noreorder", "", "glabel %s" % name]
    for a, mn, ops, word in ins:
        if a in labels:
            out.append("%s:" % labels[a])
        out.append("/* %06X %08X %08X */  %-8s %s" % (a - VADDR_BASE, a, word, mn, ops))
    out.append("endlabel %s" % name)
    return "\n".join(out) + "\n"
