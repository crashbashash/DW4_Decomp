# The PS2 renderer

`p2` is the part of Alchemy that knows the PS2: it turns what the engine wants drawn into packets for the two chips that draw, the VU1 (vertices) and the GS (pixels). `igPsx2VisualContext` ([psx2/](../../src/engine/gfx/psx2)) is the engine's side
of it and calls the functions below; nothing else does. What comes before is in [how a picture is drawn](drawing.md).

| File in `src/engine/` | What it holds |
| --- | --- |
| `p2core.cpp` | drawing state, the table of VU1 programs, opening and closing the display, display lists |
| `renderState.cpp` | choosing the VU1 programs for a draw |
| `p2draw.cpp` | drawing vertex arrays |
| `psx2Lighting.cpp` | [lighting](p2-lighting.md) |
| `p2gs.cpp`, `p2vif.cpp`, `p2viewport.cpp` | registers of the GS and the VIF, the viewport |
| `p2texture.cpp` | binding and loading textures |
| `p2multipass.cpp` | several textures in several passes; the game never uses it |
| `psx2ParticleFormat.cpp` | particles |
| `dmaChannel.cpp` | sending packets |
| `p2swap.cpp`, `p2timer.cpp`, `p2watchdog.cpp`, `p2vu0.cpp` | showing a picture, the clock, noticing a hang, the lock for VU0 |
| `p2pool.cpp`, `p2stateCache.cpp`, `p2vu1Symbols.cpp` | records, remembered states, looking up a program's address |

Few functions touch the hardware; the others prepare data:

| Hardware | Functions |
| --- | --- |
| DMA and VIF | `p2StartDmaPacket`, `p2StoreImage`, `p2InitDmaChannel`, `p2InitVifRegisters` |
| GS | `p2readGSPrivRegister`, `p2writeGSPrivRegister`, `p2InitGsInterrupt`; `p2OpenDisplay` and `p2InitReadCircuits` through Sony's library |
| timers | all of `p2timer.cpp`: timer 1 is the clock, timer 0 the alarm |

## A draw

1. **State.** The engine sets states one by one. Each setter writes a field in an image of the GS's registers and marks the register as changed (`p2GsDirtyRegisters`), or marks a kind of state (`p2DirtyFlags`).
2. **Arrays.** `p2SetVertexArrays` and its kin name the positions, normals, colours and texture coordinates.
3. **Programs.** With the first vertex, `p2PrepareRenderState` sends what is marked. From the arrays and the state it makes a mask of features (`p2VertexArrayMask`) and picks for each feature the
   [VU1 program](vu1-microcode.md) that does it. Some programs do several features at once and are taken when nothing stands in between. The list of the chosen programs' addresses goes to the VU1, which runs one after the other.
4. **Vertices.** They go in batches of what the VU1's memory holds. A strip repeats two vertices at the start of a batch, a line strip one. An array that lies suitably in memory is not copied: the DMA fetches it from there, and the VIF is told to leave out the words ahead of it.

The state is kept per *program*, a word that here means one of up to 16 sets of state for drawing in several passes. The game uses set 0.

**VU1 programs on demand.** The programs are 109 KB and the VU1 has room for 16. `p2LoadVuPrograms` loads what a draw needs behind what is there; when there is no room, it throws all but a few resident ones out and begins anew. A program can be loaded anywhere, since its jumps are
relative.

**Display lists.** `p2BeginDisplayList` lets the packets of the following draws go into memory of its own, in blocks of 32 KB. A later picture calls them with one DMA tag. The texture registers are left open and filled in at the call, as a texture may have moved.

## Packets

Three DMA channels are in use: 0 (VIF0), 1 (VIF1, everything for the VU1) and 2 (GIF, textures). Each has a ring of packets: one being filled, some waiting, one under way. Every packet has a number, one higher than the last of its channel.

* **Conditions.** A packet can have conditions (`p2AddDmaPredicate`), and starts when all hold. There are five: the GS has finished what was drawn before, a texture has arrived, a texture may be overwritten, and two for [showing a picture](#showing-a-picture): enough pictures have been shown, and the buffer is off the screen.
* **Waiting for data to be used.** Who gives the renderer data by address keeps the packet's number (`p2GetVif1WaitSequence`) and waits for it before changing the data (`p2WaitDmaSequence`).
* **Afterwards.** Functions can be attached to a packet's end (`p2AddDmaCompletion`) or to the moment the GS has drawn everything so far (`p2AddFinishFunc`).

Reading a picture back from the GS goes through the VIF1 in the other direction, so all channels wait for it (`p2StoreImage`).

## Showing a picture

Two pictures are drawn in turn. `p2SwapBuffers` waits when drawing is more than `p2SwapLatency` pictures ahead, then has the new picture shown at once or at the next vertical blank. The first packet of the picture after that waits until its buffer is off the screen.

## Time

`p2ReadClock` is a 64-bit count at 1/16 of the bus clock, from timer 1. Timer 0 wakes threads that sleep (`p2Sleep`).

The watchdog looks every four seconds whether a wait that was under way last time still is, prints the state and stops the program. `p2WatchdogDisabled` starts at 1 and nothing clears it, so in this game it never does.

## Statistics

`p2GetStatistics` fills a table for the engine's statistics numbers, which are the same on the GameCube and the Xbox. Some of the PS2's counters are declared and read but never written: the numbers of VIF1 and GIF interrupts, the sizes of the transfers, the texture memory in use, and four of
the ten waiting times. The other consoles do not answer those numbers, so what the four were for is not known.

## How the files were told apart

The files' names are ours, except where a message names one. The cuts come from the data: MWCC puts a file's variables together, so where a run of functions uses one block of data and the next run another, a new file starts. That is clear for `p2swap.cpp`, `p2texture.cpp` and `p2timer.cpp`, and weak for `p2viewport.cpp`,
`p2vu0.cpp` and `p2vif.cpp`, whose few variables fit more than one division.

All of it was compiled as C++ with C names for its functions ([build profiles](build-profiles.md)).

## Open questions

* What a display-list mode of 1 means, for which `p2SubmitRecordedVertices` passes no index list on.
* `p2LayoutParticleFormat` and `p2WriteParticleBlockCodes` may belong to the particle file: they are called with its functions, but their data lies with `p2multipass.cpp`.
