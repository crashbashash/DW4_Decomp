# What the check compares, and what it cannot see

`make check` is only worth something if wrong source cannot pass. This page is what `tools/verify.py` looks at in a compiled object, and the two things it cannot see.

## The rules

1. **Every byte of every function**, with the addresses put in, and its size.
2. **Everything in the object has an owner.** A function, table, text or variable that the unit's [row](emitted-functions.md) does not name fails the unit. So source cannot bring its own data along unnoticed.
3. **Every variable** the unit defines, byte by byte, at its address and in the right kind of section. For one that starts at zero only place and size can be compared.
4. **[Exception records](exception-unwind.md)**: the right destructors, over the right calls.
5. **Names mean what they say.** A name in `symbols.txt` has that address. A name that contains an address is that address. A variable's name may not point at a function, and a function's not into the middle of one.
6. **Unknown kinds** of relocation or section are errors, not skipped.

`make link` is the second, independent proof: the linker puts in the addresses, and the program has to come out.

## Results

Each function gets one. Only the first counts.

| | |
| --- | --- |
| `match` | everything agrees |
| `assembly` | an approved [assembly source](assembly-sources.md) that agrees; counted apart |
| `code-only` | the code agrees, its exception record does not (`exc=missing`, `extra`, `differ`) |
| `name-defect` | the bytes agree, a name points at the wrong kind of thing |
| `inventory-gap` | a reference goes to code that [the list of functions](function-inventory.md) does not have |
| `mismatch`, `compile` | it differs, or does not compile; `make check` fails |

For this version all functions are in the first two.

## Compiler literals

A float that the code cannot build is read from a table that the whole program shares (`0x554880`). The original's linker filled it in an odd way: the same number can be in it several times, and two uses of one literal can read different places. So for each use the check takes the place from the original's instruction and requires that this number is there.

## Anonymous data

Texts, `switch` tables and local statics have no fixed name: the compiler numbers them (`@183`), and one more declaration in a header renumbers all. A row lists them by address. The check reads from the original which address each use has; all uses have to agree, and then the content is compared.

## What it cannot see

* **A function's wrong name.** If a call names a function by its address but calls it something else, such as `whatever_002d3070`, the bytes are the same. The counters for [readable source](debt-ratchet.md) find names with an address in them.
* **A wrong start and a wrong index that cancel out.** `table[1]` of a table that is thought to begin 4 bytes too early is the same address.

## Changing the check itself

The files that decide what matches are listed in `.githooks/oracle-files.txt`. A push that touches one of them has to pass all tests in `tools/`, among them the examples of wrong source with the right bytes (`tools/test_oracle_holes.py`), and each commit has to have a line `oracle-change:` that says what changed.

For whoever reads objects with other tools: MWCC puts every function into its own section, and all are called `.text`; `readelf -s` prints a symbol's address in hexadecimal and its size in decimal.
