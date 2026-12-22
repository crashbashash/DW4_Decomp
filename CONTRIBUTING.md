# Contributing

Every function of the game is compiled from source here and matches the original. What's left is making
that source as good as the original's, and writing the data that still comes from your own copy of the
game. You're more than welcome to help, and you don't need to know the whole project: making one small
function read well is a real contribution.

There are a few ways to help:

1. Tidy up the code. Renaming a mystery function, giving a struct real fields or turning a free
   function into the member it was helps everyone who reads it next. [PROGRESS.md](PROGRESS.md) shows
   what's left.
2. Write a piece of data: a table or constant that a source file only declares `extern`
   ([what the data is](docs/engine/data-regions.md),
   [how a file owns its data](docs/engine/emitted-functions.md#a-units-own-data)).
3. Open an issue if you've found something wrong or worked out how part of the game behaves.

## Before you start

Follow the [README](README.md#installation) to get a build working, then read the
[documentation](docs/README.md) for your topic, including its notes on what didn't work. If you're
planning something big, open an issue first so two people don't end up on the same module.

## Writing code

The code has to match the original byte for byte, and it has to keep matching when you change it. If a
change makes a function differ, [understanding a resisting shape](docs/engine/understanding-shapes.md) lists
the causes found so far. Please don't get around it by wrapping instructions in `asm`.

The game is compiled the way it was originally built: one whole source file at a time, not one function
at a time. The functions stand in their file in the order they sit in the game, and a function only counts
when the whole file matches. A function compiles differently next to its neighbours, so check it inside its
file.

Declare a symbol once, in a header, with its real type, and include that header where the symbol is
defined and used ([rules](docs/engine/debt-ratchet.md#declarations)).

Inline `asm` and `volatile` make a function count as unmatched until the project owner approves that use
([why](docs/engine/source-approvals.md)), so look for plain C first.

## Checking your work

To check a file, pass the address of its first function and the file:

```sh
python3 tools/check.py --function 0xVA --cand src/<module>/<file>.c
```

Every function in the file should print `MATCH`. If you change which functions a file holds, re-measure its
rows with `tools/whole_file_rows.py` (its help text gives the command).

While you work, `python3 tools/check.py --changed-since main` checks only the files your change reaches: each
source that differs from `main` and each one that includes a changed header, however indirectly, so a header
edit does not mean checking the whole game. It is not one of the four checks below, and it names any changed
`config/` table or checking tool it cannot follow; those need `make check`.

For a side-by-side view, run `make objdiff` and open the folder in
[objdiff](https://github.com/encounter/objdiff).

Before opening a pull request, run all four of these:

```sh
make check        # everything still matches, and no matches were lost
make link         # the rebuilt game is identical to the original
make typed-check  # struct field coverage didn't slip
make hygiene      # nothing private is about to be published
```

If you changed `tools/` or the tables in `config/`, use `make check-fresh` and `make link-fresh`. A change
that touches only the recorded baselines (`config/typed-coverage.json`, `config/debt-baseline.json`) and/or
the tools test files (`tools/test_*.py`) can use `make check` and `make link`.

Each of the four records the tree it passed on, and the pre-push hook refuses a commit whose tree lacks any
of the four records, so commit exactly the tree you checked (new files included, stray files removed). A
commit that only changes `docs/` or `*.md` files can be pushed with `DW4_PUSH_DOCS_ONLY=1 git push`
([details](docs/engine/oracle-runner.md#the-local-stamp)).

## Making a pull request

1. Fork the repo and run `scripts/install_git_hooks.sh` once in your clone.
2. Make your changes. If you learned something useful, add it to the document for that topic.
3. Open a pull request with a clear title, like "Name the shop menu's page functions", and include the
   results of the four checks.

## Opening an issue

1. Go to the [issues page](https://github.com/crashbashash/DW4_Decomp/issues) and click "New issue".
2. Add a clear title, like "Save screen hangs after loading slot 2".
3. Say what you saw or found, and how to see it yourself.

## Please keep these out

- **Anything from the game:** disc images, executables, BIOS files, saves, extracted assets,
  screenshots, or the game's code as assembly. Names and notes we've worked out are fine.
- **Hand edits to generated files:** `PROGRESS.md`, most of `data/` and the symbol tables in `config/`.
  Change what they're built from and run `make progress`.

## Licence

Your own work here is dedicated to the public domain under CC0 1.0, as described in
[LICENSE](LICENSE). Game-derived material stays as described there.
