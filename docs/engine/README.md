# `engine/`: how the game works

The binary, the build, the engine and the game's code. Index of all documents: [`../README.md`](../README.md); game data
and mechanics are in [`../systems/`](../systems/README.md).

## The binary and what it is made of

| Document | About |
| --- | --- |
| [binary](binary.md) | the ELF, its memory map and entry point, the Ghidra import, the kernel syscall stubs |
| [toolchain](toolchain.md) | the original compilers, and how a build is told apart |
| [module-map](module-map.md) | which stretch of the image is which library (`config/SLUS-20836/regions.tsv`) |
| [function-inventory](function-inventory.md) | how `config/SLUS-20836/symbols.txt` is built, the reviewed extents, and the scan for code no symbol owns |
| [data-regions](data-regions.md) | what the 1.4 MB that is not code is, and what is still unidentified |
| [platform-boundary](platform-boundary.md) | which functions touch the hardware, the EE runtime at the front of the image, the SDK's library descriptors |
| [platform-seam](platform-seam.md) | the `igPsx2*` classes and the generic interfaces they implement |
| [rtti-and-vtables](rtti-and-vtables.md) | MWCC's RTTI and vtable layout, class names, virtual calls |
| [exception-unwind](exception-unwind.md) | the exception index and tables: ranges, cleanup chains, what they say about the source |

## The build and the method

| Document | About |
| --- | --- |
| [matching-decomp](matching-decomp.md) | the build, how a function is verified with relocations, the relink, and the source idioms |
| [build-profiles](build-profiles.md) | one file, one compiler and flag set: `config/SLUS-20836/units.tsv`, and what each library was built with |
| [emitted-functions](emitted-functions.md) | whole-file units: the rows of `unit-objects.json`, the fragments of a library, a unit's data, static initialisers |
| [compiler-object-verification](compiler-object-verification.md) | what the verifier checks in a compiled object, literals, and the holes it closes |
| [understanding-shapes](understanding-shapes.md) | the procedure for a function that will not match, the instruments, and the causes found |
| [register-allocation](register-allocation.md) | how MWCC colours registers, the trace and replay tools, and the source forms that move a register |
| [mwcc-pragmas](mwcc-pragmas.md) | the pragmas the b52 and combat compilers accept, what each changes, and whether `src/` may use it |
| [sd-prologue](sd-prologue.md) | the `sd` prologue is Sony EE GCC's: which blocks, and how that compiler builds them |
| [guard-family](guard-family.md) | the `sltu` in a flag test, and the C against C++ difference in one-call wrappers |
| [getvtable-fold](getvtable-fold.md) | the stack-offset fold of the 983 vtable accessors, a property of the compiler build |
| [classes](classes.md) | how the engine's and the game's classes are declared, where they differ from the Alchemy kit, the spellings they need |
| [naming](naming.md) | where names live, how they are applied, what counts as one |
| [source-approvals](source-approvals.md) | the inline `asm` and `volatile` the owner approved, each with its evidence |
| [assembly-sources](assembly-sources.md) | the hand-written `.S` routines the owner approved |
| [asm-body-matches](asm-body-matches.md) | why retail instructions wrapped in `asm` are not kept, and what MWCC's assembler does to a body |
| [progress-metrics](progress-metrics.md) | what the progress numbers mean and how they are generated |
| [debt-ratchet](debt-ratchet.md) | the counters that may only go down |
| [oracle-runner](oracle-runner.md) | the full check from a clean checkout, and the stamp the pre-push hook reads |

## Boot, frame loop and time

| Document | About |
| --- | --- |
| [architecture](architecture.md) | the three layers of the program, managers and infos, where the state is |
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
| [igbinary-format](igbinary-format.md) | the igBinary (`.igb`) format |
| [afs-archives](afs-archives.md) | `NDMW.AFS` and `AREA.AFS` |
| [model-format](model-format.md) | model geometry, in memory and in the pack |
| [texture-packs](texture-packs.md) | texture packs and the order of their pool |
| [inline-textures](inline-textures.md) | the textures the destructible props carry in the stage pack |
| [stage-materials](stage-materials.md) | how world stages bind textures to meshes |
| [sound-format](sound-format.md) | the `ps2_` sound banks |

## Rendering

| Document | About |
| --- | --- |
| [p2-renderer](p2-renderer.md) | the EE side of the renderer: uploads, transfers, state |
| [p2-lighting](p2-lighting.md) | what the EE packs for the VU1 light programs |
| [vu1-microcode](vu1-microcode.md) | the VU1 microcode: its programs, their sizes and the features they stand for |
| [vu1-programs](vu1-programs.md) | what the VU1 programs compute: the VU1 data memory, and the rules of the matrices, transforms, lighting, skinning, texture coordinates, fog, sprites, particles, clipping and packets |
| [vertex-shading](vertex-shading.md) | the light model per vertex, measured from a GS dump |
| [light-modes](light-modes.md) | hard and soft lighting, and shadows |
| [camera](camera.md) | a stage's camera, the projection and the camera controller |
| [viewer-scene-info-manager](viewer-scene-info-manager.md) | what is left of Alchemy's viewer |

## Lua

| Document | About |
| --- | --- |
| [script-engine-lua](script-engine-lua.md) | the interpreter and the 116 functions the game gives it |
| [lua-dependencies](lua-dependencies.md) | the engine code those functions reach (generated) |
| [lua-loading-ownership](lua-loading-ownership.md) | how scripts are loaded, named and freed |
| [lua-decompilation](lua-decompilation.md) | how the scripts were decompiled |
| [lua-tree-layout](lua-tree-layout.md) | how `lua/` is laid out |
| [lua-numeric-audit](lua-numeric-audit.md) | number literals in the decompiled scripts |

## The game's systems

| Document | About |
| --- | --- |
| [game-ram](game-ram.md) | `beNDMWGameRam`: common and per-player data, stats, growth |
| [item-database](item-database.md) | the item classes and the database lookups |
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
| [layer-control](layer-control.md) | showing and hiding named layers of the scene |
| [switch-control](switch-control.md) | switching all children of a scene switch |
| [runtime-plugins](runtime-plugins.md) | the two plug-ins that create the game's managers |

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
| [cri](cri.md) | the landing page: libraries, versions, address ranges, how they are compiled, where the names come from |
| [cri-movie-codec](cri-movie-codec.md) | the engine's movie codec over CRI's players |
| [cri-cvfs](cri-cvfs.md) | the file-system layer |
| [cri-dvci](cri-dvci.md) | the disc device |
| [cri-htci](cri-htci.md) | the host-file device |
| [cri-mfci](cri-mfci.md) | the memory-file device |
| [cri-srd](cri-srd.md) | the sector read driver |
| [cri-lsc](cri-lsc.md) | the link stream controller |
| [cri-dtr-dtx](cri-dtr-dtx.md) | data transfer between EE and IOP |
| [cri-adxt](cri-adxt.md) | the ADXT playback handle and server |
| [cri-adxt-files](cri-adxt-files.md) | ADXT's smaller files |
| [cri-adxf-files](cri-adxf-files.md) | ADPCM decoding, errors and AFS files |
| [cri-adxb](cri-adxb.md) | the ADX decoder core |
| [cri-adxsjd](cri-adxsjd.md) | the stream-joint decoder |
| [cri-adxstm](cri-adxstm.md) | file streams and the PS2 file-system setup |
| [cri-adxenc](cri-adxenc.md) | the ADX encoder |
| [cri-adx-small-files](cri-adx-small-files.md) | SPSD and WAV readers, locks, configuration |
| [cri-adxamp-readers-skg](cri-adxamp-readers-skg.md) | ADXAMP, AIFF and AU readers, SKG |
| [cri-convjobs](cri-convjobs.md) | the conversion-job table |
| [cri-ps2rna-sj](cri-ps2rna-sj.md) | Pro Logic II, the IOP renderer, stream-joint helpers |
| [cri-sj-svm](cri-sj-svm.md) | stream joints and the server manager |
| [cri-sndf-cft](cri-sndf-cft.md) | the sound driver's EE side, colour-conversion tables |
| [cri-mwsfd-core](cri-mwsfd-core.md) | the Sofdec player: frames, core, control |
| [cri-mwsfd-settings](cri-mwsfd-settings.md) | its settings and getters |
| [cri-mwsfd-files](cri-mwsfd-files.md) | seamless play, server and streams |
| [cri-mpv-mwsfcre](cri-mpv-mwsfcre.md) | MPEG video core and player creation |
| [cri-mwsfsfx](cri-mwsfsfx.md) | frame conversion over SFX |
| [cri-sfx-sud](cri-sfx-sud.md) | SFX, user data and timers |
| [cri-sfd-core](cri-sfd-core.md) | the Sofdec core |
| [cri-sfd-files](cri-sfd-files.md) | the Sofdec player library's files |
| [cri-sfh-files](cri-sfh-files.md) | output handlers, headers, alpha |
| [cri-mps-mpv-files](cri-mps-mpv-files.md) | the MPS demultiplexer, MPV headers |
| [cri-startcode](cri-startcode.md) | the MPEG start-code scanner |

## Runtimes and the Sony SDK

| Document | About |
| --- | --- |
| [runtime-metrowerks](runtime-metrowerks.md) | start-up, `new` and `delete`, the C++ exception handler |
| [sony-libkernl-files](sony-libkernl-files.md) | libkernl: klib to kprintf |
| [sony-libkernl-sif](sony-libkernl-sif.md) | libkernl: SIF command and RPC |
| [sony-libkernl-iop-clients](sony-libkernl-iop-clients.md) | libkernl: files, IOP heap, ELF loading |
| [sony-libkernl-sys](sony-libkernl-sys.md) | libkernl: IOP reset, TLB, timers, alarms, the kernel patches |
| [sony-libpad](sony-libpad.md) | the pad library |
| [sony-libcdvd](sony-libcdvd.md) | the disc library |
| [sony-libdma](sony-libdma.md) | the DMA library |
| [sony-libmpeg-decoding](sony-libmpeg-decoding.md) | libmpeg: decoding |
| [sony-libmpeg-files](sony-libmpeg-files.md) | libmpeg: output, interface and handlers |
| [sony-small-libraries](sony-small-libraries.md) | libgraph, libipu, libsdr and libmc |
