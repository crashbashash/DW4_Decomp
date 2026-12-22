# Spellings that must stay in CRI's and Sony's files

Some lines in `src/cri/` and `src/sony/` look clumsy, and tidying them breaks the match. This page lists the ones whose reason is not beside them in the source. The rules behind them are in [scheduling](understanding-shapes.md#sonys-gcc-ee-gcc); every `volatile` and `asm` has its reason in [source approvals](source-approvals.md).

## Three rules

* **Order of functions.** GCC remembers of a function it has already compiled that it cannot throw. That changes the code after each later call to it in the same file. So a helper that stands above its caller has to stay above: in `cvfs` (`toUpperStr` before `splitPath`), `adxb`, `adxenc`, `convjobs`, `htci`, `startcode`, `mwsfsfx`, `adxtsvr`. The
  reverse also shows: `MWSFLIB_SetErrCode` must be in another file than `mwSfdPause`.
* **Types.** GCC lets a load pass a store when their types cannot overlap. An `int` where one expects a pointer, a `void *`, a union or an enum can be there to keep the order.
* **Declared or not.** A function declared as returning `int` or `void` against its definition, or an old-style one without arguments, is so because the caller was compiled that way.

## CRI

| Place | What must stay |
| --- | --- |
| `dvci`, `htci` | the pointer to the list of files is an `int` ([approved](source-approvals.md)); four helpers are defined in the old style and called without arguments |
| `cvfs` | six functions that pass a block of arguments to a device match only with `-fno-strict-aliasing`: the device's function is read after the block is written |
| `adxb` | the sample buffer is `short *`, and so is the result of the function that gives room |
| `adxsjd` | five functions of ADXB are declared as returning `int` |
| `adxdcd` | the search for the sync code compares with a local variable |
| `adxstm` | one `volatile` cast where the busy flag is cleared; the bytes read are compared as unsigned |
| `adxf` | the order of the six stores in the init |
| `sjcrs` | `SJCRS_ClearWord` returns the word's address |
| `sndf` | the second member of the init's parameters is a pointer; the control values are one flat array of bytes; no `break` in braces in the second waiting loop |
| `mwsfd` | `MwsfdInitPrm.decSvr` is a pointer; `MWSFLIB_SfdErrFunc` sets the player in both arms of the `if` |
| `mwsffrm` | `mwl_convFrmInfToSFD` writes through words of pointer type; the picture structure is switched on as `unsigned` |
| `mwsfcre` | the player's state is an enum |
| `mwsfsfx`, `sfxcnv` | formats and chroma positions are enums; the plane block's seventh word is a pointer; width and height are read before the block is filled |
| `mwsfsvr` | the message about `mwPlyStartXX` is one static text, used twice |
| `sfadx` | the renderer, the ring and the volume entries are `void *` |
| `sfdply`, `sfdbuf` | the buffer's address in the creation parameters is a pointer; a buffer is reached through a pointer to its kind's structure where a load passes stores |
| `sfmpv` | in `sfmpv_DecodeFrm` three locals stand right behind the initialised pointers, the frame first and the recovered count before the errors; in `sfmpv_NextTc` the sum stays in one variable. The *length of a name* counts here: `sfmpv_SetTcTtu` with 15 letters or more changes `sfmpv_SetDecTtu` |
| `sfmpvps2` | `SFMPVP_Create` stores the second work area in both branches |
| `sftim`, `sfdtst` | in `sftim_Tc2Time59D` the frame's sum is first and the time's parts are read into locals; in `SFTST_Calc` the excess is computed before the test |
| `sfh` | `SFH_Create` reads the pool's three words into locals first; `SFH_IsExistStmId` returns nothing although `sfdhdr` tests its result |
| `mpvhdr` | the user-data level is an enum |

## Sony

| Place | What must stay |
| --- | --- |
| `libcdvd` | in `sceCdInit`, the case that ends the library first, and one order of the six resets out of 720; `scePrintf` returns `void` |
| `libdma` | `sceDmaReset` uses a local pointer; the tables stand after the two waiting functions; only the waits read as `volatile` |
| `libkernl/intr.c` | `(stat & 1) == 0`, not `(stat & 1) ^ 1` |
| `libkernl/filestub.c` | the second test `(short)mode & SCE_NOWAIT`; in `sceIoctl` a variable that holds 1; the index stored in `ee_retbuf_sel` and read back |
| `libkernl/eeloadfile.c`, `iopheap.c` | the send buffer is named directly in the two address calls; the note that the server is bound (`_bind`) is cleared before the `break` |
| `libkernl/sifrpc.c` | the addresses in packets are `unsigned int`, the chains `void *`; a packet's body is a union; in `sceSifCallRpc` the order `pkt_addr`, `serve`, `client`; an empty case for `SIF_CMD_RPC_RDATA` |
| `libkernl/sifcmd.c` | the two chain calls return `int`; one `int` for size, count and index; the saved `$gp` is declared in each branch |
| `libkernl/diei.c` | the loop's `di`, `sync.p` and `mfc0` are one statement; GCC pads short loops by counting statements |
| `libkernl/kpatch` | in `osdsrc.c`, `size` is cut in place and the sum stands in the loop's test; in `srcfile.c` the saved `gp` is an integer; in `tlbsrc.c` the switch has a seventh case, `0x70` being a guess among six that fit |
| `libmpeg/mpc.c` | the order of the chroma statements in `_getRef0`, found by trying; two `nop`s in `_copyRefImage`, because `.align` does nothing there |
| `libmpeg/csc.c`, `sequence.c`, `picture.c` | the first size in a local before the handler is added; an inline function, not a macro, for the uncached address; the order of the two resets in `_updateRefImage` |
| `libipu` | `sceIpuSync` is a `switch`; the matrix pointer is set twice |
| `libmc` | the 64-byte alignment is on the variable, not the type |

**The end of `scePadPortOpen`** has six stores and two reads. `iopCommand` has to be a pointer of `command`'s type and be read as one from the answer, `count` has to be cleared through the pointer just stored, and each line has to name `PadInfo[port][slot]` itself. `-da -fsched-verbose-5` writes out how GCC ordered them (`.sched`, `.sched2`).
