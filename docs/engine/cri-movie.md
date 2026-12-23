# How a movie is played

How the opening movie is played: the engine's codec, the player (MWSFD) and its engine (SFD). [What the libraries are](cri.md).

## The engine's side

`igCriMovieCodec` ([source](../../src/movie/igCriMovieCodec.cpp)) is the [movie manager](movie-controller.md)'s codec for Sofdec. Opening a movie reads ten sectors to see whether it is a Sofdec stream or only ADX, takes the size from the header and makes the player with memory of the codec's pool. The refresh rate is 59.94 for an NTSC display, 50 for PAL.

Each frame it asks for the present picture (`mwPlyGetCurFrm`) and gives it back afterwards. A picture is a row of tiles of 16 x 16 pixels, 32 bits each, column after column. A DMA chain copies them into the frame buffer that is not shown, a tile at a time: six quadwords of commands for each, and a reference to its 1,024 bytes. Pictures wider than 640 are cut to 40 columns, taller than 448 to
the 28 middle rows.

## The player

```
file -> MWSTM -> [joint] -> MPS -> video -> MPV -> IPU -> pictures -> SFX -> the program
                               \-> sound -> ADXT
```

`MWSFD` is what the program calls (`mwPly…`); it has eight players. `SFD` does the work, as a chain of modules with buffers between them. A handle has nine places for them: input, taking apart, video, sound, video out, sound out, two more outputs, user data. Every module is the same table of 14 functions, so any can be exchanged, for example against one of the program's own.

The settings are 100 numbered *conditions* (`SFD_COND_…`), with defaults for all players and a copy in each.

**Servers.** The work is spread over the threads of [ADXM](cri-sound.md#threads): files, decoding in idle time, and the clock at the vertical blank. While decoding runs, the game's scratchpad (16 KB) is moved out and Sofdec's moved in (`mwPlySaveRsc`), by DMA.

**Time.** The sound is the clock where there is one, else the vertical blank, else a function of the program's. A picture has its time from the stream's time stamps, or from its number and the rate where there are none; `SFTST` smooths what the sound says. A picture that is late is skipped, B pictures first.

**Pictures.** CRI's MPV reads the headers of the stream (and M2V those of MPEG-2). Its own decoder of macroblocks is not in this build: Sony's [libmpeg](sony.md#libmpeg) decodes the pictures through the IPU (`sfmpvps2`). CRI feeds it through a ring of 512 KB. Each decoded picture carries its type, number, time, counts of errors, and the user data of the stream.

**Conversion.** `SFX` turns the decoder's planes into what the program wants, with tables for colour, alpha and depth that `CFT` makes. Letters in the stream's user data (`CRITAGS`, SUD) can say how a picture is to be treated.

**Joining.** `LSC` holds up to 16 file ranges and feeds them one after the other. A running total of each file's samples keeps the time right over the joints.

## Types

`MwsfdPly` (696 bytes) is a player, `SfdPly` (14,072) its engine's handle with all modules' work inside, `MpvHn` (1,024) a decoder. `MwsfdFrm` begins like the kit's public `MwsfdFrmObj`.

## Mistakes the source keeps

* `sfply_ChkCondDfl` looks for the end mark of the default conditions one place too early, so each start of the library records the error `0xff000201`. Nothing reports it, and it hides any later one.
* `MWSST_Reset` and `MWSST_Destroy` give `MWSST_Stop` the wrong handle.
* `mwply_SetSeqSizeCbFn` writes a function's object and then the function into the same condition, so the object is lost.
* `MPV_IsEmptyPpic` looks for a B picture at the wrong bits of its header, so an empty P picture is only skipped before the end of a sequence or a closed group.
* With 59.94 frames, `sftim_Tc2Time59D` drops two numbers in a minute and `sfmpv_Pts2Tc` four.
* `mwPlyEntryDecExecCb` and `mwPlyEntryDecSkipCb` test the handle after they have used it.
* `SFXZ_GetZfrmRange` leaves the far end unset when a Z movie has no table of ranges.
* `MWSFD_SetMaxAlpha` calls itself `MWSFD_GetMaxAlpha` in its message.

## Open questions

* Members of `SfdPly` that are cleared or copied and never read.
* What the four numbers and the letter before them say at the end of the SUD record. The game's movies leave them out: their record is `02ANPP`.
* `MPV_IsDecodable`, `mwply_ExecTime` and others that nothing calls: their names are the likeliest reading.
