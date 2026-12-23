# Sounds: cues, banks, and how one is asked for

What the game's sounds are, how they are stored, and how a request to play one becomes sound. The code is [beSound.cpp](../../src/game/beSound.cpp) (requests), [beCri.cpp](../../src/game/beCri.cpp) (voices) and
[igAdx.cpp](../../src/audio/igAdx.cpp) (CRI's library).

## Three kinds

| `_type` | Kind | Stored as | Played |
| ---: | --- | --- | --- |
| 1 | music | ADX, entries 0–78 of `NDMW.AFS` | from the disc, one at a time |
| 2 | ambience | the same | from the disc, one at a time |
| 3, 4 | effects | banks (`.sfp`) in the stage's sound [file](afs-archives.md), and those every stage uses in `sbiallse.igb` | from the memory of the sound processor, up to 48 at a time |

Type 4 is what fighters do: swings, steps, charging, most enemies' attacks. Everything else is type 3. A few long effects come from the disc like music: `[0.65]` to `[0.77]`, mostly the bosses' changes of form. [`make mod-sounds`](../changing-the-game.md#changing-the-music) writes all 79 as WAV files, to be replaced. The movies have their own sound.

## The sounds of a stage

A stage's sound file lists every sound it can play, 68 to 134 of them, 8,855 in all 96 stages, as `beSoundData`:

| Field | Meaning |
| --- | --- |
| `_name` | what scripts ask for: `BT_BOSS1`, `CURSOR_MOVE`, `goDEAD01` |
| `_type` | the kind |
| `_fnameIdx` | which name of `beSoundInfo._fnameList`: a bank, or an entry of the archive as `[0.55]` |
| `_memoryIdx` | -1 for a stream. For a bank the sequence in the high half and the group in the low half |
| `_volume` | in tenths of a decibel, added to the stage's `_baseVolume` |
| `_priority` | 0, or 1 for 30 of the 8,855: the boat, the train, the bosses' changes |

Two other lists tie sounds to models: `beSeInfoData` and `beSeData` say which action of which model plays which sound after how many frames ([`beSeCtl`](../../src/game/beSeCtl.cpp)). So a menu's click belongs to the cursor's movement, not to the button. When two lists have
the same model, the last one counts.

## Playing

Scripts and code send messages to `SOUND`. `PLAY` finds the sound by its name and type:

* **Music** that is already playing is left alone. Other music is faded out over 10 frames first; the request is sent again every 11 frames until the voice is free. Ambience does the same but does not remember its name, so asking for the same one starts it anew.
* **An effect** does not start twice within 50 ms (`EFFECT_REPEAT_HOLD`); the second request is dropped. It takes a free voice, else the oldest of those with no higher priority, which is cut off.

`BGMSTOP`, `ENVSTOP` and `SESTOP` stop a kind. `VOLUMECTL` fades by name or number over ten frames, `VOLUMECTL2` from one volume to another in a given time. A fade follows one of two curves of 60 values, for up and for down, and a fade to nothing is silent one frame before its end.

`ISREADY` answers whether a stream has begun to sound. A name that is not playing counts as ready. Boss fights start their music with `PLAYatPAUSE` and wait on it, so that it begins with the picture.

`GETCURRENTBGM` is in the list of messages and does nothing. `ONFREEZE`, sent when the world stops for a menu or a scene, silences the sounds of type 4 only, and `OFFREEZE` lets them sound again.

While the disc cannot be read, everything pauses and comes back at the same volume.

**Volumes.** A stream's volume is `_volume + _baseVolume` in tenths of a decibel: with the usual base of -30, the title's music has -30 and the lobby's -50. CRI's table turns that into a factor, `floor(256 * 10^(level / 200))`. A bank's effects have a scale of their own, 0 to 127, and one common setting.

## Banks

A bank is a `.sfp` file inside a `beCriSfpData` object: a header (`DTPK`), a table (`TBLD`) and the sounds (`VAGD`). All numbers are little-endian; offsets count from the bank's start.

| Offset | |
| --- | --- |
| `0x00` | `ps2_DTPK`, `0x4102`, the bank's size |
| `0x10` | size of the tables: what goes to the I/O processor, while the sounds go to the sound memory |
| `0x18` | size of the sound data; at `0x1c` their offset, `0x800` in every bank |
| `0xa4` | offset of the sequences |
| `0xa8` | offset of the tones |
| `0x60` | `ps2_TBLD`: volume curves, sequences, tones, and at the offset in `0xb8` the list of sounds: the number of the last one, then 16 bytes for each |
| `0x800` | `ps2_VAGD`; the first sound is at `0x820` |

**A sound in the list** is `{offset, 0, flags, channels - 1, sample rate, length}`: two words, two bytes, a half word and a word. The offset counts from the end of `VAGD`'s header, `0x820`. The flag 4 stands for a sound that loops, 154 of the 2,493. The length leaves out the silent
block at the end; with two channels, which no sound here has, the second would begin there.

**From a sound to its data.** The low half of `_memoryIdx` picks a group in the list of sequences, whose rows are `{offset, group, 0xa9}`. The high half picks a sequence in it. A sequence is a few bytes for the sound processor: `c0 df NOTE volume 80 ff` plays one note. The note picks a
record of 32 bytes in the tones, and its third byte is the number of the sound. Numbers of sequences and sounds are not the same.

The volume, 0 to 127, is not used as it is: it picks a value from one of the bank's curves of 128, the tone says which, and that is multiplied with the volumes of the tone, the sequence and the whole bank driver (`SNDFI.IRX`, function `0x3da0`).

One effect, `WINDOW_OPEN2`, has two notes with a pause (`00 82 02`) between them.

**The samples** are Sony's ADPCM: 16 bytes for 28 samples. The first byte holds shift and filter, the second is a mark, then the samples, low half first:

| Mark | |
| --- | --- |
| 0 | |
| 1 | the last block of a sound |
| 7 | silence between sounds; the decoder starts anew |

The filters are Sony's five, `(0, 0)`, `(60, 0)`, `(115, -52)`, `(98, -55)`, `(122, -60)`, divided by 64 and rounded toward zero. What goes back into the filter is the value before it is cut to 16 bits. Most sounds have 24,000 samples a second, a few 48,000.

Two banks can have the same size (`mcannon.sfp` and `scannon.sfp`), so do not tell them apart by that. A bank can start at any address.

**Transfer.** The banks go into the sound processor's memory when a stage loads (`MAKEBINLIST`), one after the other, into 32 places. `ISDONETRANS` asks whether they are there, `FREESFPDATA` frees them.

## CRI's library

`igAdx::initialize` loads the modules for the I/O processor, sets up reading from the disc and starts the library's threads. After that every file the engine opens goes through it (`igAdxFile`), so also the archives. A name `[0.620]` opens an entry by its number, another name is looked up in the archives' list.

`g_igPsx2_resetIopServices` keeps the engine from restarting the I/O processor afterwards, which would throw the modules out.

The names of CRI's functions that no message in the program gives are ours: `ADXF_LoadPartitionNw`, `ADXF_GetPtStatEx`, `SNDF_Finish`, `SNDF_Start`, `SNDF_ExecServer`.

## Open questions

* `_channel` is 1 for effects and 2 for music and ambience (and for `BT_WIN03`). The program never reads it.
* What `igAdx::setupOptional`, which only returns 1, once did. `g_adxUnusedFlag` is written and never read.
