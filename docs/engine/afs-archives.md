# The game's archives

Almost all of the game's data is in two archives of the CRI format AFS. `NDMW.IGB` names what is in them.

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

The entries without a name are reached by number. In a file list and in the sound data `[0.620]` stands for entry 620 of `NDMW.AFS`.

### `NDMW.AFS`

| Entries | Names | Holds |
| --- | --- | --- |
| 0–78 | none | music and ambience, ADX |
| 79 | `bectext.igb` | the font of the engine's messages |
| 80–136 | `dng*.igb` | the file lists of the dungeon stages |
| 137–177 | `stag*.igb` | the file lists of the other stages |
| 178–832 | below | the stages |
| 833–896 | `m_`, `p_`, `q_`, `s_` and a name | the 16 playable Digimon, four files each |
| 897 | `sbiallse.igb` | the sounds every stage uses |
| 898–971 | `w_*.igb` | weapons |

A stage has a run of entries. The two without a name are the large ones:

| Name | Holds |
| --- | --- |
| none | sounds: the [banks](sound-format.md), the list of the stage's sounds, which model action plays which |
| none | everything else: models, animation, layers, collision, cameras, scripts |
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

## What a stage loads

A stage's file list (`beFileListInfo`) gives the names of its files. `stag0102.igb`, entry 140, lists `[0.620]/s` and `[0.621]`. The files with names come from the stage's scripts and the language and light settings
([stage loading](stage-loading.md)).

The list is what counts. On a changed disc whose list for `stag0102` says `[0.642]`, the other stage's large file, that stage's mummies are in memory and the goblins are not. The stage itself is then a mixture that does not work, since the
file holds its landscape too. With both large files in the list the game crashes while loading; why is not known. A savestate cannot test a change to the disc: it has the loaded stage in it.

## Scripts

The compiled [scripts](script-engine-lua.md), 5,291 of them, are memory blocks of `beLuaDataObject` objects in the stages' large files. Each starts with `1B 4C 75 61 40`: Lua 4.0, 32-bit instructions, 64-bit numbers. `scripts/lua_decompile.py` reads them all; the
result is in [`lua/`](lua-tree-layout.md).

## Movies

The three movies are CRI Sofdec streams: MPEG-1 video, 640 x 480, 29.97 pictures a second, and ADX sound, 48 kHz stereo. They last 64 seconds. Ordinary players and `ffmpeg` play them.
