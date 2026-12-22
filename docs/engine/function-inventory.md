# The function inventory: what the denominator counts, and why it can be trusted

`config/SLUS-20836/symbols.txt` is the denominator of every progress number: a function that is not in it
cannot be decompiled, counted or missed. The relink proves every byte, but it proves bytes, not
the inventory: code with no symbol links as a `data` unit of `config/SLUS-20836/layout.txt` and is counted
by nobody. This page states the rules that put a function into the inventory, the reviewed extent
corrections, and the scan that keeps unowned code from growing back. For another version of the game it is the
first thing to get right: a function with a wrong extent cannot match.

## 1. Where the inventory comes from

`tools/split.py --symbols` builds the table in a fixed order from committed inputs and the retail
image alone (no Ghidra session, no objdump), so a replay reproduces `config/SLUS-20836/symbols.txt` bit for bit:

1. **The Ghidra dump** (`data/functions.json`) with the reviewed spans of `data/function-extents.json`.
2. **Extent repairs**: the delay slot Ghidra cut off, the jump-table case bodies it never followed,
   then the reviewed rows of `config/SLUS-20836/extent-overrides.tsv` (section 3).
3. **Promotion rules** (section 2), each one byte-preserving (nothing moves, nothing is invented) and
   overlap-refusing (a candidate inside a function, or whose body would reach a referenced start it
   cannot end before, is left alone). The run prints every rule with its count.
4. **The name overlay** (`config/SLUS-20836/names/`), merged last so promoted functions are named too.

### The instruction model

The rules decide extents from the retail words. The model is three helpers in `tools/split.py`:

- `_code_shaped(word)`: the word is an instruction the EE has (R5900 opcode and function-code
  inventory: no `dmult`, no COP3, no `ll`/`sc`) and a compiler could emit (nothing but the zero
  word writes `$zero`; a `j`/`jal` lands inside the section). Rodata that happens to decode
  rarely survives a whole body of this test; the one shape that did, before the jump-target
  rule, was a string table: a tab or newline byte decodes as `j`, so `"...ect\n"` ended a
  "body" of `daddiu`/`ldr` words (twelve such promotions in `0x4d2448..0x510330`, caught by
  screening every new function for all-printable words).
- `_fresh_start(va)`: nothing falls into `va`: the word before it is padding (a zero that is not
  a conditional branch's or a call's delay slot), or the delay slot of `jr`/`j`/`b`. A `jr v0; nop`
  is a switch dispatch, so what follows it is a case body, never a function.
- `_sweep_extent(va, bound)`: walk forward; the body ends after the delay slot of the first
  transfer that is unconditional **and not jumped over** by an earlier branch of the body:
  `jr ra`, `jr t9`, a `j` that leaves the bound, goes backwards or lands on a frame prologue (a
  tail call). Internal `j`s (EE GCC's long forward jumps) and every PC-relative branch (`b`
  included) extend the body to their target; a body ending in a backward `b` (an idle loop) is
  not recognised, because `b` is also what string bytes most easily decode to. The walk fails (no promotion) when a word is not
  code-shaped, a branch leaves the bound, a fresh frame prologue appears (the walk ran into the
  next function) or no end comes before the bound.

Referenced starts bound every walk (`strong_reference_starts`): `jal`/`j` targets from inside known
functions, code addresses in a *table* of code addresses outside every function (the neighbouring
word is a code address too; a lone coincidence in rodata is not a table, an instruction word that
equals an address is not a reference), and literals the code forms (`lui`/`addiu`). The C++
exception index and tables (`config/SLUS-20836/exceptions.txt`) and the recorded jump tables
(`config/SLUS-20836/jumptables.txt`) hold code pointers that land *inside* bodies, so they are excluded. A
walk that reaches a referenced start is cut there only if it ends cleanly before it; a body with
a switch dispatch owns the data words that point into it (its own jump table).

## 2. The promotion rules

| rule | candidates | shape | evidence | count |
| --- | --- | --- | --- | --- |
| 2 | `LAB_` labels in gaps, referenced by a data word | leaf: exactly one `j`/`jr` end, no frame, every word code-shaped | Ghidra saw it and a table points at it | 1,781 |
| 1 | `LAB_` labels in gaps that open a frame (`addiu sp,sp,-N`) | `_sweep_extent` | Ghidra saw it; the frame | 1,113 |
| sdk | starts an SDK library descriptor declares (`data/sdk-bindings.json`) | `jr ra` extent; the last split piece takes the walk's extent | the descriptor's table | 3 |
| thunk | `j <function>; nop` stubs a data word or literal names | 8 bytes | the reference and the target | 636 |
| 3 | `jal`/`j` targets of known functions with no symbol | `_sweep_extent`, any shape | the call | 100 |
| 4 | table-context data words and literals in gaps | `_sweep_extent`, any shape | the table or literal | 493 |
| 5 | gap words that open a frame, referenced by nothing | `_sweep_extent`; the final transfer restores exactly the frame it opened | the symmetric frame | 111 |
| 6 | every non-zero gap word below `CODE_HI` (`0x467120`, where the VU1 microcode starts) | `_sweep_extent`, any shape | the code range: below it the image holds only functions, their padding and constants inside their bodies | 349 |

Rules 3–5 feed each other (a body rule 5 finds calls a stub only rule 3 can see), so they run to a
fixpoint; each round recomputes the reference set from every function known so far. Rule 6 runs
only when a round of rules 3–5 adds nothing, so it never takes a body those rules would bound or name
differently, and what it adds feeds another round. It needs no reference because the compiled code
holds no rodata: the decoded-rodata risk that rules 2–5 guard against lies above `CODE_HI`, where
rule 6 does not look. Its bodies are unreferenced static functions the linker kept, getters reached
only through tables the scan cannot form, and the syscall stubs between the named ones. The gap after
the last function (the global constructor at `0x521790`, 2.7 KB) is scanned like every other.

Four traps the rules avoid:

- **A label is not a boundary.** A function with an internal branch-target label or a tail-call ending is one body, so a
  candidate is walked to its end, not cut at the next label.
- **A gap after a function may be more of it.** Ghidra stops at a `switch`'s indirect `jr` and leaves the case bodies
  unclaimed, and it often drops the delay slot of the last jump. The extent repairs take both back, so a label right after
  a switch dispatch (`jr v1; nop`) is a case body, never a function.
- **A function reached only through a table has no label at all** when Ghidra never disassembled it, so rules 3 to 6 start
  from references and gap words, not from labels.
- **`lui` and its `addiu` can sit 11 instructions apart**, as in a class registrar that builds nine arguments at once. The
  literal search looks 16 instructions ahead.

## 3. Reviewed extents (`config/SLUS-20836/extent-overrides.tsv`)

A row sets a function's size. Plain rows grow to the next function or shrink over zero words only.
Four keywords go further, each reviewed against the bytes:

- `cut`: the shrink leaves code behind: the dump glued a second function onto this one. The head
  keeps the bytes up to its own return or tail call; the remainder must be claimed by a promotion
  rule, and `check_cuts` fails the run otherwise, so a cut never orphans code.
- `merge`: the function absorbs every dump function that starts inside its new extent and takes
  the row's name.
- `start`: a function no rule can walk, added at the row's address and size. The row must lie in a
  gap of the code below `CODE_HI`, start at a fresh start and not begin with padding.
- `data`: the row's bytes decode as code but are no function of this program, and its third column
  names the data. Every dump function inside it is dropped, and one that crosses its edge fails the
  run. Every promotion rule treats the row as occupied, so none starts in it or walks into it, and
  its words are no references (`strong_reference_starts`, `scripts/inventory_scan.py`).
  `check_data_rows` fails the run if a function still lies inside one.

The rows, by evidence class:

| class | rows | what the bytes show |
| --- | --- | --- |
| epilogue growth | 159 (all functions of the EE GCC blocks) + `SetT2` (`eret` then `jr ra; nop`) | the dump stopped 3–5 words before `ld ra; jr ra; addiu sp,+N`; the walk from the symbol start ends there |
| `cut`: tail-call wrapper + framed body | 20 (`_getpid_r`, `ADXSJE_SetConfigSfa`, `MWSFD_SetColAdj`, `mwPlyFxSetOutZscale`, `igPsx2VisualContext_SetTextureFuncAndColorComponent`, `ADXF_LoadPartition`, `SFMPS_ExecServer`, `_sequenceHeader`, `vfiprintf`, `igPsx2VisualContext_CopyRenderDestinationToMemory`, `mwPlyReleaseLp`, `MWSST_SetStmNo`, `SFADXT_ExecServer`, `SFMPV_ExecServer`, `SFXA_Init`, `SFX_MakeTable`, `SFXZ_Init`, …) | the head ends in `j <body>` to a fresh frame prologue under the same symbol (a function never jumps to its own frame-opening word) |
| `cut`: wrapper + leaf body | 12 (`ADXF_GetPtStatEx`, `M2VERR_Init`, `M2V_Init`, `mwPlyGetFrmSync`, `mwply_IsCurPicItemTypeThree/8b8/938`, `sfsee_CnvTimeToPos`, `sfsee_CnvPosToTime`, `sfxcnv_MakeCcirTbl`, `sfxzmv_MakeOrgZTbl`, `Memory_AllocateBufferViaSharedTail`) | the head's walk ends at its `j` to a fresh start that follows after padding; the body is claimed by rule 3 |
| `cut`: span reached a referenced leaf | 5 (`Gap__Core__igCallStackTable__findCallStack`, `igVisualContext_GetShaderConstantMeta`, `igImage_EstimateImageSize`, `igMemoryFile::vfunc_23`, `igFlyMode_MouseButtonEvent`) | `data/function-extents.json` ran to a vtable-referenced leaf after the function's own `jr ra` |
| `cut`: verifier extent corrections | `igCartoonShader_Shade` (7296 → 7276: `DAT_001b68b0` is a 16-byte wrapper, `move a1,a0; lui; j 0x1b68c0; lw`, after the function's `jr ra` and a nop; `igCommonTraversal_StaticInitCallback` now passes it as a function pointer), `ADXSJD_GetDataId` (96 → 88: `ADXSJD_GetHdrLen` is the 8-byte getter `jr ra; lw v0,152(a0)` that `ADXT_GetHdrLen` calls), `igBoxComponent_AppendChild` (8-byte `j` wrapper + referenced 12-byte leaf at `0x453a30`), `igVolume_RegisterClass` (1768 → 1576: twelve 8-byte default stubs at `0x18f3e0..0x18f490`, 16-byte aligned after its `jr ra`, whose addresses it builds with `lui`/`addiu` and stores into its tables; claimed by rule 4) | the inner address is a fresh start after the container's return |
| `merge` | `igMetaObject_IsOfType` (44 bytes) | `thunk_FUN_002fe2ac` (`b 0x2fe2ac; nop`) was the entry of a list-search loop whose other half Ghidra called `FUN_002fe2ac`; one leaf, its callers now name `igMetaObject_IsOfType` |
| `start` | `_root` (8), `_copyRefImage` (96), `_kTLBException` (284), `_kExitTLBHandler` (244), `_kDebugException` (288), `igFrustCullTraversal_TraversePlanarShadowShader` (36), `ADXRNA_GetStat` (52) | bodies the sweep cannot end: a thread entry whose `syscall` (ExitThread) does not return; an MMI clamp loop that a `j` from `_doMC` enters, with its 16-byte `lq` constant inline (each word writes `$zero`, so falling through is harmless) before `jr ra`; three kernel exception handlers ending in `eret`, `syscall` and `break` (the syscall table at `0x4822a8` installs `0x113d00` as call 0x54); a tail call through `jr v0`; an error call followed by an idle `b` loop |
| `data` | `tlbsrc` (816), `osdsrc` (1,960), `srcfile` (1,856) | libkernl's kernel patches: byte arrays that `tlbfunc.c`, `libosd.c` and `alarm.c` copy to `0x80075000`, `0x80074000` and `0x80076000` (`TLB_PATCH_SIZE`, `OSD_PATCH_SIZE`, `ALARM_PATCH_SIZE`) and the kernel runs there, so their calls and literals point at `0x8007xxxx` and no EE code calls into them. The dump had made nine functions of their bytes; without the rows, rule 5 takes one of them back |
| plain shrink | `_outputFrame` (312 → 272), `igCompressVec4fList` (584 → 248) | the dump's extent ran into the next symbol; both now end at their own transfer. `igCompressVec4fList` remains a block of an earlier function (its `j 0x1e5fe0` lands inside `igCompressVec3fList`), a matter for the EE GCC blocks |

`abort` keeps its 24 bytes: it ends in a call to a non-returning function and has no epilogue.

## 4. The scan and the debt counter

`scripts/inventory_scan.py` walks every `data` unit of `config/SLUS-20836/layout.txt` for instruction-shaped
bodies (every non-zero word code-shaped, an unconditional end plus delay slot, and a frame
prologue, a `jal`/`j` to a symbol, or a `jr ra` return) and attributes each to the reason it has no
symbol: **A** continuation of the preceding symbol, **B** `jal` target, **C** data-word referenced,
**D** `j` target, **E** branch target from elsewhere, **G** unreferenced, **H** unreferenced 8-byte
`jr ra` stub. It writes `data/inventory-scan.tsv` (`--write`); the byte total is the debt counter
`inventory.unsymbolised_bytes` (`tools/progress.py --debt-check`), and `make inventory-check` fails
when the table is stale or the total exceeds `config/debt-baseline.json`.

Residual: **none.** The scan skips the `data` rows of section 3, libkernl's kernel patches, whose
code is linked for kernel memory. Below `CODE_HI` every non-zero word belongs to a symbol; the
`data` units left there are zero padding.

## 5. Replaying and checking

```
python3 tools/split.py --symbols --symbols-only     # prints every rule's count; reproduces config/SLUS-20836/symbols.txt
python3 tools/layout.py --report                    # truncated : 0
python3 scripts/inventory_scan.py --write           # refresh data/inventory-scan.tsv after a symbol change
make inventory-check                                # stale table or grown debt fails
```
