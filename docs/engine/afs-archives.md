# The two archives, and what is in them

Almost all of the game's data is in two archives of the CRI format AFS. `NDMW.IGB` names most of what is in them; [disc-files.tsv](../../data/disc-files.tsv) has the developers' name of every file.

| File | Entries | Bytes | Holds |
| --- | ---: | ---: | --- |
| `NDMW.AFS` | 972 | 727,056,384 | music, stages, characters, weapons |
| `AREA.AFS` | 1,382 | 511,082,496 | three movies, then everything that exists once per language: texts, databases, title and loading screens |
| `NDMW.IGB` | | 106,350 | the names of the entries |
| `OUTER.DAT` | | 204,800,000 | zeros. It fills the disc |
| `CDVD.FIC` | | 30 | the names of the three files the game wants to find quickly |

An archive starts with `AFS\0`, the number of entries, and an offset and a size for each entry, all 32-bit numbers. The entries follow at multiples of 2,048 bytes.

## Names

`NDMW.IGB` is an [`.igb` file](igbinary-format.md) with an `igAdxAfsFile` for each named entry: `_name`, `_ptNumber` (0 for `NDMW.AFS`, 1 for `AREA.AFS`) and `_fileNumber`. It names all of `AREA.AFS` and 697 entries of
`NDMW.AFS`; one more record is called `NONE` and has the number -1.

```sh
python3 scripts/igb.py NDMW.IGB --names                      # name, archive, entry
python3 scripts/igb.py NDMW.IGB --names | grep -P 'NDMW.AFS\t140$'   # stag0102.igb
```

**The names in this project are the developers' own.** An AFS archive ends with a list of its files: 48 bytes for each, 32 for the name, then the date and the size. On the PS2 discs only four letters of a name are left
(`soun`, `stag`). The archives of the Japanese Xbox version still have all names in full, and their files are the same ones at the same places: the 2,079 names in `NDMW.IGB` agree, capitals apart, and the music is the same byte for byte.
[disc-files.tsv](../../data/disc-files.tsv) holds them for all 2,354 entries: archive, entry, folder, name. The folder is that of `NDMW.IGB`; for a stage's two large files, which that list leaves out, it is the stage whose file list names them.

```sh
python3 scripts/igb.py NDMW.AFS --names | grep -P '\t621$'    # stag0102/zzzLight.igb
```

The entries `NDMW.IGB` does not name are reached by number. In a file list and in the sound data `[0.620]` stands for entry 620 of `NDMW.AFS`.

### `NDMW.AFS`

| Entries | Names | Holds |
| --- | --- | --- |
| 0–78 | `*.adx`, not in `NDMW.IGB` | music, ambience and some long effects, ADX |
| 79 | `bectext.igb` | the font of the engine's messages |
| 80–136 | `dng*.igb` | the file lists of the dungeon stages |
| 137–177 | `stag*.igb` | the file lists of the other stages |
| 178–832 | below | the stages |
| 833–896 | `m_`, `p_`, `q_`, `s_` and a name | the 16 playable Digimon, four files each |
| 897 | `sbiallse.igb` | the sounds every stage uses |
| 898–971 | `w_*.igb` | weapons |

A stage has a run of entries. The first two are the large ones, and `NDMW.IGB` does not name them:

| Name | Holds |
| --- | --- |
| `soundPack.igb` | sounds: the [banks](sound-format.md), the list of the stage's sounds, which model action plays which |
| `zzzLight.igb` | everything else: models, animation, layers, collision, cameras, scripts |
| `aaacamera.igb`, `aaacameral.igb`, `acmr_pack.igb` | cameras, in the dungeons |
| `generatorh.igb`, `generatorn.igb`, `generatorv.igb` | the generators for the three difficulties ([spawning](../systems/enemy-spawn-system.md)) |
| `lh_pack.igb`, `ls_pack.igb` | textures for the hard and the soft light ([textures](textures.md)) |

### `AREA.AFS`

| Entries | Names | Holds |
| --- | --- | --- |
| 0–2 | `aeu_`, `ajp_`, `aus_opening.sfd` | the opening movie for Europe, Japan and America |
| 3–695 | `eng_`, `fra_`, `ger_`, `ita_`, `jpn_`, `spn_`, `usa_pack.igb` | a stage's texts and the font for them, and the game's [databases](../systems/items.md#the-databases). Each stage has its own seven |
| 598–653 | `aeu_`, `ajp_`, `aus_pack.igb` | screens that differ between the regions, among the packs above |
| 696–1381 | `ldag*.igb`, `ldg*.igb` | a stage's loading screen, seven languages each |

The databases are the same in all language packs, texts aside, and are stored once in each: 665 copies.

### What the names tell

* **Music** begins with where it is heard: `AM_` ambience, `BT_` battle, `DG_` dungeon, `DM_` scene, `QS_` quest, `RM_` room, `ST_` stage. Small letters are effects too long for a [bank](sound-format.md#banks), named like the
  effects of the model that makes them. A file's name is not always what the scripts ask for: a stage's sound data gives it one of its own, and four files answer to `AM_DUNGE`.
* **Not used:** no stage's sound data has `BT_WIN01.adx` and `cmFIRE.adx`. `w_sp0203.igb` is the only weapon file that no weapon of the database names.
* **Gaps:** there is no `AM_BOS04`, `stag0402`, `stagIS01` to `06` and `14` to `19`, or `stagML01` and `03` to `10`. Nothing on the disc says whether they ever existed.
* **Quest dungeons** end in `e`, `h` or `v` for the [difficulty](../systems/digivolution-and-sidequests.md). `dngq6b01` alone has a number there.

## What a stage loads

A stage's file list (`beFileListInfo`) gives the names of its files. `stag0102.igb`, entry 140, lists `[0.620]/s` and `[0.621]`, its `soundPack.igb` and `zzzLight.igb`. The files with names come from the stage's scripts and the language and light settings
([stage loading](stage-loading.md)).

The list is what counts. On a changed disc whose list for `stag0102` says `[0.642]`, the other stage's large file, that stage's mummies are in memory and the goblins are not. The stage itself is then a mixture that does not work, since the
file holds its landscape too. With both large files in the list the game crashes while loading; why is not known. A savestate cannot test a change to the disc: it has the loaded stage in it.

## Scripts

The compiled [scripts](script-engine-lua.md), 5,291 of them, are memory blocks of `beLuaDataObject` objects in the stages' large files. Each starts with `1B 4C 75 61 40`: Lua 4.0, 32-bit instructions, 64-bit numbers. `scripts/lua_decompile.py` reads them all; the
result is in [`lua/`](lua-tree-layout.md).

## Movies

The three movies are CRI Sofdec streams: MPEG-1 video, 640 x 480, 29.97 pictures a second, and ADX sound, 48 kHz stereo. They last 64 seconds. Ordinary players and `ffmpeg` play them.
