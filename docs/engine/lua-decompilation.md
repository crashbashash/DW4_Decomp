# How the scripts were decompiled

The game's runtime logic is written in **Lua 4.0.1** and shipped as compiled
bytecode chunks concatenated inside `NDMW.AFS` entries (the "stage packs").
All 5,291 chunks have been decompiled back to readable Lua.

## Deliverable

```
lua/
    <NN-region>/<NN-stage>_e<ENTRY>/     (98 AFS entries, filed by stage)
        <CCC>-<name>.lua                 chunk CCC of that entry
        _origin.txt                      the entry, its stage and chunk count
```

Tool: `scripts/lua_decompile.py` (custom Lua 4.0.1 decompiler).
Tree builder: `scripts/build_lua_tree.py` (index: [lua-tree-layout](lua-tree-layout.md)).

The first line of a script has the developers' names for it, which the tree builder reads from the pack. What it is for
stands below as a comment. It comes from `data/script-notes.tsv` (entry, chunk, note; ASCII, in
order), which the tree builder refuses when a row names no script or says nothing; after a change to it, run the builder and then
`python3 scripts/flag_meanings.py lua docs/systems/flags`, whose table cites the scripts' lines.

A long script also has notes inside, each above the line it is about, from `data/script-inner-notes.tsv` (entry, chunk,
line, text, note; in order). The line counts in the script as `build/lua_decompiled` has it, without any comment, and
the text is that line without its indentation: when the decompiler writes the line another way, the tree builder stops
and names the row, so a note cannot slip to another line.

## Bytecode facts (verified against reference Lua 4.0.1 source)

- Instruction layout: `OP(6) | B(9 bits @6) | A(17 bits @15)`.
  `GETARG_U = ins>>6`, `GETARG_S = (ins>>6) - (2^25 - 1)`,
  `GETARG_B = (ins>>6) & 0x1ff`, `GETARG_A = ins>>15`.
- `OP_CALL`: **A = stack position of the function**, B = nresults;
  `nargs = top - A - 1` (args are everything above the function).
- `OP_PUSHSELF`: pops the receiver, pushes `[method, receiver]`.
- **Jump target = `pc + 1 + s`**, stock Lua 4.0.1, with no extra increment. Original bytecode executes on the stock VM.
- A condition is a row of tests, each a jump that takes its operands off the stack: a comparison jumps when it
  holds, `JMPT` (38) and `JMPF` (39) when a value is true or false. `a and b` jumps past the body as soon as one
  fails, `a or b` into the body as soon as one holds; mixed conditions also jump from one test to a later one.
  `JMPONT`/`JMPONF` (40/41), which keep the value for `x = a or b`, never occur.
- **Jumps are threaded.** A jump to a place where the compiler is about to write a `JMP` goes straight to where that
  `JMP` goes. So an `if` or a `for` at the end of a `then` part leaves by a jump past the `else`.
- `break` takes the loop's slots off the stack (`POP n`), jumps, and puts them back (`PUSHNIL n`) for the
  statements behind it, which never run.
- Local-variable names and line info are **stripped** (`nlocvars == 0`).
  The decompiler runs each prototype twice: the first pass records how every
  local binding is used, `scripts/lua_names.py` names it from that use
  (`showText`, `ramNo`, `playerIndex`, `count`, `i`; the rules are in its
  docstring and [lua-tree-layout](lua-tree-layout.md#local-names)), and the
  second pass renders with those names. A local with no qualifying use stays
  `local_N` (closure params `arg_N`, a vararg function's table `arg`).
- **The signed bias is 33,554,431** (`2^25 - 1`). A tool that takes `2^25` gets every whole number in `PUSHINT` and
  `ADDI` one too low, while jumps still seem right. A sign of it: loops from 99 with step 0 instead of 100 with step 1.
  Numbers kept as constants and digits in texts are not affected.

## How the source is rebuilt

- A value left on the stack across a statement is a local: Lua 4 keeps every
  local in the slot its initial value was pushed to and leaves nothing else
  there between statements. Before each statement (call, assignment, `if`,
  `while`, `for`, `return`, block-end `POP`) the decompiler emits
  `local NAME = expr` for any such value not yet declared, so declarations land
  between the statements their values were computed between. This includes
  local functions (`local showText = function(text, ...)`).
- `OP_CLOSURE A B` takes prototype `A` (`ins >> 15`) and closes over the `B`
  values on top of the stack; the scripts never use upvalues (`B` is always 0).
  A vararg function prints as `function(...)` and its slot after the
  parameters is Lua 4's `arg` table.
- `OP_RETURN U` returns the values from slot `U` up; the slots below are the
  function's locals, so a bare early `return` prints as `return`.
- Tests with nothing but their own operands between them become one condition, the longest whose jumps all fit:
  to the body, past it, or to the start of a later test. `if a then if b then` without an `else` compiles to the
  same code as `a and b` and prints as that.
- The end of a block stands for two places, its own and the target of a `JMP` right behind it. A jump that leaves
  its block for any other place, or belongs to no statement, is an error, not a guess.
- Strings are the game's Shift-JIS, written as the signs they stand for. Bytes that are no Shift-JIS are written `\ddd`.
- Table constructors print their list part and record part separated by `;`
  (`SETLIST B` and `SETMAP U` consume `B` items and `U` pairs).

### The round-trip check

`scripts/lua_roundtrip.py` (`make lua-roundtrip`) recompiles every `lua/` chunk with stock
Lua 4.0.1 `luac -s` and compares the result, function by function, with the chunk in
`NDMW.AFS`: **exact** when instruction words, string and number constants, parameter count,
vararg flag and stack size agree in the main function and every nested one; otherwise *same
opcodes* (only operands differ), *same count* (equal instruction counts), *differs*, or *failed*
(luac rejects the text). `--diff <entry> <chunk>` prints one chunk's first differing function as
a disassembly diff. The `luac` is built by `tools/download_tools.py` at `local/lua-4.0.1/bin/luac`
from the upstream tarball, verified against the SHA-256 in
[`src/third_party/README.md`](../../src/third_party/README.md).

The check fails unless every chunk is exact, and names those that are not. It is not part of `make check`: it reads
the script pack, not the executable.

## Script-API recap (the `be:` object)

Scripts drive the engine through `be`, 116 native C++ functions bound to Lua
(see `docs/engine/script-engine-lua.md`). Common patterns:

```lua
be:sd("MODELCTRL", "g_door", -1, "GENERATE", "V<220,40,-200>/V<0,-90,0>")
be:DMsetSD("PLAYER", ...)          -- command to a game controller
be:FLGisOn(300) == 0               -- flag test (flags = game-state bits)
be:FLGset(408, -1)                 -- set flag
be:SYSgetPlayerLevel() / be:SYSctlPlayer("HP","GETHP",...)
be:DMsetLua("bML01001.lua")        -- run a named script file
be:DMrun()                         -- dispatch the current script
```

- `"SQ_*"` = sequence/animation names, `"I<N>"` = integer params,
  `"V<x,y,z>/V<rx,ry,rz>"` = position/rotation vectors,
  `"F<..>/F<..>"` = float params.
- `be:sd("ENEMY"/"PLAYER"/"STAGECTL"/"MODELCTRL"/"SOUND"/"LIGHTCTRL", ...)`
  are the main controller entry points.

## Structure of a stage pack (AFS entry)

Each AFS entry = `[igBinary reflection metadata][Lua chunks…]`. The chunks are
independent compiled scripts (source `=(none)`), concatenated in load order.
Most chunks are tiny event scripts (message boxes, flag sets, door/bomb/NPC
triggers); a few are large level-init scripts (the `funcStartLayerSet`,
`funcPlayerSet`, `_ERRORMESSAGE` library chunks).

## Notes / known quirks

- Every script compiles to the game's own bytecode, so what it says is what the game does. What it cannot show is what
  the compiler drops: comments, names of locals, and which of two spellings with the same code was used.
- Inferred local names are readability aids, not the original names; `local_N`
  is a local no naming rule covers.
- The enemy/item stats are not in these scripts. See
  [enemy data](../systems/enemy-data.md).
  The Lua only references them by name (`MDLgetHp`, `BLTgetDamageValue`, …).
