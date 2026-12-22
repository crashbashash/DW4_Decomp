# igCriMovieCodec: the Sofdec codec

`igCriMovieCodec` is the `igMovieCodec` the movie manager creates for FMV: it plays a Sofdec stream
through CRI MWSFD (`MWSFD/PS2EE Ver.3.33s281`) or, for an ADX-only movie, an audio stream through CRI
ADXT, and copies each decoded frame into the GS frame buffer. Each open movie keeps its handles in an
`igCriMovieData` object held in `igMovieInfo::_userdata`: the MWPLY handle (`_mwply`) and its work area
(`_cprmbuf`), the ADXT handle (`_adxt`) and its work area (`_adxwork`). The source is
`src/movie/igCriMovieCodec.cpp`, one whole-file unit (`movie_igCriMovieCodec` in `units.tsv`, `0x337410` up to
`0x338ed0`; its members in `unit-objects.json`). The visual context frames are sent through is held in
`g_criMovieVisualContext`, an `igSmartPointer<igPsx2VisualContext>` the file defines: its static initialiser
(`0x5216a0`) registers the pointer's destructor (`0x338e50`, the last function of the unit) to release it at exit.

## Slots

The `igMovieCodec` base returns 0 from every slot from 21 to 29; the codec overrides them. Slots 1, 2 and 11 are
igObject's field hooks: `igObject::construct` calls slot 1 (`userAllocateFields`) once the field values are
constructed, `igObject::destruct` calls slot 2 (`userDeallocateFields`) before destructing them, and
`igObject::userResetFields` calls slot 11 (`userResetFields`) after resetting them. The codec slots are named by their
callers: the movie manager keeps a codec for reuse when slot 21 says so and opens, starts, pauses and closes
movies through slots 23–26; `igMovieRenderer::initializeDrawing` hands each movie and its visual context to
slot 28, and the renderer's slots 24 and 22 run slot 27 and slot 29 on every movie.

| slot | function | what it does |
| --- | --- | --- |
| 1 | `igCriMovieCodec::userAllocateFields` | after igObject's hook, installs `igCriMovieCodec::criMalloc` / `igCriMovieCodec::criFree` with the codec as context through `mwPlySetMallocFn`, so MWSFD's work areas come from the codec's pool |
| 2 | `igCriMovieCodec::userDeallocateFields` | igObject's hook only |
| 11 | `igCriMovieData::userResetFields` | `igCriMovieData`'s: after igObject's hook, clears `_mwply`, `_adxt` and `_macroFunction` |
| 20 | `igCriMovieCodec::getMeta` / `igCriMovieData::getMeta` | the class's meta object |
| 21 | `igCriMovieCodec::isReentrant` | returns 1; the manager keeps a codec in its list, for later movies naming the same codec, only when this slot says so |
| 22 | `igCriMovieCodec::setContext` | takes the visual and audio contexts the movies play through and, on the first call only, initialises MWSFD (`mwPlyInitSfdFx`) for the display's refresh rate: 59.94 Hz for an NTSC video mode, 50 Hz for PAL and 60 Hz when the visual context reports neither |
| 23 | `igCriMovieCodec::loadMovie` | opens a movie: finds its file (an AFS entry through `igAdx::findAfsFile`, otherwise a plain path), reads the first ten sectors to tell a Sofdec stream from an ADX one (`mwPlyGetHdrInf`, then `ADXT_GetHdrInfo`; an AHX or unknown file is refused with a report) and takes a Sofdec stream's size, creates the MWPLY handle with its work area and, for ADX, the ADXT handle, sets the audio channel and volume, starts the stream (a looping movie through the `Lp` entry points) and keeps the handles in a new `igCriMovieData` in `_userdata`; returns 0 when the movie cannot be opened |
| 24 | `igCriMovieCodec::unloadMovie` | closes a movie: stops and destroys the ADXT handle if there is one, destroys the MWPLY handle, frees both work areas through `igCriMovieCodec::criFree` and clears the fields |
| 25 | `igCriMovieCodec::playMovie` | starts or resumes: sets `_state` to 0, then releases the ADXT pause (`ADXT_GetStatPause` / `ADXT_Pause`) or the MWPLY pause (`mwPlyIsPause`, then the handle's pause entry) |
| 26 | `igCriMovieCodec::pauseMovie` | stores the requested `_state`, then pauses whichever player is running |
| 27 | `igCriMovieCodec::nextFrame` | per-frame update (`mwPlyGetCurFrm` / `mwPlyRelCurFrm`) |
| 28 | `igCriMovieCodec::initializeDrawing` | allocates the upload packet for the movie's size and takes a reference to the `igPsx2VisualContext` it is sent through |
| 29 | `igCriMovieCodec::releaseDrawing` | frees the upload packet |
| 30 | `igCriMovieCodec::checkState` | reconciles the player with `_state`: a movie marked paused whose player runs goes through slot 26, a movie marked playing whose player is paused through slot 25 |

`igMovieInfo::_type` 2 selects the ADXT path; `_state` 1 is paused and 0 playing. Both pools (the packet's and
the work areas') are the codec's own when `g_useOwnerAllocator` is set and the `kIGMemoryPoolHandleUser0` pool
otherwise.

## Frame upload

`g_criMovieUploadPacket` is one DMA chain, sized by slot 28 as six quadwords per 16x16 macroblock tile plus
ten, rounded up to 256 bytes and aligned to 64. `CriMovie_SubmitFrame` fills it through
`CriMovie_BuildFrameUpload`, records its size in `g_criMovieUploadPacketSize` and hands it to the visual
context with `igPsx2VisualContext::callDmaChain`. The frame goes to y 448 while
`igPsx2VisualContext::isDisplayingFirstBuffer` holds and to y 0 otherwise. With no packet allocated it warns
once (`g_criMovieDmaWarningMuted`) that the DMA transfer was never opened.

`CriMovie_BuildTileUpload` writes the chain: a `cnt` tag and a GIF A+D block setting
`BITBLTBUF` and `TRXREG` to a 16x16 PSMCT32 transfer, then for every tile, column by column, a `cnt` tag, a GIF tag, `TRXPOS` for the
tile and `TRXDIR`, an image GIF tag of 64 quadwords and a `ref` tag to the tile's 1024 bytes of decoded image,
and finally a `ret` tag when the chain is called (as `CriMovie_SubmitFrame` calls it) or an `end` tag when it is not. Wider than 640 pixels it sends 40
columns; taller than 448 lines it sends 28 rows from the middle. The packet helpers are `Dma_SetTag`
(QWC, PCE, ID, IRQ, ADDR, SPR), `Gif_SetTag` (NLOOP, EOP, PRE, PRIM, FLG, NREG, REGS), `Gif_SetAd` and the
four register writers `Gif_SetBitbltbuf`, `Gif_SetTrxpos`, `Gif_SetTrxreg` and `Gif_SetTrxdir`.

## Callees

The ADXT names (`ADXT_Destroy`, `ADXT_Stop`, `ADXT_Pause`, `ADXT_GetStatPause`) are each function's own
parameter-error message. `mwPlyIsPause` sits among the `mwSfd*` entry points and reports an invalid
`SFD_GetPaStat` value. `mwPlySetMallocFn` stores the allocate and free callbacks and their context in the
MWSFD work area that `MWSFD_Malloc` reads. `igMemory::igMallocAlignedFromPool` is the aligned counterpart
of `igMemory::igFreeToPool`: it calls the pool's `mallocAligned`. The `igSmartPointer<igCriMovieData>` destructor (0x3387d0) is what slot 23 calls to drop its held movie data.

## Open questions

- `mwPlyIsPause` and `mwPlySetMallocFn` are named from behaviour; the library's own spellings are unknown.
- The slot names (`userAllocateFields`, `userDeallocateFields`, `IsReusable`, `Play`, `ReleaseDrawing` and the rest) come
  from their callers and what they do; no string spells Alchemy's own. Slot 25 both starts a movie (the manager's
  "Failed to start movie" follows it) and resumes a paused one; `Play` covers both.
  `igReportError` is the level-1 (`ERROR`) report, the sibling of `igReportNotice`.
- `igPsx2VisualContext::isDisplayingFirstBuffer` returns whether the GS buffer index the flip toggles is 0;
  whether that index is the displayed or the drawn buffer is not settled.
- A movie's `_type` becomes 2 in slot 23 when the stream's header says ADX (format 1); no movie table was read to see
  which movies carry it.
- The MWPLY handle and its 14-entry function table are declared in `include/dw4/cri/mwply.h`, which the codec and
  `src/cri/mwsfsfx.c` share.
