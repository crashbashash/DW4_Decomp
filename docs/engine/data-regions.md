# The program's data

A quarter of the program, 1.3 MB, is not code. All of it is defined in the source, and `make check` compares it with the original. This page says how it is laid out, how to find out whose a piece is, and what misleads. [Progress](progress-metrics.md) says how it is counted; `python3 tools/datamap.py` prints
it by kind.

## Where what is

The program has no section table. The borders were found from the contents:

| From | Kind | Holds |
| --- | --- | --- |
| `0x467180` | | the [VU1 programs](vu1-programs.md), 109,184 bytes |
| `0x481c00` | `.data` | variables with a value, and tables |
| `0x4d1c00` | `.rodata` | texts and constants |
| `0x51fd00` | code | the files' static initialisers |
| `0x522440` | | the table of static initialisers |
| `0x522480` | `.vtables` | the classes' [vtables](rtti-and-vtables.md) and nothing else |
| `0x542ae0`, `0x546fb0` | `.exception`, `.exceptix` | what to do with an [exception](exception-unwind.md), and the index to it |
| `0x554880` | | numbers the code reads through `gp` |
| `0x554980` | `.sdata` | small variables with a value |
| `0x554b00`, `0x554f00` | `.sbss`, `.bss` | variables that start at zero; they are not in the file |

**In each section the files stand in the same order as their code.** So a piece belongs to the library whose neighbours it stands between. `scripts/data_owners.py` works this out from the addresses that code uses and writes `config/SLUS-20836/data-owners.tsv`; `make rules` checks it. It goes wrong with variables that many libraries use, about one use in eight, and with a
class's type record, which only its vtable points to and which is therefore counted for the library whose code the vtable holds.

The modules for the I/O processor are not in here, only their names.

## How a piece ends

Rules for finding the borders in data without a source, as in another version of the game (`scripts/data_layout.py`, `tools/datamap.py`):

* **Alignment.** The Metrowerks compiler puts 16 bytes and more on a multiple of 16. Small variables and those of Sony's GCC can start at any multiple of 4. Fewer than 16 zeros before such a start are filling.
* **Vtables start on multiples of 16.** A zero in one is a function without a body (`= 0`). So 16 zeros or more before the next vtable are entries, not filling.
* **A table can contain zeros.** CRI's devices leave out what they do not have, and the lists of base classes end in a zero. A search that stops at the first zero cuts them. The end of a table is not the end of the variable around it either.
* **An address in the code need not be a start.** The compiler uses `table - 0x404` when the index begins at 257.
* **Short texts** (`"C"`, `"add"`, Japanese names) are not in `data/strings.json`. A table of pointers to them shows them.

A definition that is shorter than the original passes a comparison. `tools/datamap.py --check-tails`, part of `make hygiene`, therefore fails when there are bytes other than zero behind it, or when a definition runs into the next one.

## Code between data

Code can stand where data is expected, and small functions there are easily missed when only a table points to them. How they are found is in [the function inventory](function-inventory.md).
