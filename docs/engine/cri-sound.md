# How a sound gets from the disc to the speakers

How the ADX libraries get a sound from the disc to the speakers. [What they are](cri.md); [what the game asks of them](sound-format.md).

## The way of a sound

```
file -> cvFs -> ADXSTM -> [joint] -> ADXSJD -> ADXB -> [joint a channel] -> PS2RNA -> I/O processor
```

**Joints.** All parts are connected by *stream joints* (SJ). A joint has a line of free pieces and a line of filled ones. A writer takes a free piece, fills it and puts it on the other line; a reader does the reverse. A piece can be split and the rest given back. There is a ring (`sjrbf`), whose first bytes are repeated behind its end so that a piece never
breaks; a joint made of lists of pieces (`sjuni`); one over a block of memory that is read once (`sjmem`); and one that lies on the I/O processor (`sjrmt`).

**Files.** `cvFs` finds the device by the name's beginning, `CDV:`, `HST:` or `MFS:`, and calls its table of functions. The disc's device can look files up in a list made beforehand (`cdvd.fic`). A memory file's name is its address and size, `AAAAAAAA.SSSSSSSS`. `SRD` has one request at a time for the drive.

**Streams.** `ADXSTM` has 40 streams. A call only leaves a wish (open, start, stop); the file thread does the work. It reads ahead while the joint has less than a set amount.

**Decoding.** `ADXB` decodes one block for each pass and handle. ADX has 32 samples in 18 bytes and predicts each from the two before; the two factors follow from the cutoff in the header.

**To the I/O processor.** `PS2RNA` has a path for each voice: a joint here, one there, and `SJX` moving pieces between them, all in one exchange with the other processor per pass (`DTX`). Settings such as volume are kept twice, as wanted and as sent, and only differences are sent.

## The handle

`ADXT_Start…` notes what to play, and the server takes it through these states:

| State | |
| --- | --- |
| DECINFO | the file is opened and the header decoded |
| PREP | the outputs fill. The renderer starts when enough is there |
| PLAYING | |
| DECEND | all is decoded; silence is added until the renderer has played everything |
| PLAYEND | |

**Loops.** At the loop's end the input is moved on to the start of the loop, which the stream has read again by then, and the decoder gets back the two samples it had there. **Seamless playing** joins files the same way: the end of one and the header of the next are cut out of the stream.

**Time** counts pictures from the start and is set right when it is more than 60 ms off the samples played.

**Errors.** When nothing moves for five seconds (twenty before the start), the handle reports an error, and stops or begins anew as set. One number, -1, stands for a starved input, a file that cannot be opened and a read error.

## Threads

`ADXM` makes threads for the vertical blank, files and idle time; the main thread calls `ADXM_ExecMain`. `SVM` has a table of what each runs. Each thread has a flag while it is at work, and the interrupt wakes only those that are not. A lock (`ADXM_Lock`) raises a thread's priority instead of blocking.

## Sound banks

`SNDF` sends commands to the module `SNDFI.IRX` on the I/O processor. A bank is moved into the sound memory in blocks, into one of 32 ports; the module has 48 voices. The bank's format is in [sound](sound-format.md).

| Command | |
| --- | --- |
| `0x100`, `0x200`, `0x1300` | start, stop, set up: size of the module's memory, its address (0 to have it made), whether to set up the sound library, the channel that moves the banks |
| `0x300` | everything that was queued, once a pass; the answer is the state |
| `0x700`, `0x800`, `0xA00` + port | free a port; open one with a bank that is already on the I/O processor; open one after the transfer |
| `0xE00`, `0x1700` | read an event; have events reported |
| `0xF900`, `0xFB00`, `0xFC00`, `0xFD00`, `0xFE00` | clear the queue; last pitch out of range; effect; voices in use; sizes of the ports |
| queued: `0xF00`, `0x1000`, `0x1100`, `0x1200`, `0x1800` | one of 24 sounds: set up a voice, play it, stop it, place and distance, pitch |
| queued: `0xA0` to `0xBF` | messages in MIDI's form; `cri_sndf.h` names each |

What the messages do was read from the module. It has 16 sequences at a time, songs and effects, whose notes start voices; the 24 sounds above; and 16 *curve sounds*, like an engine's, whose volume, pan and pitch follow a value from 0 to 255. The game uses sequences only, and of the messages the master volume and the reverb.

## Not used by the game

The encoder (`ADXENC`), Pro Logic II (`PL2ENC`), the measuring of levels (`ADXAMP`), the readers for WAV, AIFF, AU and SPSD, keys (`SKG`, with `CRI-MW` as its text), and AC-3 and AHX, whose
decoders are not linked.

## Mistakes the source keeps

* `cvFsIsExistFile` reads the device's table after it has reported that there is none. `cvFsGetDevName` returns the entry behind the table when no device fits. `cvFsGetFileSizeEx64` looks for the device before it has the name. A handle counts as free when its file number is 0.
* `mfCiOpenEntry` checks its number and does not store it.
* `SVM_ItoA` writes its digits into the wrong place and returns what was there before. `svm_reset_variable` clears six of eight counters. `SVM_DelCbTestAndSet` sets a function that is only taken when none is set, so it changes nothing.
* `ps2rna_rcvcbf` waits without end if the other processor does not answer.
* `CFT_GetVersionStr` returns the address of a setting, not a text.

## Open questions

* What several members with no reader were for: `AdxPdObj`'s mode, which has no reader in CRI's kit of 2002 either, and `AdxbObj` at 248.
* What `sjcrs_word` is. `SJCRS_ClearWord` clears it and nothing calls that.
* Which of `ADXPD_EntryMono` and `ADXPD_EntryPl2` is which; they are the same code.
