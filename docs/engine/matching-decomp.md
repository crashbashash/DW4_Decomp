# The build that proves the match

Every function in `src/` is compiled with the original compilers and compared with the original byte by byte (`make check`). Then everything is linked, and the result has to be the original program (`make link`). This page is how that works and what a change has to keep. Why a change breaks a match is in
[what the compilers react to](understanding-shapes.md).

A function matches or it does not. Source that does the same and compiles to other instructions is a different program here.

## Changing a file

```sh
make verify SRC=src/<library>/<file>.cpp                                 # one file, with the differing instructions and their lines
python3 tools/check.py --changed-since main                              # everything the change reaches
make check link
```

* A file is compiled as a whole, because its functions influence each other. They stand in the order of their addresses, which is the order in the original.
* The size of a function cannot change: the next one begins where it ends.
* When a function, a member of a class or a variable is added or removed, the unit's row has to be measured again: `tools/whole_file_rows.py` ([units](emitted-functions.md)).

**A stopgap** is a line that matches and that nobody would write: a cast without a reason, a `goto`, an order found by trying. It gets a comment that begins with `matching construct:` and says in one or two lines what the natural form costs. `volatile` and `asm` need the owner's [approval](source-approvals.md).

## Where things are

| Path | |
| --- | --- |
| `src/`, `include/` | the source |
| `config/SLUS-20836/symbols.txt` | [every function](function-inventory.md) with address and size |
| `config/SLUS-20836/units.tsv` | every file of the original: its range, compiler and settings ([build profiles](build-profiles.md)) |
| `config/SLUS-20836/unit-objects.json` | what each file contains ([units](emitted-functions.md)) |
| `config/SLUS-20836/layout.txt`, `jumptables.txt` | the program cut into pieces for the link; the tables of its `switch`es |
| `asm/` | the original's instructions, one file for each function, to read. Made from your executable by `make asm`, never committed, never edited |
| `build/` | objects and reports |

## How a function is compared

An object has no final addresses: `lw v0,0(at)` with a note that the address of `g_beSystem` belongs there. `tools/verify.py` compiles the file, puts the addresses in and compares. An address comes from the unit's own row, then from [the map of compiler names](emitted-functions.md#the-compiler-name-map), then from `symbols.txt` and
`data-names.tsv`, or from a name that contains it (`DAT_004d22e8`). [What is compared](compiler-object-verification.md) has the rules.

`gp`, the register for small variables, is `0x55c870` (from the program's `.reginfo`).

For one file by hand: `make verify SRC=src/<library>/<file>.cpp`; `tools/check.py --function 0xVA --cand <file>` prints the raw words. Do not read instructions out of `objdump -d` to compare them: it prints several `nop`s as `...`.

## How the program is linked

`tools/layout.py` cuts the program into pieces that touch each other. `tools/linkgen.py` makes an object for each from the source and a script that names each one's address. `tools/linkcheck.py` compares the result. It has to be the same 4,541,184 bytes, and nothing in it comes from the original.

What the link does not make is the shell around it, the ELF headers; `tools/make_iso.py` takes them from your executable.

Traps for whoever changes these tools:

* GNU `as` rounds each section up to 16 bytes. Exact pieces are made with `objcopy -I binary`, and the script says `SUBALIGN(1)`.
* `--rename-section` without `contents` gives a section of zeros.
* `. = <address>` inside a section counts from its beginning and puts 1 MB of zeros in front.
* `objcopy -O binary` pads up to the address. Read the section's place from its header.
* `--no-warn-mismatch` is needed: the objects differ in a flag, not in their code.
* In the Makefile, `AS`, `CC` and `LD` are set by make itself. The assembler's variable is `CROSS_AS`.

## Speed

Results are kept in `build/cache/`, under everything that can change them: the text the compiler sees, the settings, the compiler, the tables and the tools. An old answer is therefore never used. A change to a header that everything includes makes everything new, about a minute on 16 cores; the link takes about four. `make check-fresh` and `make link-fresh`
work without the cache, before something is published. `--jobs 1` runs everything in one process.
