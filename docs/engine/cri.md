# CRI's libraries for sound and movies

Sound and movies are done by the PS2 libraries of the Japanese company CRI Middleware, linked into the program: **ADX** for sound (`0x25b248` to `0x27ede0`) and **Sofdec** for movies (`0x280b98` to `0x2b5d50`). CRI built them in October 2004 with Sony's GCC 2.96. Their source here is
in `src/cri/` and `include/dw4/cri/`, 107 files.

How they work is in two pages, [CRI sound](cri-sound.md) and [CRI movies](cri-movie.md). The game uses them through [igAdx](sound-format.md#cris-library) and [igCriMovieCodec](cri-movie.md#the-engines-side). This page says what is there, where the names come from and what to
know before changing a file.

## What is linked

Each library has its name, version and date as a text in the program.

| Library | Version | For |
| --- | --- | --- |
| ADXT | 9.31s281 | playing an ADX sound: the handle, its server, seamless playing |
| ADXB, ADXSJD, ADXPD | | decoding: one block, a stream, the queue of blocks |
| ADXSTM, ADXF | 7.18 | reading a file as a stream, archives |
| ADXPS2 (ADXM) | 2.57 | the threads |
| PS2RNA, SJRMT, SJX, DTX, DTR | 1.30, 1.03, 1.08, 1.08, 1.06 | sound to the I/O processor |
| cvFs, with DVCI, HTCI, MFCI, SRD | 2.37, 2.71, 2.69, 1.09, 2.22 | files: disc, development host, memory; reading sectors |
| SJ (SJRBF, SJUNI, SJMEM), SVM | 6.28, 1.54 | stream joints; locks and servers |
| LSC | 2.18 | a list of files played as one stream |
| SNDF | 2.09c | sound banks |
| ADXENC, PL2ENC, SKG, CFG | 1.09, 1.01, 0.64, 1.002 | encoding ADX, Dolby Pro Logic II, keys, settings. The game uses none of them for anything |
| MWSFD | 3.33s281 | the movie player |
| SFD | 1.946 | its engine: streams, buffers, time |
| MPS | 1.924 | taking a movie apart into picture and sound |
| MPV, M2V | 1.933, 1.945 | MPEG pictures |
| SFX, CFT, SFH, SUD | 2.08, 1.57, 1.19, 0.05 | picture formats, colour tables, the movie's header, user data |

## Files

The program has no file names. The order of the code, the texts and the data shows where one ends: each file has its texts and variables together, in the order the functions use them, and most libraries begin with their version text or a function that sets the library up.

| Files | |
| --- | --- |
| `adxt`, `adxtsvr`, `adxtinit`, `adxtsml`, `adxhdr` | ADXT: calls, the server, setting up, seamless playing, the header |
| `adxb`, `adxdcd`, `adxpd`, `adxsjd` | decoding |
| `adxwav`, `adxaiff`, `adxau`, `adxspsd`, `adxac3`, `adxahx` | other formats; no decoder for the last two is linked |
| `adxstm`, `adxf`, `adxfssvr`, `adxdvd`, `adxhst`, `adxmfs` | streams, archives, the file thread's pass, choosing disc, host or memory |
| `adxps2`, `adxmsg`, `adxerrs`, `adxcrs`, `cricfg` | threads, messages, errors, the lock, settings |
| `adxrna`, `ps2rna`, `dtx`, `dtr`, `sjrmt`, `sjx` | to the I/O processor |
| `cvfs`, `dvci`, `htci`, `mfci`, `srd` | files |
| `sjrbf`, `sjuni`, `sjmem`, `sjutl`, `sjcrs`, `sjerr`, `svm`, `lsc` | joints, tags, locks, servers |
| `adxamp`, `adxenc`, `adxtpl2`, `pl2enc`, `skg` | levels, encoding, Pro Logic, keys |
| `sndf`, `sndfcmd` | banks |
| `mwsfcre`, `mwsffrm`, `mwsfd`, `mwsfply`, `mwsfrna`, `mwplyprm`, `mwsfdrsc`, `mwsfsfx`, `mwsflsc`, `mwsfsst`, `mwsfsvr`, `mwstm` | the player: creating, pictures, library, control, volume, settings, scratchpad, conversion, seamless playing, additional stream, server, file |
| `sfdlib`, `sfdply`, `sfdcond`, `sfdbuf`, `sfdtrn`, `sfdring`, `sftim`, `sfdtst`, `sfdrec`, `sfdsync`, `sfdana`, `sfdhdr` | its engine: library, handle, conditions, buffers, connections, time stamps, time, steadying it, seeking, joined files, looking at a stream, the header |
| `sfmps`, `sfmpv`, `sfmpvps2`, `sfadx`, `sfdusr`, `sfdsup`, `sfdout`, `sfdainf` | the parts it drives: taking apart, pictures, IPU, sound, and the program's own ends |
| `mps`, `mpsdmx`, `mpsutl`, `startcode` | MPS |
| `mpv`, `mpvapi`, `mpvhdr`, `mpvhook`, `mpvinst`, `m2vlib`, `m2vhdec`, `m2vfrm`, `m2vget`, `m2verr`, `mcpnot`, `cmptime` | MPV and M2V |
| `sfx`, `sfxcnv`, `sfxa`, `sfxz`, `cft`, `sfh`, `sud` | formats |

**Where a border is not sure:** between `mwsfd` and `mwsfply` (three addresses fit, `0x2952d0`, `0x295320`, `0x295358`), `mwsfdrsc` (its three empty functions at the end may be a file `mwsfdsee`), `mps`/`mpsdmx` and `mpvapi`/`mpvhdr`, the start of `adxpd`, of `sfadx` and of `sfx`, `sfdring` (from `sfdply`),
`sfdsup` (from `sfdlib`), `adxmsg`, and the first functions of `sfmpvps2`.

## Names

CRI's own names were found in this order: the program's own messages; the libraries of CRI's kit of 2002, whose debugging information also names members of structures ([recvx-decomp-cri](https://github.com/SkeletonPicture/recvx-decomp-cri)); Street Fighter III 3rd Strike of 2003 ([3s-decomp](https://github.com/crowded-street/3s-decomp));
the names proven in three games' unstripped builds and the CRI source of Resident Evil 4 in the [Persona 4 decompilation](https://github.com/Raikaru/Persona4-Decompilation); the symbols of Resident Evil 4 for the GameCube ([adonis-singh/re4](https://github.com/adonis-singh/re4)). A function that changed since keeps the name when
its place among its neighbours is the same.

The rest are ours, in CRI's manner. Each name's source and how sure it is stands beside it in `config/SLUS-20836/names/CriAdx.tsv`, `CriSofdec.tsv`, `CriDevices.tsv`, `CriMfci.tsv` and `CriMovieCodec.tsv`. Members called `rsv` are cleared or copied and never used. SNDF is in no other build, so all its names are ours, read
from what the sound processor's module does with each command.

## Before changing a file

They compile with Sony's GCC 2.96, `-O2 -G0 -ffunction-sections`, one whole file at a time ([build profiles](build-profiles.md), [the compiler](sd-prologue.md#the-cri-and-newlib-compiler)). `cvfs` alone also has `-fno-strict-aliasing`; on all files the flag breaks about fifty. Odd-looking code in them often decides the order of instructions: see
[spellings that must stay](vendor-spellings.md). `sfxz` has one function in assembly, `sfxzmv_GetZfrmInf`: it was compiled with a later compiler ([approval](source-approvals.md)).

Mistakes of the original that the source keeps are listed at the end of the two pages.
