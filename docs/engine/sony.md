# Sony's libraries

The program contains ten libraries of Sony's kit, release 2.8.0 (`libmc` is 2.8.1). Their source here is in `src/sony/`; types are in `include/dw4/sony/`, and the names of the hardware registers in `eeregs.h` there. Kit 3.0.3 is a little newer and has the same functions in nearly the same order, so names, file borders and data come from its libraries' symbols. Each
file defines its own data. The [compiler](sd-prologue.md#the-sony-libraries-compiler) is GCC 2.9; [some spellings must stay](vendor-spellings.md#sony).

| Library | Address | |
| --- | --- | --- |
| [libgraph](#the-small-ones) | `0x1029f8` | resetting the graphics chip, waiting for the vertical sync |
| [libdma](#the-small-ones) | `0x102c98` | the DMA controller |
| [libmpeg](#libmpeg) | `0x1034e0` | decoding MPEG-2 pictures |
| [libipu](#the-small-ones) | `0x10a468` | the image processor |
| [libkernl](#libkernl) | `0x10aac0` | the kernel's calls, the console, the link to the I/O processor, files, timers |
| [libcdvd](#libcdvd) | `0x116138` | the drive |
| [libpad](#the-small-ones) | `0x117b60` | controllers |
| [libsdr](#the-small-ones) | `0x118fe0` | the sound chip from this side |
| [libmc](#libmc) | `0x1194c0` | memory cards |
| [libmtap](sd-prologue.md#libmtap-is-one-file) | | multitap |

## How they reach the I/O processor

Drive, cards, controllers and files belong to the second processor. A library sends a request to a *server* there, by number:

| Server | |
| --- | --- |
| `0x80000100`, `0x80000101` | controllers |
| `0x80000400` | memory cards |
| `0x80000592` and near it | the drive |
| `0x80000701` | sound |

The request goes by SIF, a DMA between the two memories. `sifcmd.c` sends small packets and calls a handler for each that comes; `sifrpc.c` makes calls with an answer of them. An answer the other side cannot take yet is tried again from a timer.

What to know:

* **Memory written by the other side** has to be read past the cache, through the address plus `0x20000000`, or after the cache was cleared. A buffer that is not aligned to 64 bytes would lose its neighbours, so its ends come in a separate block and are copied in afterwards (`sceCdRead`, `sceMcRead`, `sceRead`).
* **Callbacks run with their own `$gp`.** Each library notes the register when a handler is set and puts it in place around the call.
* **One request at a time.** A library has one buffer to send from, guarded by a semaphore. A second call fails or waits.

## libkernl

| File | |
| --- | --- |
| `klib.S` | the system calls |
| `glue.c`, `tty.c`, `deci2.c`, `kprintf2.c` | what the C library needs, and the console over the development link. `open`, `stat` and `unlink` fail always. `VSync2` also ends when a flag of the kernel is set |
| `cache.c`, `intr.c`, `diei.c` | the cache by range, interrupts |
| `thread.c`, `initsys.c` | an interrupt cannot wake a thread by itself: it leaves a request in a ring of 512, and a thread of highest priority carries it out |
| `sifcmd.c`, `sifrpc.c`, `filestub.c`, `iopheap.c`, `eeloadfile.c`, `iopreset.c`, `iopnotify.c` | the other processor: packets, calls, files, its memory, loading modules, restarting it |
| `timer.c`, `timeralarm.c` | the time from timer 2; 128 counters and 64 alarms on it. Alarms less than 200 µs apart come together, and a repeated one is at least 100 µs. A handle has a key in it, so an old one is refused |
| `tlbfunc.c`, `tlbtrap.S`, `libosd.c`, `alarm.c`, `exit.c` | patches of the kernel; starting another program |

`printf`'s small brother `kvprintf` prints zeros for the digits of `%e` and `%f`. That is Sony's mistake.

### The kernel patches

Older consoles have a kernel with gaps. Three files mend it when the program starts: they copy code into the kernel's memory and point system calls at it.

| Patch | To | When | |
| --- | --- | --- | --- |
| `tlbsrc.c` | `0x80075000` | always | calls for the memory map (`0x55` to `0x59`) |
| `osdsrc.c` | `0x80074000` | the kernel forgets bit 13 of the console's settings | settings, and starting a program |
| `srcfile.c`, `alarmuser.S` | `0x80076000` | timer 3's interrupt is off | alarms. `eenull.S`, at `0x82000`, runs a handler in user mode |

In the original each is an array of bytes. Here they are source, in `src/sony/libkernl/kpatch/`, listed in `config/SLUS-20836/kernel-patches.tsv`. `tools/kpatch.py` compiles a patch with its owner's settings and links it for the address where it runs (`config/kernel-patch.ld`): code, a zero of eight bytes, data on the next 128 bytes. It writes the result as an
include file, which the owner's array takes in. So the check compares the patch with the rest of that file's data, and no byte of the original is in the repository. The patches are not counted as functions of the program. [Two of them](assembly-sources.md) are approved as assembly.

Each file has its own copy of the helpers (`setup`, `Copy`, `kCopy`, `GetEntryAddress`), which are `static`. `kCopy` is installed as call 90 so that it runs in kernel mode.

## libcdvd

Two channels go to the drive's server: one for the disc (search, read, seek) and one for the drive (error, stop, kind of medium). Each has its semaphore, and its number says who holds it. When a command is done, an interrupt frees the channel and wakes a thread, which calls the game's function with the number of the command. The power button comes as a message of its own.

Whether the drive is ready has two servers on the other side, `0x8000059c` and the older `0x8000059a`. Both call the same function. The older one runs on the thread that also takes the drive commands, so it answers only between them; the newer one has a thread of its own ([ps2sdk's `cdvdfsv.c`](https://github.com/ps2dev/ps2sdk/blob/master/iop/cdvd/cdvdfsv/src/cdvdfsv.c)). `sceCdDiskReady` falls back on the older one when the newer does not appear.

## libmpeg

It decodes a picture by feeding the IPU, which does the bits and the cosine transform, while the processor adds the motion. Sony built it from a published program, mpeg2decode 1.2 ([where it shows](../../src/third_party/README.md#published-code-inside-other-files)). One thing broke on the way: two variables that must keep their value from picture to picture (`_temporalOrder`) do not, so a picture number that wraps at 1,024 goes unseen.

| File | |
| --- | --- |
| `mpeg.c` | what a program calls. `sceMpegCreate` puts the whole decoder into the memory it is given |
| `sequence.c`, `ext.c`, `picture.c` | headers; which picture is shown and which kept |
| `mpc.c` | macroblocks. Sixteen small routines in assembly mix the references, by half-pixel steps and averaging |
| `csc.c`, `sendipu.c`, `output.c` | to and from the IPU, colours, time stamps |
| `error.c`, `defhandler.c` | |

Each wait for the IPU looks whether the program wants to stop, and every 5,000 turns lets the program's function for missing data run. The files' borders come from the texts and data, because kit 3.0.3 divides the library otherwise. Not sure are `picture.c` (it could be the end of `ext.c`), `sendipu.c` (one function), and two functions of
`csc.c` that could belong to `output.c`.

## libmc

27 functions. A call fails at once if the cards' server is not there or another call runs. Otherwise it returns before the work is done, and `sceMcSync` gives the result. Setting up refuses modules that are too old (`mcserv` below 2.10, `mcman` below 2.14).

## The small ones

* **libgraph**: three functions, and one block of settings that all share.
* **libdma**: `dch` has the ten channels. A wait gives up with a message.
* **libipu**: stopping and starting the two channels of the IPU needs both registers saved and what is still in its queue put back; `sceIpuStopDMA` and `sceIpuRestartDMA` do that.
* **libpad**: the server writes each controller's state twice in turn, and `padGetDmaStr` takes the one with the higher count. A command waits in one of two places the same way.
* **libsdr**: one call, `sceSdRemote`, for all commands. The file for callbacks was left out by the linker, except its data (`sdr_cb.c`).

## Open questions

* Which assembler made libipu, libsdr and libmc ([both give the same](sd-prologue.md#open-questions)).
* `mceGetClientState` in libmc has no caller and is not in kit 3.0.3. Its name is ours, as is `kvprintf` in `kprintf2.c`.
* What `"libpad: tPadDma Structure Invalid"` belonged to: no function prints it.
* What the 2,048 bytes are for that `sceMpegCreate` sets aside, and why `sceMpegDispCenterOffY` returns the same as `…OffX`.
* `sceSymlink` and `sceReadlink` wait for the send buffer with the number of *rename*, though they send their own. Whether that is a mistake of Sony's is not known.
