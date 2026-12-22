# Looking at the running game

What works and what misleads when values are read out of a running game or a saved state. The scripts are listed in [scripts/README](../scripts/README.md); this page is about their use.

## Reading memory

* **Use a saved state where you can.** PCSX2's `.p2s` file is a ZIP whose entries are packed with zstd, which `unzip` cannot read. `scripts/p2s_ram.py` takes the memory out of it, in under a tenth of a second. Addresses are the same as in the running game.
* **Pause before reading a running game.** Its objects change with every frame. Read all memory once and search the copy: following pointers with one request each takes tens of thousands of requests.
* **PCSX2's remote interface (PINE) reads plain memory only.** The scratchpad (`0x70000000`), the hardware registers and VU1's memory read as 0, and writing to them does nothing. A saved state has VU1's memory in files of its own, `vu1Memory.bin` and `vu1MicroMem.bin`.
* **Do not compare two whole memories.** The animations alone change about 100,000 words. Search for a pattern you know.
* **Patches come back.** PCSX2 applies its `patches/*.pnach` again after loading a state, even one saved without them.
* **Advancing by single frames reads no controller.** Loading and scripted scenes go on; walking does not.

## Finding an object

Every object begins with the address of its class's vtable, so a search for that address finds the objects ([live objects](../docs/engine/reflection-metadata.md#7-live-objects-an-objects-class-is-its-0-vtable-pointer)). `data/vtables.json` has only the classes with a type record. The engine's own classes have none and are in `data/vtables-getvtable.json`.

A constant of 32 bits is never in the code as one word: search for its two halves.

## Models and pictures

The models are easier to read from the [game's files](../docs/engine/model-format.md) than from memory. For what is only in memory:

* The names are the ones the artists used, such as `M_BK17v1_barrelmShape`. The game does not use them.
* Models are drawn in the order of their points ([model format](../docs/engine/model-format.md)); 111 of the dungeons' have a list of indices.
* Pictures stand on their head in memory. They are 8 bits a pixel with 256 colours in the order red, green, blue, alpha. In a file, a picture's address is the number of a block ([igBinary format](../docs/engine/igbinary-format.md)); `scripts/igb.py` finds it.
* The frame buffer is stored in blocks, not lines. There are two; make sure which is being shown and which is being drawn.

## Ghidra

No script here needs Ghidra. For your own ones: run one at a time, because the project is locked, and mind the [traps of its interface](../docs/engine/rtti-and-vtables.md#traps-of-pyghidra).

The instructions of one function, without Ghidra:

```sh
mipsel-linux-gnu-objdump -d --start-address=0x00123400 --stop-address=0x00123500 orig/SLUS-20836/SLUS_208.36
```

## Saves and scripts

```sh
python3 scripts/ps2mc_extract.py list CARD.ps2             # needs: pip install ps2mc
python3 scripts/ps2mc_extract.py extract CARD.ps2 out/
python3 scripts/diff_story.py before.savedata after.savedata   # flags and counters that differ
python3 scripts/lua_dump.py CHUNK.bin --limit=2            # the instructions of a compiled script
```

`diff_story.py` reads a card or an extracted save of the American version (81,920 bytes), the first of the two copies in it.

## What `data/` has from the game

`functions.json`, `strings.json` and `vtables.json` are what Ghidra and the scans found, `reflection.json` the engine's own description of its classes, `script_api.json` the 116 functions the scripts can call, and `lua_*.txt` lists of texts from the scripts: globals, file names, stages, sequences. `scripts/dump_reflection.py` writes the classes; the others are final.
