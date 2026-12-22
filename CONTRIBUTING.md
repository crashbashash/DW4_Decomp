# Contributing

The game is complete in source and matches the original byte for byte. What's left is making that source read as well as the original
did. You're more than welcome to help, and you don't need to know the whole project: making one small function read well is a real
contribution.

There are a few ways to help:

1. Tidy up the code: a better name, a real type instead of a cast, a comment where the reason isn't obvious. The table "What is left" in
   [PROGRESS.md](PROGRESS.md) is a start.
2. Explain something: how a part of the game works, in the document for that topic. What nobody knows yet is in the
   [open questions](docs/systems/open-questions.md).
3. Open an issue if you've found something wrong.

## Before you start

Follow the [quick start](README.md#quick-start) to get a build working, then read the
[documentation](docs/README.md) for your topic, including its notes on what didn't work. If you're
planning something big, open an issue first so two people don't end up on the same module.

## A first change

A local variable with a better name is a good one: it can't change a byte, and it takes you through every step.

1. `git checkout -b my-change`, then run `scripts/install_git_hooks.sh` once.
2. Pick a function in a file of `src/game/` you can follow, and rename the variable.
3. `make verify SRC=src/game/<file>.cpp` checks this one file, in seconds. An `.inc` file works too: the file that includes it is checked.
4. Break it to see what that looks like: swap `a == b` to `b == a` and verify again. You get the instructions that differ, and your line.
5. Undo that, then commit your change and [check your work](#checking-your-work).

A member function's name stands in many places, so a tool changes them all:
`python3 tools/apply_names.py --member beCameraCtrl::isDemoCamera isDemoCamera2` shows what it would do, `--apply` does it, and its last line says
what to run next. A class is declared in its own header, `include/dw4/<library>/<Class>.h`: a comment or a parameter's name you change there directly, and [the classes](docs/engine/classes.md#adding-or-changing-a-member) says what else a changed type or a new field needs.

### What you see, and what it means

| You see | What to do |
| --- | --- |
| `... is missing: put your ... disc image` or `this disc is SLES-53405` | The build needs the USA disc, as an unchanged `.iso` ([quick start](README.md#quick-start), step 3) |
| `the compilers are not installed` | `python3 tools/download_tools.py` |
| `... does not compile:` | The compiler's own errors, with file and line. A type or name in a header reaches many files; look there when the line looks right |
| `only the place of a field differs` | A field you added, removed or gave another size moved the ones behind it. The original's layout is fixed: undo it. `make reflected-check` names the header's line, the class and the field (it needs `clang++`) |
| `only the order of two operands differs` | `a == b` and `b == a` are different instructions here. Write it as it was |
| a function has another size, or many instructions differ | The source means the same and compiles differently. Go back to the version that matched and change one thing at a time; the usual causes are in [what the compilers react to](docs/engine/understanding-shapes.md) |
| `gate stamp: ... has no passing stamp` when you push | The four checks below have not passed on exactly that commit. Every commit you push needs them, so make one commit of small ones first (`git rebase -i main`) |

## Writing code

The code has to match the original byte for byte, and it has to keep matching when you change it. If a
change makes a function differ, [what the compilers react to](docs/engine/understanding-shapes.md) lists
the causes found so far. Please don't get around it by wrapping instructions in `asm`.

The game is compiled the way it was originally built: one whole source file at a time, not one function
at a time. The functions stand in their file in the order they sit in the game, and a function only counts
when the whole file matches. A function compiles differently next to its neighbours, so check it inside its
file.

Declare a symbol once, in a header, with its real type, and include that header where the symbol is
defined and used ([rules](docs/engine/debt-ratchet.md#declarations)).

A class is declared once too, in its own header. The places of its fields are the original's, and `make reflected-check` compares them
([adding or changing a member](docs/engine/classes.md#adding-or-changing-a-member)).

Inline `asm` and `volatile` need the project owner's approval ([why](docs/engine/source-approvals.md)), so look for
plain C++ first.

## Checking your work

To check a file while you work on it:

```sh
make verify SRC=src/game/beMovie.cpp
```

It compiles the file and says how many of its functions match. For one that doesn't, it shows the instructions that differ and the lines
of your source they come from. If you add, remove or rename a function, measure the file's
rows again with `tools/whole_file_rows.py` (its help text gives the command).

While you work, `python3 tools/check.py --changed-since main` checks only the files your change reaches: each
source that differs from `main` and each one that includes a changed header. It is not one of the four checks
below, and it names any changed `config/` table or checking tool it cannot follow; those need `make check`.

For a side-by-side view, run `make objdiff` and open the folder in
[objdiff](https://github.com/encounter/objdiff).

Before opening a pull request, run all four of these:

```sh
make check           # everything still matches, and no matches were lost
make link            # the rebuilt game is identical to the original
make readable-check  # no more functions fail the readability test
make hygiene         # nothing private is about to be published
```

If you changed `tools/` or the tables in `config/`, use `make check-fresh` and `make link-fresh`. A change
that touches only the recorded baselines (`config/readable-baseline.tsv`, `config/debt-baseline.json`) and/or
the tools test files (`tools/test_*.py`) can use `make check` and `make link`.

With clang installed, `make lint` also finds what the comparison cannot: a missing `return`, a value read before it is set, an array
too short, and what a native compiler would refuse. Add `SRC=src/game/<file>.cpp` for one file.

Each of the four records the tree it passed on, and the pre-push hook refuses a commit whose tree lacks any
of the four records, so commit exactly the tree you checked (new files included, stray files removed). A
commit that only changes `docs/` or `*.md` files can be pushed with `DW4_PUSH_DOCS_ONLY=1 git push`
([details](docs/engine/oracle-runner.md#the-local-stamp)).

## Making a pull request

1. Fork the repo, clone your fork, and run `scripts/install_git_hooks.sh` once in the clone.
2. Make your changes. If you learned something useful, add it to the document for that topic.
3. Open a pull request with a clear title, like "Name the shop menu's page functions", and include the
   results of the four checks.

## Opening an issue

1. Go to the [issues page](https://github.com/crashbashash/DW4_Decomp/issues) and click "New issue".
2. Add a clear title, like "Save screen hangs after loading slot 2".
3. Say what you saw or found, and how to see it yourself.

## Please keep these out

- **Anything from the game:** disc images, executables, BIOS files, saves, extracted assets,
  screenshots, or the game's code as assembly. Names and notes we've worked out are fine. One exception, which
  the project's owner made on 22 December 2026: the PS2 renderer's VU1 programs in `src/engine/gfx/vu1/`, which no
  compiler we have can make from C ([why](docs/engine/assembly-sources.md#the-vu1-microcode)).
- **Hand edits to generated files:** `PROGRESS.md`, most of `data/` and the symbol tables in `config/`.
  Change what they're built from and run `make progress`.

## Licence

Your own work here is dedicated to the public domain under CC0 1.0, as described in
[LICENSE](LICENSE). Game-derived material stays as described there.
