# Asm-body matches

**Asm bodies are not kept in the repository (owner decision).** An asm body is a function's retail instructions
wrapped in an MWCC `asm` function. It recovers no source, no types and no behaviour, and it is the retail code as
text, which the repository does not publish ([assets rule](../../CLAUDE.md#hard-rules)). No matched or decompiled
figure counts one.

The retail instructions of any function are in `asm/<name>.s`, which `tools/split.py` generates from your own
executable. `asm/` is gitignored; `make check` and `make asm` write it when it is missing or stale.

## An `asm` function the original was written as

Where the original source itself is an MWCC `asm` function, as some of the compiler's own runtime is, the
function is written that way and approved with an `asm-function` row in `config/source-approvals.tsv`
([source approvals](source-approvals.md)). The evidence has to show the original was written in
assembly, as for a [hand-written assembly source](assembly-sources.md). An approved one counts with the
hand-written assembly sources; one without a row is an asm body, as below. A Sony EE GCC whole-file unit holds
its approved assembly function as a file-scope `__asm__` block instead, under the same row
([the approval rule](source-approvals.md#the-approval-rule)); without the row that function is `unapproved`.

## If an asm body appears in `src/`

It does not pass review. The tools still recognise one by its **content** (an
`asm void NAME(void) { … }` definition, with or without `#pragma optimization_level 0`, wherever the
file lives): `make check` files it under the `asm-body` category, `tools/progress.py` reports it on a
line of its own (`code_bytes.asm_body` / `functions_asm_body`), and no decompiled, verified or matched
figure counts it. An asm body reproduces whatever bytes its symbol extent covers, so it "matches" even
when the extent is wrong; that is one more reason it proves nothing.

An **inline `asm` statement inside a C/C++ function** (an `asm { sync }` fence, a `.word` for an
instruction the compiler rejects) is different: the function is recovered C. It needs a comment at the
statement saying why that instruction has no C spelling and what was tried.

## Generating one for local study

```sh
python3 tools/asm_body_gen.py FUN_XXXXXXXX -o <a scratch folder outside the repository>/FUN_XXXXXXXX.c
```

The generator reads the retail bytes, disassembles them with `objdump -M no-aliases` (canonical
mnemonics) and writes an `asm void NAME(void) { ... }` body with labels for in-function branch targets,
`extern` declarations and symbols for `jal`/`j` targets (so relocations are recorded), and
`#pragma optimization_level 0`. It shows how MWCC's assembler treats a sequence; the notes below were measured that way.

## What the pinned assembler does to an asm body (all measured)

* **Optimizer**: without `#pragma optimization_level 0` the compiler propagates constants across
  instructions (`addiu v1,v0,K; sw a3,4(v1)` becomes `sw a3,K+4(v0)`) and deletes a duplicated
  instruction; `peephole off` alone is not enough.
* **Pseudo-instructions** expand differently: `li`/`move` use `addi`/`addu`, so the body must use `addiu`,
  `daddu` and so on (the generator's `no-aliases` output does); `jalr rs` needs `jalr ra,rs`,
  `syscall` needs an operand.
* **Rejected or mis-encoded mnemonics** are emitted as `.word 0x........ /* mnemonic */`: `break` and the
  trap family, `div`/`divu`/`div1`/`divu1` (the assembler inserts a hazard `mflo zero`), `madd` family,
  `c1`, `dli`/`dla`, `cvt.*`/`trunc.*`/`round.*`/`floor.*`/`ceil.*`, and any `mfc0`/`mtc0` with a named
  coprocessor-0 register. The delay slot after a raw jump is also raw.
* **Jumps and branches** to an address that has no symbol, or to a label inside the same function with
  `j`, are raw words (a section-relative relocation would resolve to the function start). The layout is
  identical to retail, so the literal target is correct.
* **Jump tables** are supported. A function that owns a `switch` table gets one `const char *const NAME_jtblN[]`
  array per table in `config/SLUS-20836/jumptables.txt`, each entry `(const char *)NAME + offset`. The pinned compiler emits that as a
  `.rodata` section whose entries are relocations against the function symbol, which is the shape of a compiler-generated `switch`
  table, so `tools/verify.py` and `tools/linkgen.py` accept it. Two measured details: `(unsigned)NAME + k` is an "illegal constant
  expression" (only the pointer sum is accepted), and tables must be emitted in ascending address order (the checker pairs sections
  with recorded tables by order; `jumptables.txt` lists some functions' tables descending). A table entry that leaves the function
  is rejected by the generator.
