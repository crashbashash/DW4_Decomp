# How progress is counted

Two numbers describe the state: how much of the code and how much of the data comes from the source and equals the original. `make progress` works both out from files in the repository alone, without the original program or the compiler, and writes `PROGRESS.md`, `docs/progress.json` and the block at the top of
`README.md`. Nobody edits those by hand; `python3 tools/progress.py --check` fails when they are out of date.

## Code

A function counts when `src/` defines it and `make check` found its compiled bytes equal (`data/check-categories.tsv`). The whole is the sum of all sizes in [the list of functions](function-inventory.md).

## Data

The original has no sections for data, so data is all that is no function: 1.30 MB, including variables that start at zero and are not in the file. A variable counts when a file in `src/` defines it and `make check` compared it. Declaring it `extern` counts nothing.

Two parts are shown apart: what the source writes, and the filling between it. Filling counts only when both neighbours come from the source and the second stands where its alignment puts it.

A second figure, *data identified*, says for how much is known what it is. It does not measure decompilation.

`python3 tools/datamap.py` prints the breakdown. Each byte gets the first kind that claims it:

| Kind | Meaning |
| --- | --- |
| `source`, `align` | from the source; filling between |
| `jtbl`, `exc`, `literal` | jump tables, exception tables and numbers of code that does not match yet |
| `vtable`, `str`, `handle`, `table`, `region` | recognised, not defined |
| `pad` | filling beside something unclaimed |
| `named`, `ref`, `ptr` | the start is known: it has a name, code uses it, data points at it. It is taken to run to the next start |
| `?` | nothing is known |

**What a comparison does not prove.** For a variable that starts at zero it proves place and size only. And a constant compiled as a variable, or the reverse, has the same bytes and yet differs from the original. Those bytes are listed apart ("another section kind") and do not count.

## Fully linked

The third figure says how much of the program `make link` builds from the source, code and data together: all of it. The link takes nothing from the original and fails when a byte has no source. Two [counters](debt-ratchet.md) say the same, `link.retail_data.bytes` and, for zeroed memory, `link.undefined_zeroed.bytes`.
