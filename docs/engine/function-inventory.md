# The list of functions

`config/SLUS-20836/symbols.txt` lists every function of the program with address and size. Everything else rests on it: a function that is missing there is neither compiled nor counted nor missed, because its bytes are taken over as data. For another version of the game this list is the first thing to get right. This page says how it is made.

`python3 tools/split.py --symbols --symbols-only` makes it from files in the repository and the original program, always the same, and prints how many functions each rule found:

1. It takes the functions Ghidra found (`data/functions.json`), with corrections from `data/function-extents.json`.
2. It repairs their ends: Ghidra leaves out the last delay slot, and stops at a `switch`.
3. It applies the corrections that were made by hand (`config/SLUS-20836/extent-overrides.tsv`).
4. It looks for functions in the gaps, by the rules below.
5. It puts in the [names](naming.md).

## Finding functions in the gaps

A candidate is followed from its first instruction to the first jump without a condition that no earlier branch leaps over. It is refused when a word on the way cannot come from a compiler, when a branch leaves the gap, or when another function begins first.

| Rule | Starts from | Proof |
| --- | --- | --- |
| 1 | a label of Ghidra's that opens a stack frame | the frame |
| 2 | a label a table points at | the table |
| 3 | the target of a call | the call |
| 4 | an address in a table of addresses, or formed by code | the table, the code |
| 5 | any word that opens a stack frame | the end closes the same frame |
| 6 | any word that is left below `0x467120` | up to there the program has nothing but code |

Rules 3 to 5 are repeated until they find nothing more, since each function can call another. Rule 6 comes last. There are also rules for functions of one jump and for the table of [Sony's descriptor](platform-boundary.md#sonys-library-descriptors).

Traps:

* **A label is not a border.** A function can have several, and can end by jumping to another function.
* **What stands behind a function can still belong to it**, above all the cases of a `switch`: `jr v0` with `nop` behind it is a switch, not an end.
* **A function that only a table knows has no label**, because Ghidra never looked at it.
* **The two halves of an address can stand 11 instructions apart.**
* **Text can look like code.** A line end or tab reads as a jump. Twelve such "functions" were found and refused.

## Corrections made by hand

A row in `extent-overrides.tsv` sets a function's size, with a comment that says why. Five kinds occur:

| Kind | When |
| --- | --- |
| plain | Ghidra stopped a few words early. 159 functions of Sony's compiler, whose ends look different |
| `cut` | two functions were taken for one: a short one that ends by jumping to the next, or a small getter behind the real end. A rule has to find the second, or the run fails |
| `merge` | one function was taken for two |
| `start` | a function no rule can follow to its end: a thread that never returns, an exception handler that ends in `eret`, a loop that hangs on purpose |
| `data` | bytes that read as code and are none: [the patches of the kernel](sony.md#the-kernel-patches), which run elsewhere |

## Keeping it complete

`scripts/inventory_scan.py` searches everything that no function claims for words that could be code, and says why each might be (`data/inventory-scan.tsv`). There are none. `make inventory-check` fails if one appears or if the file is out of date. After a change to the list:

```sh
python3 tools/split.py --symbols --symbols-only
python3 tools/layout.py --report            # "truncated: 0"
python3 scripts/inventory_scan.py --write
make inventory-check
```
