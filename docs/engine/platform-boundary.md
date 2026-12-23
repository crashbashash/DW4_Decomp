# What touches the hardware

Which parts of the program work only on a PlayStation 2, and through what the rest reaches them. How many functions that is for each part is in [the parts of the program](parts.md#where-to-cut).

## Three layers

1. **The game and most of the engine** know no hardware. They use general classes: `igFile`, `igThread`, `igVisualContext`, `igController`.
2. **The engine's PS2 classes**, 32 of them, are called `igPsx2…`. All but `igPsx2IopRpcConnection` are derived from a general class, and the rest of the engine only knows that one. Their files, `igPsx2….inc`, stand in the folder of their library in [`src/engine/`](../../src/engine), those for drawing in `gfx/psx2/`.
3. **Below them**: the renderer [p2](p2-renderer.md), [Sony's libraries](sony.md) and [CRI's](cri.md).

The table names the general classes; the PS2 class has the same name with `igPsx2` for `ig`, except where it says otherwise.

| For | General classes with a PS2 version |
| --- | --- |
| threads | `igThread`, `igSemaphore`, `igThreadManager`, `igCallStackTracer` |
| time | `igLongTimer` |
| files | `igFile`, `igFolder`, `igMedia` |
| controllers | `igController`, `igControllerManager` |
| sound | `igAudioContext`; `igPsx2AudioSourceList` is an `igDataList` |
| drawing | `igVisualContext`, the largest by far; `igWindow` |
| pictures | `igClut`, `igImageConvert`; `igPsx2Image` is an `igMemoryImage` |
| vertices | `igVertexArray1_1`, `igVertexArray2`, `igVertexStream`, `igIndexArray`, `igParticleArray`; `igPsx2LongList` is an `igDataList` |
| extensions of drawing | `igBlendEquationExt`, `igDecalExt`, `igDisableExt`, `igMultiTextureExt`, `igPointSpriteExt`, `igScissorExt`, `igUserUCodeExt` |
| shaders | `igPsx2EnvironmentMapShader` is an `igEnvironmentMapShader2` |

The borders have holes. The game itself has classes for the memory card and the sound (`beNDMWMcSlotPS2`, `beCri`), `main` starts modules and threads, and the movie codec writes its picture to the graphics chip.

## Who uses registers

55 functions form the address of a hardware register:

| Registers | Used by |
| --- | --- |
| image processor (IPU) | libmpeg, libipu, and CRI's `viBuf` functions that feed it |
| timers | timer 2: libkernl's time and alarms. Timers 0 and 1: p2's clock and alarms |
| graphics chip (GS) | libgraph, `p2writeGSPrivRegister`, `p2readGSPrivRegister`; CRI's file thread, which colours the background for testing |
| DMA, VIF, VU1 | p2: `p2StartDmaPacket`, `p2StoreImage`, `p2InitDmaChannels`, `p2InitVifRegisters`; libgraph, libdma |
| the link to the I/O processor | libkernl's `sceSifInitCmd` |
| interrupts | libkernl's `VSync2` |

So hardly anything is drawn by writing registers. The program builds lists for the DMA and the [VU1 programs](vu1-programs.md); what the picture looks like is decided there.

## Traps when searching for registers

* The two halves of an address can stand eight instructions apart, and the second often stands behind a call, in its delay slot.
* An address can be made as the next page minus something, so the page alone does not tell.
* The same register has a cached and an uncached address (`0x1000f200`, `0xb000f200`).
* A table can be read from its middle. `mpc.c`'s table of routines is addressed at its ninth entry, so nothing refers to its start, and nothing calls the routines directly. They are used all the same.

## Sony's library descriptors

Each of Sony's libraries has a text of 16 bytes with its name and version, such as `PsIIlibpad  2800`, at the start of its data. Nothing in the program uses them; they tell the version, and where a library's data begins. `tools/sdk_bindings.py` reads them. The table behind libdma's is in truth libmpeg's, and it gave three starts of functions that nothing else
showed (`data/sdk-bindings.json`, used by [the function inventory](function-inventory.md)).
