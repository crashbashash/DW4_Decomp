#!/usr/bin/env python3
"""
lua_decompile.py — Lua 4.0.1 bytecode decompiler for Digimon World 4.

Produces readable Lua source from the compiled chunks inside NDMW.AFS.

Instruction layout (verified against reference Lua 4.0.1):
    OP(6) | B(9 bits @6) | A(17 bits @15)
    GETARG_U = ins >> 6          GETARG_S = (ins>>6) - (2^25 - 1)
    GETARG_B = (ins>>6) & 0x1ff  GETARG_A = ins >> 15

Lua 4.0.1 semantics (retail evidence::
  * OP_CALL: A = stack position of function, B = nresults.
  * OP_PUSHSELF: pops receiver, pushes [method, receiver].
  * Jump target = pc + 1 + s, including numeric-for branches.
  * JMPT/JMPF pop a value and jump when it is true/false; a comparison jump
    pops two and jumps when the comparison holds.  `and` and `or` in a
    condition are such jumps to the false and to the true side.  JMPONT and
    JMPONF, which keep the value (`x = a or b`), never occur in the scripts.
  * Local variable names are stripped (nlocvars == 0); synthetic names used.

Usage:
  python3 lua_decompile.py NDMW.AFS --out DIR [--entry N]
"""
import struct
import sys
import os
from collections import defaultdict

import lua_names

SIZE_OP = 6
SIZE_B = 9
MAXARG_S = (1 << 25) - 1

OPCODES = [
    "OP_END", "OP_RETURN", "OP_CALL", "OP_TAILCALL", "OP_PUSHNIL", "OP_POP",
    "OP_PUSHINT", "OP_PUSHSTRING", "OP_PUSHNUM", "OP_PUSHNEGNUM",
    "OP_PUSHUPVALUE", "OP_GETLOCAL", "OP_GETGLOBAL", "OP_GETTABLE",
    "OP_GETDOTTED", "OP_GETINDEXED", "OP_PUSHSELF", "OP_CREATETABLE",
    "OP_SETLOCAL", "OP_SETGLOBAL", "OP_SETTABLE", "OP_SETLIST", "OP_SETMAP",
    "OP_ADD", "OP_ADDI", "OP_SUB", "OP_MULT", "OP_DIV", "OP_POW",
    "OP_CONCAT", "OP_MINUS", "OP_NOT", "OP_JMPNE", "OP_JMPEQ", "OP_JMPLT",
    "OP_JMPLE", "OP_JMPGT", "OP_JMPGE", "OP_JMPT", "OP_JMPF", "OP_JMPONT",
    "OP_JMPONF", "OP_JMP", "OP_PUSHNILJMP", "OP_FORPREP", "OP_FORLOOP",
    "OP_LFORPREP", "OP_LFORLOOP", "OP_CLOSURE",
]
OP = {n: i for i, n in enumerate(OPCODES)}

CMP_JUMPS = {OP['OP_JMPNE'], OP['OP_JMPEQ'], OP['OP_JMPLT'],
             OP['OP_JMPLE'], OP['OP_JMPGT'], OP['OP_JMPGE']}
COND_JUMPS = CMP_JUMPS | {OP['OP_JMPT'], OP['OP_JMPF']}

# A comparison jumps when it holds. As `a == b and ...` it skips on the
# opposite (CMP_INV), as `a == b or ...` it goes on to the body (CMP).
CMP = {
    OP['OP_JMPNE']: '~=', OP['OP_JMPEQ']: '==', OP['OP_JMPLT']: '<',
    OP['OP_JMPLE']: '<=', OP['OP_JMPGT']: '>', OP['OP_JMPGE']: '>=',
}
CMP_INV = {
    OP['OP_JMPNE']: '==', OP['OP_JMPEQ']: '~=', OP['OP_JMPLT']: '>=',
    OP['OP_JMPLE']: '>', OP['OP_JMPGT']: '<=', OP['OP_JMPGE']: '<',
}

BINOPS = {
    OP['OP_ADD']: '+', OP['OP_ADDI']: '+', OP['OP_SUB']: '-',
    OP['OP_MULT']: '*', OP['OP_DIV']: '/', OP['OP_POW']: '^',
}


# ---------------------------------------------------------------- parser

class ChunkReader:
    def __init__(self, data, off):
        self.data = data
        self.pos = off

    def u8(self):
        v = self.data[self.pos]; self.pos += 1; return v

    def u32(self):
        v = struct.unpack_from("<I", self.data, self.pos)[0]; self.pos += 4; return v

    def i32(self):
        v = struct.unpack_from("<i", self.data, self.pos)[0]; self.pos += 4; return v

    def f64(self):
        v = struct.unpack_from("<d", self.data, self.pos)[0]; self.pos += 8; return v

    def read_string(self):
        n = self.u32()
        if n == 0:
            return None
        raw = self.data[self.pos:self.pos + n]
        self.pos += n
        return raw.rstrip(b"\x00").decode("latin1", "replace")


def parse_function(c):
    source = c.read_string()
    line_defined = c.i32()
    numparams = c.i32()
    is_vararg = c.u8()
    maxstack = c.i32()
    nloc = c.i32()
    locals_ = []
    for _ in range(nloc):
        varname = c.read_string()
        startpc = c.i32()
        endpc = c.i32()
        locals_.append((varname, startpc, endpc))
    nlines = c.i32()
    lineinfo = [c.i32() for _ in range(nlines)]
    nkstr = c.i32()
    kstr = [c.read_string() for _ in range(nkstr)]
    nknum = c.i32()
    knum = [c.f64() for _ in range(nknum)]
    nkproto = c.i32()
    kproto = [parse_function(c) for _ in range(nkproto)]
    ncode = c.i32()
    code = [c.u32() for _ in range(ncode)]
    return {
        "source": source, "lineDefined": line_defined, "numparams": numparams,
        "is_vararg": is_vararg, "maxstack": maxstack, "locals": locals_,
        "lineinfo": lineinfo, "kstr": kstr, "knum": knum, "kproto": kproto,
        "code": code,
    }


def parse_chunk(data, off):
    c = ChunkReader(data, off)
    assert c.u8() == 0x1B
    assert bytes([c.u8(), c.u8(), c.u8()]) == b"Lua"
    version = c.u8()
    endian = c.u8()
    for _ in range(7):
        c.u8()
    c.f64()
    main = parse_function(c)
    return main, c.pos - off


# ---------------------------------------------------------------- rendering

PREC = {'or': 1, 'and': 2, 'compare': 3, 'concat': 4, 'add': 5,
        'mul': 6, 'unary': 7, 'pow': 8, 'atom': 100}


def quote(s):
    """A string constant as Lua text. The game's own text is Shift-JIS and is
    written as the signs it stands for; bytes that are none are escaped."""
    raw = s.encode("latin1")
    try:
        text = raw.decode("cp932")
        if text.encode("cp932") != raw:
            raise ValueError
    except ValueError:
        text = "".join(chr(b) if b < 0x80 else f"\\{b:03d}" for b in raw.replace(b"\\", b"\\\\"))
    else:
        text = text.replace("\\", "\\\\")
    return '"' + text.replace('"', '\\"').replace("\n", "\\n") + '"'


def luac_text(text):
    """Text of quote() for luac: Shift-JIS signs as escaped bytes, because the
    second byte of some is a backslash."""
    return "".join(c if c < "\x80" else "".join(f"\\{b:03d}" for b in c.encode("cp932")) for c in text)


def render(expr):
    kind = expr[0]
    if kind == 'const':
        v = expr[1]
        if v is None:
            return 'nil'
        if isinstance(v, float):
            if v == int(v) and abs(v) < 1e15:
                return str(int(v))
            return repr(v)
        return str(v)
    if kind == 'string':
        return quote(expr[1])
    if kind == 'local':
        return expr[1]
    if kind == 'global':
        return expr[1]
    if kind == 'index':
        return render(expr[1]) + '[' + render(expr[2]) + ']'
    if kind == 'dot':
        return render(expr[1]) + '.' + expr[2]
    if kind == 'binop':
        op, l, r = expr[1], expr[2], expr[3]
        lp = prec_of_op(op)
        rp = lp if op in ('..', '^') else lp + 1
        return f"{render_with(l, lp)} {op} {render_with(r, rp)}"
    if kind == 'unop':
        op, operand = expr[1], expr[2]
        return op + " " + render_with(operand, PREC['unary']) if op == 'not' \
            else op + render_with(operand, PREC['unary'])
    if kind == 'call':
        func, args = expr[1], expr[2]
        return render_with(func, PREC['atom']) + '(' + ', '.join(render(a) for a in args) + ')'
    if kind == 'method':
        recv, name, args = expr[1], expr[2], expr[3]
        return render_with(recv, PREC['atom']) + ':' + name + '(' + ', '.join(render(a) for a in args) + ')'
    if kind == 'table':
        array, hash_ = expr[1], expr[2]
        # Lua 4 separates a constructor's list part from its record part with `;`
        parts = [', '.join(render(a) for a in array),
                 ', '.join(f"[{render(k)}] = {render(v)}" for k, v in hash_)]
        return '{' + '; '.join(p for p in parts if p) + '}'
    if kind == 'func':
        return expr[1]
    if kind == 'vararg':
        return '...'
    return '???'


def render_with(expr, min_prec):
    s = render(expr)
    if prec_of(expr) < min_prec:
        return '(' + s + ')'
    return s


def prec_of(expr):
    kind = expr[0]
    if kind == 'binop':
        return prec_of_op(expr[1])
    if kind == 'unop':
        return PREC['unary']
    if kind == 'func':
        return 0  # always parenthesise anonymous functions in call position
    return PREC['atom']


def prec_of_op(op):
    if op == 'or':
        return PREC['or']
    if op == 'and':
        return PREC['and']
    if op in ('~=', '==', '<', '>', '<=', '>='):
        return PREC['compare']
    if op == '..':
        return PREC['concat']
    if op in ('+', '-'):
        return PREC['add']
    if op in ('*', '/'):
        return PREC['mul']
    if op == '^':
        return PREC['pow']
    return PREC['atom']


# ---------------------------------------------------------------- decompiler

class Decompiler:
    def __init__(self, fn, names=None, analyze=False):
        self.code = fn['code']
        self.kstr = fn['kstr']
        self.knum = fn['knum']
        self.kproto = fn['kproto']
        self.nparams = fn['numparams']
        self.is_vararg = fn['is_vararg']
        self.names = names or {}
        self.analyze = analyze
        self.evidence = defaultdict(set)  # slot -> {usage signature}
        self._for_depth = 0
        self._loops = []  # for each loop around the statement, where it ends
        self.stack = []
        self.stmts = []
        self._pc = 0

    # -- locals --
    # A local is rendered ('local', name, key): `key` identifies the binding
    # the slot holds at that point, so names can follow bindings rather than
    # slots (one slot is reused by unrelated locals in sibling blocks):
    #   ('param', slot)            a parameter
    #   ('vararg', slot)           a vararg function's `arg` table
    #   ('for', slot, depth)       a numeric-for control variable
    #   ('ctl', slot)              a numeric-for limit/step slot
    #   ('init', slot, sig)        a local whose initial value has summary `sig`
    #   ('unbound', slot)          a slot the stack model does not cover
    # Stack placeholders that stand for the binding itself carry a fourth
    # element, so a copied local (`local b = a`) is not mistaken for one.
    def local(self, idx):
        """The slot's synthetic name."""
        if idx < self.nparams:
            return f"arg_{idx}"
        if self.is_vararg and idx == self.nparams:
            return "arg"  # Lua 4 binds a vararg function's extra arguments to `arg`
        return f"local_{idx}"

    def name_of(self, key):
        return self.names.get(key) or self.local(key[1])

    def binding(self, idx):
        if self.is_vararg and idx == self.nparams:
            return ('vararg', idx)
        entry = self.stack[idx] if idx < len(self.stack) else None
        if entry is None:
            return ('unbound', idx)
        if entry[0] == 'local' and len(entry) == 4:
            return entry[2]
        return ('init', idx, self.sig(entry))

    def ref(self, idx):
        """The expression for a read or write of slot idx."""
        key = self.binding(idx)
        if self.analyze:
            self.evidence[key].add(('ref',))
        return ('local', self.name_of(key), key)

    def placeholder(self, key):
        return ('local', self.name_of(key), key, 'binding')

    # -- usage evidence for local naming (first pass only) --
    def _note(self, expr, *usage):
        if self.analyze and expr[0] == 'local':
            self.evidence[expr[2]].add(usage)

    def sig(self, expr):
        """Hashable summary of an expression, for naming evidence."""
        kind = expr[0]
        if kind == 'const':
            return ('num', expr[1])
        if kind == 'string':
            return ('str', expr[1])
        if kind == 'local':
            return ('local',) + expr[2][:2]
        if kind == 'global':
            return ('global', expr[1])
        if kind in ('call', 'method'):
            args = expr[2] if kind == 'call' else expr[3]
            return ('call', self.callee(expr), tuple(self.sig(a) for a in args))
        if kind == 'func':
            return ('func', next((i for i, p in enumerate(self.kproto) if p is expr[2]), None))
        if kind == 'binop':
            return ('binop', expr[1], self.sig(expr[2]), self.sig(expr[3]))
        if kind == 'unop':
            return ('unop', expr[1], self.sig(expr[2]))
        if kind == 'index':
            return ('index', self.sig(expr[1]), self.sig(expr[2]))
        if kind == 'dot':
            return ('dot', self.sig(expr[1]), expr[2])
        return (kind,)

    def callee(self, expr):
        """`be:FLGisOn`, `:method`, a global function's name, or None."""
        if expr[0] == 'method':
            recv = expr[1]
            return ('be:' if recv == ('global', 'be') else ':') + expr[2]
        func = expr[1]
        if func[0] == 'global':
            return func[1]
        return None

    def s(self, k):
        return ('string', self.kstr[k] if k < len(self.kstr) else f"<str[{k}]>")

    def n(self, k):
        return ('const', self.knum[k] if k < len(self.knum) else 0.0)

    def _jt(self, pc):
        _, _, s, _, _ = self.decode(pc)
        return pc + 1 + s

    def decode(self, pc):
        ins = self.code[pc]
        op = ins & 0x3F
        u = ins >> 6
        s = u - MAXARG_S
        b = (ins >> 6) & 0x1ff
        a = ins >> 15
        return op, u, s, b, a

    def push(self, e):
        self.stack.append(e)

    def pop(self):
        return self.stack.pop() if self.stack else ('const', None)

    def emit(self, text, lev=0):
        self.stmts.append((lev, text))

    def indent_block(self, stmts, extra):
        return [(lev + extra, t) for lev, t in stmts]

    # ----------------------------------------------------------------
    def decompile(self):
        # the function's parameters occupy the lowest stack slots, then a
        # vararg function's `arg` table
        for i in range(self.nparams):
            self.push(self.placeholder(('param', i)))
        if self.is_vararg:
            self.push(self.placeholder(('vararg', self.nparams)))
        self.collect(0, len(self.code) - 1)  # all but the closing OP_END
        self._declare(len(self.stack))
        return self.stmts

    def _declare(self, base):
        """Emit `local` for every value below `base` that no statement has
        consumed: Lua 4 keeps a local in the stack slot its initial value was
        pushed to, and leaves nothing else on the stack across a statement.
        Called before each statement is emitted, so the declaration lands
        between the statements its value was computed between."""
        for p in range(min(base, len(self.stack))):
            entry = self.stack[p]
            if entry[0] == 'local' and len(entry) == 4:
                continue  # already a binding
            key = ('init', p, self.sig(entry))
            name = self.name_of(key)
            if self.analyze:
                self.evidence[key].add(('ref',))
            self.stmts.append((0, f"local {name}" if entry == ('const', None)
                               else f"local {name} = {render(entry)}"))
            self.stack[p] = self.placeholder(key)

    # ----------------------------------------------------------------
    # Control flow. The compiler (lparser.c, lcode.c) writes an `if` as its
    # tests, the `then` part, and with an `else` a JMP over it. A jump to a
    # place where a JMP is about to be written is threaded: it goes straight
    # to where that JMP goes. So the end of a block has two addresses, its own
    # and, when a JMP follows it, that JMP's target.

    def _is_jmp(self, pc):
        return 0 <= pc < len(self.code) and self.code[pc] & 0x3F == OP['OP_JMP']

    def _place(self, target, end):
        """Where a jump out of a statement lands inside the block that ends
        at `end`: `target` itself, or `end` for a threaded jump."""
        if self._is_jmp(end) and target == self._jt(end):
            return end
        if self._pc < target <= end:
            return target
        if self._is_break(end - 1) and target == self._jt(end - 1):
            return end - 1
        raise ValueError(f"jump at {self._pc} to {target} leaves the block that ends at {end}")

    def _exits(self, after):
        """The places a jump out of the loop that ends before `after` goes to."""
        return {after, self._jt(after)} if self._is_jmp(after) else {after}

    def _is_break(self, pc):
        return bool(self._loops) and self._is_jmp(pc) and self._jt(pc) in self._loops[-1]

    def _loop_body(self, start, end, after):
        self._loops.append(self._exits(after))
        body = self._block(start, end)
        self._loops.pop()
        return body

    def _break(self, pc):
        """A `break` drops the loop's slots before its jump; behind it the
        compiler puts as many back, for the statements that never run."""
        self._declare(len(self.stack))
        self.emit("break")
        if self.code[pc] & 0x3F == OP['OP_POP']:
            if self.code[pc + 2] != (self.code[pc] & ~0x3F) | OP['OP_PUSHNIL']:
                raise ValueError(f"break at {pc} does not restore the stack")
            return pc + 3
        return pc + 1

    def collect(self, start, end):
        """Decompile the statements of [start, end) onto self.stmts."""
        self._pc = start
        statement = start  # where the statement being read begins
        while self._pc < end:
            pc = self._pc
            op = self.code[pc] & 0x3F
            count = len(self.stmts)
            if op in COND_JUMPS:
                self._if_or_while(statement, end)
            elif op == OP['OP_FORPREP']:
                self._num_for()
            elif op == OP['OP_LFORPREP']:
                self._lfor()
            elif self._is_break(pc) or op == OP['OP_POP'] and self._is_break(pc + 1):
                self._pc = self._break(pc)
            elif op == OP['OP_JMP']:
                raise ValueError(f"jump at {pc} belongs to no statement")
            else:
                self._pc = self.step(pc)
            if len(self.stmts) != count or op == OP['OP_POP']:
                statement = self._pc

    def _block(self, start, end):
        """The statements of the inner block [start, end). It sees a copy of
        the stack, and what it leaves there is gone after it."""
        saved = self.stack, self.stmts, self._pc
        self.stack, self.stmts = list(self.stack), []
        self.collect(start, end)
        self._declare(len(self.stack))
        body = self.stmts
        self.stack, self.stmts, self._pc = saved
        return body

    def _pop_test(self, op):
        """Pops a conditional jump's operands: the expression that holds when
        it jumps, and the one that holds when it does not."""
        if op in CMP_JUMPS:
            rhs = self.pop()
            lhs = self.pop()
            self._note(lhs, 'cmp', CMP_INV[op], self.sig(rhs))
            self._note(rhs, 'cmp', CMP_INV[op], self.sig(lhs))
            return ('binop', CMP[op], lhs, rhs), ('binop', CMP_INV[op], lhs, rhs)
        x = self.pop()
        self._note(x, 'test')
        plain, negated = x, ('unop', 'not', x)
        return (plain, negated) if op == OP['OP_JMPT'] else (negated, plain)

    def _if_or_while(self, statement, end):
        first = self._pc
        tests = self._tests(first, end)
        cond = None
        while cond is None:
            # The longest run of tests that makes one condition: what is left
            # of a longer one is the `then` part's own `if`. One test always does.
            last, false = tests[-1][1], self._jt(tests[-1][1])
            labels = {start: i for i, (start, _) in enumerate(tests)}
            true = {last + 1}
            if self._is_jmp(last + 1):  # an empty `then` part
                true.add(self._jt(last + 1))
            cond = self._condition(tests, labels, 0, len(tests) - 1, true, false, True, {})
            if cond is None:
                tests.pop()
        depth = len(self.stack)
        values = []
        for start, jump in tests:
            if start != first:
                self._run_expr(start, jump)
            values.append(self._pop_test(self.code[jump] & 0x3F))
        assert len(self.stack) <= depth
        self._declare(len(self.stack))
        cond = self._join(cond, values)

        self._pc = last
        els = self._place(false, end)
        skip = els - 1
        if skip > last and self._is_jmp(skip) and self._jt(skip) == statement:
            body = self._loop_body(last + 1, skip, els)
            self.emit(f"while {render(cond)} do")
            self.stmts.extend(self.indent_block(body, 1))
            self.emit("end")
            self._pc = els
        elif skip > last and self._is_jmp(skip) and not self._is_break(skip):
            after = els if self._jt(skip) == els else self._place(self._jt(skip), end)
            then_body = self._block(last + 1, skip)
            else_body = self._block(els, after)
            self.emit(f"if {render(cond)} then")
            self.stmts.extend(self.indent_block(then_body, 1))
            if self._is_single_if(else_body):
                self.stmts.append((0, "else" + else_body[0][1]))
                self.stmts.extend(else_body[1:])
            else:
                self.emit("else")
                self.stmts.extend(self.indent_block(else_body, 1))
                self.emit("end")
            self._pc = after
        else:
            body = self._block(last + 1, els)
            self.emit(f"if {render(cond)} then")
            self.stmts.extend(self.indent_block(body, 1))
            self.emit("end")
            self._pc = els

    def _tests(self, first, end):
        """[(start, jump)] of the conditional jump at `first` and of those
        that follow it with nothing but their own operands in between: no
        statement, no local. The first one's operands are on the stack."""
        need = 2 if self.code[first] & 0x3F in CMP_JUMPS else 1
        base = depth = len(self.stack) - need
        tests = [(first, first)]
        start = pc = first + 1
        while pc < end:
            op = self.code[pc] & 0x3F
            if op in COND_JUMPS:
                if depth != base + (2 if op in CMP_JUMPS else 1):
                    break
                tests.append((start, pc))
                start = pc + 1
                depth = base
            else:
                depth = self._expr_depth(pc, depth)
                if depth is None:
                    break
            pc += 1
        return tests

    def _condition(self, tests, labels, i, j, true, false, falls, memo):
        """How tests i..j make one condition: (index, negated) for one test,
        ('and' | 'or', left, right) for several, None when their jumps fit
        none. `true` is the set of places that stand for "it holds", `false`
        the one for "it does not"; `falls` tells which of the two follows the
        last test. A test before the last may also jump to a later test."""
        key = (i, j, frozenset(true), false, falls)
        if key in memo:
            return memo[key]
        memo[key] = found = None
        if i == j:
            target = self._jt(tests[i][1])
            if falls and target == false:
                found = (i, True)
            elif not falls and target in true:
                found = (i, False)
        else:
            for k in range(j - 1, i - 1, -1):
                middle = tests[k + 1][0]
                for word, left in (('and', ({middle}, false, True)), ('or', (true, middle, False))):
                    a = self._condition(tests, labels, i, k, *left, memo)
                    b = a and self._condition(tests, labels, k + 1, j, true, false, falls, memo)
                    if b:
                        found = (word, a, b)
                        break
                if found:
                    break
        memo[key] = found
        return found

    def _join(self, cond, values):
        """The expression of a _condition over the tests' (jump, no jump)
        expressions."""
        if len(cond) == 2:
            return values[cond[0]][cond[1]]
        word, left, right = cond
        return ('binop', word, self._join(left, values), self._join(right, values))

    def _expr_depth(self, pc, depth):
        """Stack depth after instruction pc when it is part of an expression;
        None for an instruction that ends a statement."""
        op, u, s, b, a = self.decode(pc)
        if op in (OP['OP_PUSHINT'], OP['OP_PUSHSTRING'], OP['OP_PUSHNUM'], OP['OP_PUSHNEGNUM'],
                  OP['OP_PUSHUPVALUE'], OP['OP_GETLOCAL'], OP['OP_GETGLOBAL'],
                  OP['OP_PUSHSELF'], OP['OP_CREATETABLE']):
            return depth + 1
        if op == OP['OP_PUSHNIL']:
            return depth + u
        if op in (OP['OP_GETDOTTED'], OP['OP_GETINDEXED'], OP['OP_ADDI'],
                  OP['OP_MINUS'], OP['OP_NOT']):
            return depth
        if op in (OP['OP_GETTABLE'], OP['OP_ADD'], OP['OP_SUB'], OP['OP_MULT'],
                  OP['OP_DIV'], OP['OP_POW']):
            return depth - 1
        if op == OP['OP_CONCAT']:
            return depth - u + 1
        if op == OP['OP_CALL'] and b:
            return a + (1 if b == 255 else b)
        if op == OP['OP_SETLIST']:
            return depth - b
        if op == OP['OP_SETMAP']:
            return depth - 2 * u
        if op == OP['OP_CLOSURE']:
            return depth + 1 - b
        return None

    def _run_expr(self, start, end):
        """Process [start, end) as a pure expression (pushes values, no
        statements emitted)."""
        saved_stmts = self.stmts
        self.stmts = []
        saved_pc = self._pc
        self._pc = start
        while self._pc < end:
            self._pc = self.step(self._pc)
        self.stmts = saved_stmts
        self._pc = saved_pc

    @staticmethod
    def _is_single_if(stmts):
        """Whether the statements are one `if`, so that `else` before it can
        become `elseif`."""
        outer = [text for lev, text in stmts if lev == 0]
        return bool(outer) and outer[0].startswith('if ') and outer.index('end') == len(outer) - 1

    # ----------------------------------------------------------------
    def _num_for(self):
        pc = self._pc
        step = self.pop()
        limit = self.pop()
        init = self.pop()
        self._declare(len(self.stack))
        var_pos = len(self.stack)  # init slot = loop variable index
        var = ('for', var_pos, self._for_depth)
        varname = self.name_of(var)
        if self.analyze:
            self.evidence[var].add(('loop', self.sig(init), self.sig(limit)))
        # keep the three control slots on the stack while the body runs
        self.push(self.placeholder(var))
        self.push(('local', f"{varname}_limit", ('ctl', var_pos + 1), 'binding'))
        self.push(('local', f"{varname}_step", ('ctl', var_pos + 2), 'binding'))
        body_start = pc + 1
        # The exit jump may be threaded past the loop's end, over an `else` that
        # follows it. Pair by the back edge, which also tells nested loops apart.
        pc2 = next((p for p in range(body_start, len(self.code))
                    if (self.code[p] & 0x3F) == OP['OP_FORLOOP'] and
                    self._jt(p) == body_start), None)
        if pc2 is None:
            raise ValueError(f"FORPREP at {pc} has no matching FORLOOP")
        # the body sees the control slots
        self._for_depth += 1
        body = self._loop_body(body_start, pc2, pc2 + 1)
        self._for_depth -= 1
        # drop the three control slots
        self.pop(); self.pop(); self.pop()
        sstep = render(step)
        if sstep == '1':
            self.emit(f"for {varname} = {render(init)}, {render(limit)} do")
        else:
            self.emit(f"for {varname} = {render(init)}, {render(limit)}, {sstep} do")
        self.stmts.extend(self.indent_block(body, 1))
        self.emit("end")
        self._pc = pc2 + 1

    def _lfor(self):
        raise ValueError(f"generic for at {self._pc}: the game's scripts have none")

    # ----------------------------------------------------------------
    def step(self, pc):
        op, u, s, b, a = self.decode(pc)

        if op == OP['OP_END']:
            return pc + 1
        if op == OP['OP_RETURN']:
            # RETURN U returns the values from stack slot U up; the slots
            # below are the function's active locals
            vals = self.stack[u:]
            del self.stack[u:]
            self._declare(u)
            self.emit("return" + (" " + ', '.join(render(v) for v in vals) if vals else ""))
            return pc + 1

        if op in (OP['OP_CALL'], OP['OP_TAILCALL']):
            func_pos = a
            nres = b
            nargs = len(self.stack) - func_pos - 1
            args = [self.pop() for _ in range(nargs)][::-1]
            func = self.pop()
            del self.stack[func_pos:]
            if func[0] == 'method':
                # args[0] is the receiver (self) pushed by PUSHSELF
                call = ('method', func[1], func[2], args[1:])
            else:
                call = ('call', func, args)
            if self.analyze:
                self._note_call(call)
            if nres == 0:
                self._declare(func_pos)
                self.emit(render(call))
            else:
                self.push(call)
            return pc + 1

        if op == OP['OP_PUSHNIL']:
            for _ in range(u):
                self.push(('const', None))
            return pc + 1
        if op == OP['OP_POP']:
            # a block's end drops its locals: any still undeclared were
            # declared but never read
            self._declare(len(self.stack))
            for _ in range(u):
                self.pop()
            return pc + 1
        if op == OP['OP_PUSHINT']:
            self.push(('const', s))
            return pc + 1
        if op == OP['OP_PUSHSTRING']:
            self.push(self.s(u))
            return pc + 1
        if op == OP['OP_PUSHNUM']:
            self.push(self.n(u))
            return pc + 1
        if op == OP['OP_PUSHNEGNUM']:
            self.push(('unop', '-', self.n(u)))
            return pc + 1
        if op == OP['OP_PUSHUPVALUE']:
            self.push(('global', f"upvalue_{u}"))
            return pc + 1
        if op == OP['OP_GETLOCAL']:
            self.push(self.ref(u))
            return pc + 1
        if op == OP['OP_GETGLOBAL']:
            self.push(('global', self.kstr[u]))
            return pc + 1
        if op == OP['OP_GETTABLE']:
            key = self.pop()
            t = self.pop()
            self._note(t, 'indexed')
            self._note(key, 'key', self.sig(t))
            self.push(('index', t, key))
            return pc + 1
        if op == OP['OP_GETDOTTED']:
            t = self.pop()
            self._note(t, 'field', self.kstr[u])
            self.push(('dot', t, self.kstr[u]))
            return pc + 1
        if op == OP['OP_GETINDEXED']:
            t = self.pop()
            key = self.ref(u)
            self._note(t, 'indexed')
            self._note(key, 'key', self.sig(t))
            self.push(('index', t, key))
            return pc + 1
        if op == OP['OP_PUSHSELF']:
            recv = self.pop()
            # PUSHSELF pushes TWO values: the method (function) and the
            # receiver (self argument). Track both so CALL's absolute stack
            # positions stay correct.
            self.push(('method', recv, self.kstr[u], []))
            self.push(recv)
            return pc + 1
        if op == OP['OP_CREATETABLE']:
            self.push(('table', [], []))
            return pc + 1
        if op == OP['OP_SETLOCAL']:
            v = self.pop()
            self._declare(len(self.stack))
            target = self.ref(u)
            self._note(target, 'set', self.sig(v))
            self.emit(f"{target[1]} = {render(v)}")
            return pc + 1
        if op == OP['OP_SETGLOBAL']:
            v = self.pop()
            self._declare(len(self.stack))
            self._note(v, 'stored', ('global', self.kstr[u]))
            self.emit(f"{self.kstr[u]} = {render(v)}")
            return pc + 1
        if op == OP['OP_SETTABLE']:
            v = self.pop()
            key = self.pop()
            t = self.pop()
            self._declare(len(self.stack))
            self._note(t, 'tableset')
            self._note(v, 'stored', self.sig(('index', t, key)))
            self.emit(f"{render(('index', t, key))} = {render(v)}")
            return pc + 1
        if op == OP['OP_SETLIST']:
            # SETLIST A B: the B values on top are the next list items
            vals = [self.pop() for _ in range(b)][::-1]
            self.peek_table()[1].extend(vals)
            return pc + 1
        if op == OP['OP_SETMAP']:
            # SETMAP U: the U key/value pairs on top are record fields
            pairs = []
            for _ in range(u):
                v = self.pop()
                key = self.pop()
                pairs.append((key, v))
            self.peek_table()[2].extend(pairs[::-1])
            return pc + 1
        if op in BINOPS:
            r = ('const', s) if op == OP['OP_ADDI'] else self.pop()
            l = self.pop()
            self._note(l, 'arith', BINOPS[op])
            self._note(r, 'arith', BINOPS[op])
            self.push(('binop', BINOPS[op], l, r))
            return pc + 1
        if op == OP['OP_CONCAT']:
            vals = [self.pop() for _ in range(u)][::-1]
            for v in vals:
                self._note(v, 'concat')
            e = vals[0]
            for v in vals[1:]:
                e = ('binop', '..', e, v)
            self.push(e)
            return pc + 1
        if op == OP['OP_MINUS']:
            self.push(('unop', '-', self.pop()))
            return pc + 1
        if op == OP['OP_NOT']:
            self.push(('unop', 'not', self.pop()))
            return pc + 1

        if op == OP['OP_CLOSURE']:
            # CLOSURE A B: prototype A, closing over the B values on top
            for _ in range(b):
                self.pop()
            proto = self.kproto[a] if a < len(self.kproto) else None
            if proto is None:
                self.push(('func', "function() end", None))
            elif self.analyze:
                # the first pass only needs the prototype, not its text
                self.push(('func', "function() end", proto))
            else:
                self.push(('func', closure_source(proto), proto))
            return pc + 1

        return pc + 1

    def _note_call(self, call):
        """Evidence from a call: a local passed as an argument or called."""
        callee = self.callee(call)
        args = call[2] if call[0] == 'call' else call[3]
        consts = tuple(a[1] if a[0] in ('string', 'const') else None for a in args)
        for i, arg in enumerate(args):
            self._note(arg, 'arg', callee, i, consts)
            if arg[0] == 'binop':
                for side in (arg[2], arg[3]):
                    self._note(side, 'argpart', callee, i, consts)
        if call[0] == 'call':
            self._note(call[1], 'called', len(args))

    def peek_table(self):
        # find the nearest table constructor on the stack (for SETLIST/SETMAP)
        for e in reversed(self.stack):
            if e[0] == 'table':
                return e
        t = ('table', [], [])
        return t

    def _make_call(self, func, args):
        if func[0] == 'method':
            return ('method', func[1], func[2], args)
        return ('call', func, args)


# ----------------------------------------------------------------------

def decompile_function(fn):
    """Decompile one prototype in two passes: the first records how each
    local slot is used, lua_names.infer turns that into names, and the second
    renders with them."""
    probe = Decompiler(fn, analyze=True)
    probe.decompile()
    d = Decompiler(fn, names=lua_names.infer(probe))
    stmts = d.decompile()
    return ["    " * lev + text for lev, text in stmts], d


def closure_source(proto):
    lines, d = decompile_function(proto)
    params = ", ".join([d.name_of(('param', i)) for i in range(proto['numparams'])]
                       + (["..."] if proto['is_vararg'] else []))
    body = "\n".join("    " + line for line in lines)
    return f"function({params})\n" + body + "\nend"


def decompile_function_source(fn):
    return "\n".join(decompile_function(fn)[0])


# ----------------------------------------------------------------------

def main():
    args = [a for a in sys.argv[1:] if not a.startswith("--")]
    flags = [a for a in sys.argv[1:] if a.startswith("--")]
    if not args:
        print(__doc__)
        return
    path = args[0]
    data = open(path, "rb").read()

    out_dir = None
    entry_filter = None
    for f in flags:
        if f.startswith("--out="):
            out_dir = f.split("=", 1)[1]
        if f.startswith("--entry="):
            entry_filter = int(f.split("=", 1)[1])

    if out_dir:
        os.makedirs(out_dir, exist_ok=True)

    # parse AFS
    count = struct.unpack("<I", data[4:8])[0]
    entries = [struct.unpack("<II", data[8 + i * 8: 16 + i * 8]) for i in range(count)]

    total = 0
    for eidx, (off, size) in enumerate(entries):
        if entry_filter is not None and eidx != entry_filter:
            continue
        blob = data[off:off + size]
        i = 0
        chunk_idx = 0
        while True:
            j = blob.find(b"\x1bLua", i)
            if j < 0:
                break
            try:
                main, sz = parse_chunk(blob, j)
            except Exception:
                i = j + 1
                continue
            src = decompile_function_source(main)
            if out_dir:
                edir = os.path.join(out_dir, f"entry_{eidx:04d}")
                os.makedirs(edir, exist_ok=True)
                fname = os.path.join(edir, f"chunk_{chunk_idx:04d}.lua")
                with open(fname, "w", encoding="utf-8") as fh:
                    fh.write(src + "\n")
            else:
                print(f"=== entry {eidx} chunk {chunk_idx} @0x{j:x} ===")
                print(src)
            total += 1
            chunk_idx += 1
            i = j + 1
    print(f"decompiled {total} chunks" + (f" -> {out_dir}" if out_dir else ""))


if __name__ == "__main__":
    main()
