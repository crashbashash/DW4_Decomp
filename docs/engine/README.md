# `engine/`: how the game works

The engine and the game's code first, then the program as a file and the matching build. Index of all documents: [`../README.md`](../README.md); game data
and mechanics are in [`../systems/`](../systems/README.md).

## Boot, frame loop and time

| Document | About |
| --- | --- |
| [architecture](architecture.md) | the three layers of the program, managers and who creates them, where the state is |
| [engine-boot](engine-boot.md) | from the CRT entry through `main` to the managers and the frame loop |
| [front-end-boot](front-end-boot.md) | from power-on to the title menu: logos, opening movie, title, and the stages behind them |
| [system-clock](system-clock.md) | the world clock: source, steps, stopping |
| [stage-loading](stage-loading.md) | how a stage is asked for and loaded, the loading card, the soft reset |
| [game-state](game-state.md) | live game-state globals, world position, pointer chains |

## Core: objects, reflection, memory

| Document | About |
| --- | --- |
| [core-library](core-library.md) | the library's file, its class families, shared views and names |
| [reflection-metadata](reflection-metadata.md) | the reflection system and the game's data types |
| [reflection-registration](reflection-registration.md) | class registration, field descriptors, and the generated boilerplate |
| [objects-and-metadata](objects-and-metadata.md) | creating and freeing an object, what the field objects do, saving |
| [lists-and-strings](lists-and-strings.md) | the lists, growing and searching them, the interned strings |
| [memory-pools](memory-pools.md) | the game's memory pools and their sizes, building a pool, finding the pool of an address |
| [arena-allocator](arena-allocator.md) | the arena allocator: dlmalloc 2.7 with a repacked chunk header |
| [matrix-primitives](matrix-primitives.md) | `igMatrix44f`: layout, order of products, aliasing, inverses |

## Formats

| Document | About |
| --- | --- |
| [igbinary-format](igbinary-format.md) | the `.igb` format, in which the game stores its objects |
| [afs-archives](afs-archives.md) | `NDMW.AFS` and `AREA.AFS`: what is where, and what a stage loads |
| [model-format](model-format.md) | models: meshes, streams, scenes, figures with bones |
| [textures](textures.md) | how textures are stored and how they reach the meshes |
| [sound-format](sound-format.md) | sounds: the cues of a stage, the banks, how they are played |

## Rendering

| Document | About |
| --- | --- |
| [drawing](drawing.md) | from the scene to the commands: the nodes, culling, state, order |
| [p2-renderer](p2-renderer.md) | the renderer's side of the CPU: state, draws, packets, showing a picture |
| [p2-lighting](p2-lighting.md) | lighting: a stage's lights, hard and soft, the rule, which program |
| [gs-dumps](gs-dumps.md) | reading what the GS received, from a PCSX2 dump |
| [vu1-microcode](vu1-microcode.md) | the VU1 microcode: its programs, their sizes and the features they stand for |
| [vu1-programs](vu1-programs.md) | what the VU1 programs compute: the VU1 data memory, and the rules of the matrices, transforms, lighting, skinning, texture coordinates, fog, sprites, particles, clipping and packets |
| [camera](camera.md) | a stage's camera, the projection and the camera controller |
| [viewer-scene-info-manager](viewer-scene-info-manager.md) | what is left of Alchemy's viewer |

## Lua

| Document | About |
| --- | --- |
| [script-engine-lua](script-engine-lua.md) | the interpreter and the 116 functions the game gives it |
| [lua-loading-ownership](lua-loading-ownership.md) | how scripts are loaded, named and freed |
| [lua-decompilation](lua-decompilation.md) | how the scripts were decompiled |
| [lua-tree-layout](lua-tree-layout.md) | how `lua/` is laid out |

## The game's systems

| Document | About |
| --- | --- |
| [game-ram](game-ram.md) | `beNDMWGameRam`: common and per-player data, stats, growth |
| [messenger](messenger.md) | how managers and scripts send each other messages: receivers, arguments, delays |
| [model-controller](model-controller.md) | a model's sequences and their commands, waits, hit boxes, shared menu models |
| [model-actions](model-actions.md) | the parts of an action, the clocks, and when an action ends |
| [mdl-pe-base](mdl-pe-base.md) | the base of player and enemy models: status effects, evolution forms |
| [mdl-player](mdl-player.md) | the player's model: attacks, guard, combos |
| [hit-land](hit-land.md) | the hit and land checks |
| [material-contact](material-contact.md) | areas of a stage that run a script when a player enters or leaves |
| [target-object](target-object.md) | which actor a model aims at |
| [demo-manager](demo-manager.md) | how scripted scenes are queued and played |
| [movie-controller](movie-controller.md) | playing a movie, skipping it, and what runs after |
| [layer-control](layer-control.md) | showing and hiding named layers of the scene, and all children of a switch |

## Menus, windows and saving

| Document | About |
| --- | --- |
| [title-menu-controller](title-menu-controller.md) | the title, its menu and the options |
| [load-screens](load-screens.md) | joining, creating and calling a Digimon, the memory card, the name, the difficulty, saving |
| [save-card-api](save-card-api.md) | the memory-card API |
| [windows](windows.md) | windows, their children and states, texts, choices, lists with pages |
| [service-menus](service-menus.md) | who opens the status screen and the shops; the shops' stock |
| [selectctrl](selectctrl.md) | the menu cursors, and the pad |
| [status-list-windows](status-list-windows.md) | the status screen's windows |
| [shop-windows](shop-windows.md) | the shops, the bank, the card shop, the Digilab; what X-Data buys |

## CRI middleware

| Document | About |
| --- | --- |
| [cri](cri.md) | CRI's sound and movie libraries: what is linked, which file does what, where the names come from |
| [cri-sound](cri-sound.md) | how a sound gets from the disc to the speakers; threads; sound banks |
| [cri-movie](cri-movie.md) | how a movie is played |

## Runtimes and the Sony SDK

| Document | About |
| --- | --- |
| [runtime-metrowerks](runtime-metrowerks.md) | start-up, `new` and `delete`, the C++ exception handler |
| [sony](sony.md) | Sony's libraries: what each does, how they reach the I/O processor, the kernel patches |
| [vendor-spellings](vendor-spellings.md) | odd lines in CRI's and Sony's files that hold the match |

## The binary and what it is made of

| Document | About |
| --- | --- |
| [binary](binary.md) | the ELF, its memory map and entry point, the Ghidra import, the kernel syscall stubs |
| [toolchain](toolchain.md) | the original compilers, and signs that tell their builds apart |
| [module-map](module-map.md) | which stretch of the image is which library (`config/SLUS-20836/regions.tsv`) |
| [function-inventory](function-inventory.md) | how `config/SLUS-20836/symbols.txt` is built, the reviewed extents, and the scan for code no symbol owns |
| [data-regions](data-regions.md) | what the 1.4 MB that is not code is, and what is still unidentified |
| [platform-boundary](platform-boundary.md) | what a port has to replace: the engine's PS2 classes, who touches the hardware |
| [rtti-and-vtables](rtti-and-vtables.md) | MWCC's RTTI and vtable layout, class names, virtual calls |
| [exception-unwind](exception-unwind.md) | the exception index and tables: ranges, cleanup chains, what they say about the source |

## The build and the method

| Document | About |
| --- | --- |
| [matching-decomp](matching-decomp.md) | how the matching build works, and what counts as matched |
| [build-profiles](build-profiles.md) | one file, one compiler and flag set: `config/SLUS-20836/units.tsv`, and what each library was built with |
| [emitted-functions](emitted-functions.md) | a file's row in `unit-objects.json`: functions, data and texts the compiler adds |
| [compiler-object-verification](compiler-object-verification.md) | what the check compares, and what it cannot see |
| [understanding-shapes](understanding-shapes.md) | a function stopped matching: what one sees, why, and what to write instead |
| [register-allocation](register-allocation.md) | how the compiler hands out registers, and the tools that say which edit would change them |
| [mwcc-pragmas](mwcc-pragmas.md) | the compiler's pragmas: which are in use, which are not allowed |
| [sd-prologue](sd-prologue.md) | Sony's compilers: which code they built, and how it differs |
| [classes](classes.md) | how the engine's and the game's classes are declared, where they differ from the Alchemy kit, the spellings they need |
| [naming](naming.md) | where names live, how they are applied, what counts as one |
| [source-approvals](source-approvals.md) | the inline `asm` and `volatile` the owner approved, each with its evidence |
| [assembly-sources](assembly-sources.md) | the hand-written `.S` routines the owner approved |
| [asm-body-matches](asm-body-matches.md) | why retail instructions wrapped in `asm` are not kept, and what MWCC's assembler does to a body |
| [progress-metrics](progress-metrics.md) | what the progress numbers mean and how they are generated |
| [debt-ratchet](debt-ratchet.md) | the counters that may only go down |
| [oracle-runner](oracle-runner.md) | the full check from a clean checkout, and the stamp the pre-push hook reads |
