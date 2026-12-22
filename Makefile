# DW4_Decomp — matching-decompilation build
#
# Rebuilds the retail `game.elf` from source with the ORIGINAL compilers and compares
# every function byte for byte. The link takes no byte from the retail
# image: it fails when one is left that no source file defines. `asm/` is the retail code as one
# assembly file per function, to read and to compare with: generated from your executable
# by tools/split.py and never committed (`asm-ensure` below writes it when it is missing
# or stale).
#
# The compiler is proprietary and NOT in this repo. Put your copies under `local/`
# (gitignored) or point the build at wherever you keep them:
#
#   DW4_WIBO=local/wibo \
#   DW4_MWCC=local/mwcps2/3.0-011126/mwccps2.exe \
#   DW4_ELF=orig/SLUS-20836/SLUS_208.36 \
#   make check
#
# Each unit's compiler and flags are its row in config/<GAMEID>/units.tsv; MWCC and FLAGS
# below are the defaults for a file outside every unit. MWCC runs under wibo (NOT Wine —
# Wine dies on the FLEXlm license check). See docs/engine/toolchain.md.

WIBO   ?= local/wibo
MWCC   ?= local/mwcps2/3.0-011126/mwccps2.exe
# NOT named AS: Make defines AS=as as a built-in, so `AS ?=` keeps the HOST
# assembler (x86) and it fails with "alignment not a power of 2" / silent word
# truncation on MIPS input. Use a name Make has never heard of.
CROSS_AS ?= mipsel-linux-gnu-as
FLAGS  ?= -O3 -Iinclude

# The version to build: SLUS-20836 (USA), SLES-53405 (Europe) or SLPS-25453 (Japan), as `make check GAMEID=SLES-53405`.
# The programs read it from DW4_VERSION; tools/project.py holds the paths and addresses of each. The USA version's
# tables are config/SLUS-20836/ and its output lies in asm/, build/ and data/; another version has all of it in
# build/<GAMEID>/. The retail executable is in orig/<GAMEID>/.
GAMEID ?= SLUS-20836
export DW4_VERSION := $(GAMEID)
ELF    ?= $(shell sed -n 's/^object: *//p' config/$(GAMEID)/config.yml)

SRC_DIR := src
ifeq ($(GAMEID),SLUS-20836)
BUILD  := build
ASM    := asm
CONFIG := config/$(GAMEID)
PROGRESS := python3 tools/progress.py --write
else
BUILD  := build/$(GAMEID)
ASM    := $(BUILD)/asm
CONFIG := $(BUILD)/config
# PROGRESS.md and docs/progress.json describe the USA version; another one records its result for their table
PROGRESS := python3 tools/progress.py --record-version
endif

ASM_SRC := $(wildcard $(ASM)/*.s)
# MWCC picks the language from the extension, so a .cpp file needs no extra flag.
# A file may live in any module folder under `src/`, so the list is the recursive
# walk, not `src/*.c`; the object path mirrors the source path, so two modules keep
# two objects.
C_SRC   := $(shell find $(SRC_DIR) -name '*.c')
CPP_SRC := $(shell find $(SRC_DIR) -name '*.cpp')
ASM_OBJ := $(patsubst $(ASM)/%.s,$(BUILD)/asm/%.o,$(ASM_SRC))
C_OBJ   := $(patsubst $(SRC_DIR)/%.c,$(BUILD)/src/%.o,$(C_SRC)) \
           $(patsubst $(SRC_DIR)/%.cpp,$(BUILD)/src/%.o,$(CPP_SRC))

export MWCIncludes := $(SRC_DIR)

# The four gates stamp the tree they pass on (tools/gate_stamp.py), which .githooks/pre-push requires
# of every pushed commit. The stamp never changes a target's verdict.
STAMP := python3 tools/gate_stamp.py

.PHONY: iso mod mod-check mod-iso mod-data mod-tables mod-pictures all symbols tables asm asm-ensure executable first-run objdiff objs objs-build check report verify link progress clean help rules hygiene check-fresh link-fresh struct-report inventory-check lua-roundtrip readable-check readable-baseline toolchain lint mod-sounds

# The default target builds AND compares, the way a matching build should: a plain
# `make` answers "does this tree still reproduce retail?". `make objs` is the
# compile-only step if you only want objects.
all: check

help:
	@echo "make          — build and compare against retail (split round-trip + every src/ function)"
	@echo "make symbols  — (re)generate $(CONFIG)/symbols.txt from data/functions.json"
	@echo "make asm      — (re)generate the retail split in $(ASM)/  (generated, never committed; check and report do this when it is stale)"
	@echo "make objs     — assemble $(ASM)/ and compile $(SRC_DIR)/ into $(BUILD)/"
	@echo "make check    — verify the split round-trips AND every C function matches retail"
	@echo "make verify SRC=src/<module>/<file>  — one source file, every function compared with retail"
	@echo "make objdiff  — objdiff.json and the objects for the objdiff diff tool"
	@echo "make report   — split round-trip and coverage only, nothing is compiled"
	@echo "make progress — regenerate PROGRESS.md + docs/progress.json (no game or compiler needed)"
	@echo "make readable-check — fail if more matched functions fail the readability test than config/readable-baseline.tsv records"
	@echo "make readable-baseline — record the functions that fail (a rise needs tools/readable.py --baseline --allow-increase)"
	@echo "make lint [SRC=src/<file>] — what the comparison cannot see: clang reads the source and fails on what it cannot compile and on a finding without a reason in config/lint-reasons.tsv (needs clang)"
	@echo "make reflected-check — compare the class headers with retail: one line for each field or class of another offset or size"
	@echo "make struct-report — report (not a gate) local struct views that disagree with each other or with the class headers"
	@echo "make link     — relink the whole section from the compiled source and compare it with retail"
	@echo "make iso [DISC=path] — publishing step, not part of the build: the relinked executable in a copy of your disc, in build/$(GAMEID)/"
	@echo "make mod      — build the changed game into $(BUILD)/mod/ and say what differs from the original (docs/changing-the-game.md)"
	@echo "make mod-check — the same, and fail unless unchanged source gave the original's bytes"
	@echo "make mod-iso [DISC=path] — the changed game with the changed scripts of lua/ and files of tables/, pictures/ and sounds/ in a copy of your disc, in $(BUILD)/mod/"
	@echo "make mod-tables [DISC=path] — the game's tables and texts from your disc into tables/, to edit"
	@echo "make mod-pictures [DISC=path] — the game's pictures from your disc as PNG files into pictures/, to paint"
	@echo "make mod-sounds [DISC=path] — the game's music from your disc as WAV files into sounds/, to replace"
	@echo "make mod-data [DISC=path] — the changed scripts, tables, pictures and music alone, with the program that is on the disc: needs no compiler but luac"
	@echo "make hygiene — fail on host-identifying details in the tree (docs/host-details-policy.md), function names in method documents, VU assembly outside its one folder, a declaration of a symbol nothing defines or uses, or a stale data/levers.jsonl or config/SLUS-20836/compiler-names.tsv"
	@echo "make inventory-check — fail if code the symbol map does not own grew past the recorded debt, or data/inventory-scan.tsv is stale"
	@echo "make lua-roundtrip — recompile every lua/ chunk with stock Lua 4.0.1 luac and fail unless each matches retail exactly"
	@echo "make clean"

# Hard rule: nothing that identifies a developer's machine or account is committed. Also enforced by the
# .githooks pre-commit/commit-msg hooks (scripts/install_git_hooks.sh) and the hygiene CI workflow.
hygiene:
	@$(STAMP) start hygiene
	python3 -W ignore::ResourceWarning testing/test_check_host_details.py
	python3 -W ignore::ResourceWarning testing/test_buildcache.py
	python3 scripts/check_host_details.py --tree
	python3 scripts/check_doc_function_names.py
	python3 tools/levers.py --check
	python3 tools/compiler_names.py --check
	python3 tools/declarations.py --list unused
	python3 tools/datamap.py --check-tails
	python3 tools/asmsources.py --check-vu
	@$(STAMP) pass hygiene

# The function inventory (docs/engine/function-inventory.md): scripts/inventory_scan.py walks every
# `data` unit of config/SLUS-20836/layout.txt for instruction-shaped bodies and writes data/inventory-scan.tsv;
# this target fails when that table is stale or its byte total exceeds `inventory.unsymbolised_bytes`
# in config/debt-baseline.json. Refresh the table with `python3 scripts/inventory_scan.py --write`.
inventory-check:
	python3 -m unittest discover -s testing -p 'test_inventory_scan.py'
	python3 scripts/inventory_scan.py --check

# The decompiled Lua against its bytecode (docs/engine/lua-decompilation.md): every lua/ chunk recompiled
# with the luac tools/download_tools.py builds, compared with the chunk in the script pack. Not part of
# `make check`: it needs the script pack (AFS, below), not the executable.
lua-roundtrip:
	python3 scripts/lua_roundtrip.py --afs $(AFS)

symbols:
	python3 tools/split.py --symbols --symbols-only

# The tables with addresses: kept by hand for the USA version, written from them for the others.
ifeq ($(GAMEID),SLUS-20836)
tables: $(CONFIG)/symbols.txt

$(CONFIG)/symbols.txt:
	python3 tools/split.py --symbols --symbols-only
else
tables: executable
	python3 tools/versiontables.py
endif

asm: tables
	python3 tools/split.py

# asm/ is generated and gitignored: written when it is missing, or when the executable, the
# symbol map or tools/split.py changed since it was generated.
asm-ensure: executable tables
	python3 tools/split.py --ensure --elf "$(ELF)"

# Checks the executable's hash, or extracts it from a disc image in orig/<GAMEID>/.
executable:
	@python3 tools/project.py executable --version $(GAMEID) --elf "$(ELF)"

# Says at once what is missing, instead of a build that fails after minutes.
toolchain:
	@python3 tools/project.py toolchain

# Said before the long work begins.
first-run:
	@[ -d $(BUILD)/cache ] || echo "First run: compiles every file, one to fifteen minutes with the number of free cores. Later runs take what changed."

# ASM_SRC is read when the Makefile is parsed, so the objects are built by a second make
# that sees the generated tree.
objs: asm-ensure
	$(MAKE) objs-build

objs-build: $(ASM_OBJ) $(C_OBJ)

$(BUILD)/asm/%.o: $(ASM)/%.s
	@mkdir -p $(dir $@)
	$(CROSS_AS) -o $@ $<

$(BUILD)/src/%.o: $(SRC_DIR)/%.c
	@mkdir -p $(dir $@)
	$(WIBO) $(MWCC) -c $(FLAGS) $< -o $@

$(BUILD)/src/%.o: $(SRC_DIR)/%.cpp
	@mkdir -p $(dir $@)
	$(WIBO) $(MWCC) -c $(FLAGS) $< -o $@

# Results are cached by content in build/cache/ (tools/buildcache.py): a rerun only recompiles what changed.
# `make check-fresh` / `make link-fresh` ignore the cache; run them once before publishing a milestone.
# `check` also writes the files the other gates and the commit read from it: the layout `make link` builds
# from, and the progress pages built from its categories. One pass of the four gates then leaves the tree
# they all stamped.
check: toolchain executable first-run asm-ensure
	@$(STAMP) start check
	python3 tools/layout.py >/dev/null
	python3 tools/check.py --wibo "$(WIBO)" --mwcc "$(MWCC)" --elf "$(ELF)" --flags="$(FLAGS)"
	$(PROGRESS)
	@$(STAMP) pass check

check-fresh: toolchain asm-ensure
	@$(STAMP) start check
	python3 tools/layout.py >/dev/null
	python3 tools/check.py --no-cache --wibo "$(WIBO)" --mwcc "$(MWCC)" --elf "$(ELF)" --flags="$(FLAGS)"
	$(PROGRESS)
	@$(STAMP) pass check

# --- checks on the game's files and the tables made from them (no toolchain; AFS is your copy of an archive) ----
AFS ?= ../local/extracted/NDMW.AFS
rules:
	python3 scripts/igb.py $(AFS) --check
	python3 scripts/igb_models.py $(AFS) --check
	python3 tools/check_regions.py
	python3 scripts/dump_getvtable_vtables.py --check
	python3 scripts/data_owners.py --check
	python3 scripts/data_layout.py --check
	python3 scripts/module_map.py --check
	python3 scripts/vu1_microcode.py --check

# one source file, with relocation handling and a per-instruction diff
#   make verify SRC=src/game/beSwitchCtrl.cpp        (VA= the address of its first function, looked up when absent)
verify: toolchain executable tables
	@test -n "$(SRC)" || { echo "usage: make verify SRC=src/game/beSwitchCtrl.cpp"; exit 2; }
	@python3 tools/compare.py "$(SRC)" $(if $(VA),--address $(VA))

# clang over the source, for one version (tools/lint.py). Optional: nothing else needs clang.
lint:
	@python3 tools/lint.py $(SRC)

# --- the relink: every layout unit -> objects -> one section -> compare --------
# Uses GNU ld with a generated script (one address per unit is NOT used: ld treats
# `.` inside a section as offset from its start). Needs -G0 and _gp, both for the
# GP-relative relocations in the C objects.
link: toolchain executable tables
	@$(STAMP) start link
	python3 tools/layout.py >/dev/null
	python3 tools/linkgen.py --all --no-retail-data
	mipsel-linux-gnu-ld -T $(BUILD)/link.ld -G0 --no-warn-mismatch -o $(BUILD)/game.elf
	python3 tools/linkcheck.py $(BUILD)/game.elf
	python3 tools/project.py image --version $(GAMEID) $(BUILD)/game.elf
	@$(STAMP) pass link

iso: link
	python3 tools/make_iso.py --version $(GAMEID) $(if $(DISC),--disc "$(DISC)")

# A changed game (docs/changing-the-game.md): whole files linked in the original's order, with no address of a function or
# a variable, so that anything may grow. `mod-check` is the proof that this link is the original's: it needs unchanged source.
mod: toolchain executable tables
	python3 tools/modbuild.py --version $(GAMEID) --elf "$(ELF)"

mod-check: toolchain executable tables
	python3 tools/modbuild.py --version $(GAMEID) --elf "$(ELF)" --check

mod-iso: mod
	python3 tools/mod_iso.py --version $(GAMEID) $(if $(DISC),--disc "$(DISC)")

mod-data:
	python3 tools/mod_iso.py --version $(GAMEID) --data-only $(if $(DISC),--disc "$(DISC)")

mod-tables:
	python3 tools/mod_tables.py --version $(GAMEID) $(if $(DISC),--disc "$(DISC)")

mod-pictures:
	python3 tools/mod_pictures.py --version $(GAMEID) $(if $(DISC),--disc "$(DISC)")

mod-sounds:
	python3 tools/mod_sounds.py --version $(GAMEID) $(if $(DISC),--disc "$(DISC)")

link-fresh: toolchain executable tables
	@$(STAMP) start link
	python3 tools/layout.py >/dev/null
	python3 tools/linkgen.py --all --no-retail-data --no-cache
	mipsel-linux-gnu-ld -T $(BUILD)/link.ld -G0 --no-warn-mismatch -o $(BUILD)/game.elf
	python3 tools/linkcheck.py $(BUILD)/game.elf
	python3 tools/project.py image --version $(GAMEID) $(BUILD)/game.elf
	@$(STAMP) pass link

# objdiff.json and the base and target objects for the diff tool. The tool runs
# `make objdiff <object>`, so the pattern rule accepts the object it names.
objdiff: asm-ensure
	python3 tools/project.py objdiff --version $(GAMEID)
	$(MAKE) -f build/$(GAMEID)/objdiff.mk -j$(shell nproc) objects

build/$(GAMEID)/obj/%.o: objdiff
	@:

report: asm-ensure
	python3 tools/check.py --wibo "$(WIBO)" --mwcc "$(MWCC)" --elf "$(ELF)" \
		--flags="$(FLAGS)" --split-only

# The published progress numbers: PROGRESS.md, docs/progress.json and the block at the top of
# README.md. Needs neither the game nor the compiler — it counts what is committed. CI runs this
# on every push (see .github/workflows/progress.yml).
progress:
	python3 tools/progress.py --write

# The readability gate (docs/engine/debt-ratchet.md, "The readability gate"): source that makes the right bytes and says
# nothing is refused. It reads committed files only.
readable-check:
	@$(STAMP) start readable-check
	python3 tools/readable.py
	@$(STAMP) pass readable-check

readable-baseline:
	python3 tools/readable.py --baseline

# Every class has the offsets and sizes of the reflection metadata on a host compiler too.
reflected-check:
	@command -v clang++ >/dev/null || { echo "make reflected-check needs clang++ (Ubuntu: sudo apt install clang)"; exit 2; }
	python3 scripts/check_reflected_layout.py

# Report (not a gate): local struct views that disagree with each other or with the class headers,
# and offset-named members whose number is not their offset (scripts/check_struct_conflicts.py).
struct-report:
	python3 -m unittest discover -s testing -p 'test_check_struct_conflicts.py'
	python3 scripts/check_struct_conflicts.py

clean:
	rm -rf $(BUILD)
