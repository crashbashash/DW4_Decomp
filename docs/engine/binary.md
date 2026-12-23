# The disc and the program file

## Disc / product identity

| Field | Value |
| --- | --- |
| Title | Digimon World 4 (USA) |
| Product code | `SLUS-20836` (executable), save dir `BASLUS-20836savedata` |
| `SYSTEM.CNF` | `BOOT2 = cdrom0:\SLUS_208.36;1`, `VER = 1.01`, `VMODE = NTSC` |
| Region | NTSC-U (USA) |
| Platform | PlayStation 2 (Emotion Engine / IOP) |

### Extracted ISO contents (reference)

```
SYSTEM.CNF            boot config
SLUS_208.36           main EE executable (ELF)
NDMW.AFS              727 MB  CRI AFS archive (game data + Lua scripts)
AREA.AFS              511 MB  CRI AFS archive (FMV + level data)
OUTER.DAT             204 MB  zeros
NDMW.IGB              106 KB  igBinary serialized data
CDVD.FIC              lists ndmw.igb / area.afs / ndmw.afs
MODULES/              IOP modules + IOPRP280.IMG
  CRI_ADXI.IRX, IGFILEIO.IRX, LIBSD.IRX, MCMAN.IRX, MCSERV.IRX,
  MTAPMAN.IRX, PADMAN.IRX, SDRDRV.IRX, SIO2MAN.IRX, SNDFI.IRX, USBD.IRX
```

## Main executable (`SLUS_208.36` = `game.elf`)

| Field | Value |
| --- | --- |
| Format | ELF32, little-endian (`elf32-tradlittlemips`) |
| Machine | MIPS R3000 (readelf) → actually **R5900 (Emotion Engine)** |
| `e_flags` | `0x20924000` → `5900`, `eabi64`, `mips3` |
| Entry point | `0x00100008` |
| Type | `EXEC` |
| Section headers | 8 (`.shstrtab`, `.strtab`(0), `.symtab`(0), code, bss, `.comment`, `.reginfo`) |
| Symbols | **stripped** (`.symtab` size 0); the names in this source were [recovered](naming.md) |

### Program headers

| # | Type | VirtAddr | FileSz | MemSz | Flags |
| --- | --- | --- | --- | --- | --- |
| 0 | LOAD | `0x00100000` | `0x454b00` | `0x48d280` | RWE |
| 1 | LOAD | `0x0058d280` | 0 | 0 | RW (end marker) |

- Loaded image: `0x00100000` … `0x00554b00` (file-backed).
- **BSS**: `0x00554b00` … `0x0058d280` (zero-initialised; all runtime globals live here).
- Single code/data section at `0x00100000`, size `0x454b00`, flags **WAX** (self-modifying-capable, typical for PS2).

### Memory map at runtime (measured)

The C runtime sets memory up from two EE kernel calls in its startup code
(`0x100198`..`0x1001e8`), and both take their arguments as **immediates in the code**:

| call | arguments | meaning |
| --- | --- | --- |
| syscall 60, `SetupThread` | `gp = 0x0055C870`, stack `0x01F00000`, size `0x00100000` | the main thread's stack is the **last megabyte of RAM**, `0x01F00000`–`0x02000000`; the call's result is moved straight into `sp` |
| syscall 61, `SetupHeap` | `heap_start = 0x0058D280` (the byte after BSS), `heap_size = -1` | **the C heap starts at the image's end and runs to the top of memory**; `-1` means "everything left" |

The syscall numbers are pinned by the repo's own table, which lists `EndOfHeap` as 62
(`config/SLUS-20836/syscalls.txt`); 60 and 61 are the two immediately before it. Measured live from an in-world
save state:

- `0x0058D280` holds allocator structures (a few small words, then zeros);
- the **first 8 MB above the image is 57.8 % non-zero**, with live data reaching `0x00D77D31`: about
  **8.3 MB of heap in use**, so the heap is used from its first byte;
- the stack's live frames sit just below `0x02000000` (`0x01FFF000` holds words that are return
  addresses into the loaded section), and `0x01E00000`–`0x01F00000` is untouched.

**So the space above the BSS is not free: it is the game's working memory.** Where it begins is an argument of a call in the start-up code (`src/runtime/crt0.S`), so a longer program moves it up and has that much less heap
([changing the game](../changing-the-game.md#how-the-program-is-put-together)). How much the game needs at its peak has not been measured.

### On the disc

The program begins at sector 289, with 17 files behind it, down to `OUTER.DAT` at sector 607,458. Only 14 sectors are free at the end of the volume. A program that needs no more sectors can be written in place; a longer one goes behind everything else, and its directory record, which has the place and the length, is changed.

### Entry point (`0x00100008`)

Disassembles to `padduw`-based register zeroing, an **EE MMI** instruction, which
confirms the `r5900` language is required (plain MIPS would mis-decode it):
```
100008: 70000c28  padduw  at,zero,zero
10000c: 70001428  padduw  v0,zero,zero
...                                (all 32 GPRs)
10007c: 00000011  mthi    zero
100080: 70000011  mthi1   zero
```

### Ghidra import

- Language: **`r5900:LE:32:default`** (correct; the ELF's `5900` flag lets the
  opinion system select it automatically; no `EF_MIPS_MACH_5900` patch needed).
- Its own analysis finds 15,167 of the [20,576 functions](function-inventory.md).

## Compiler & middleware

| Item | Evidence |
| --- | --- |
| Compiler | `"MW MIPS C Compiler (2.4.1.01)"` @ `0x00000000`-adjacent `.comment` → Metrowerks CodeWarrior for PS2 |
| CRI audio | `ADXRT  Ver.2810 Build:Oct  6 2004`, `PL2ENC Ver.1.01` |
| CRI libraries | `CRI_ADXI.IRX`, `SNDFI.IRX` IOP modules |
| Sony SDK | 80 kernel syscall stubs, 16 bytes each (`CreateThread`, `AddIntcHandler`, `SetGsCrt`, `sceSifSetDma`, …); see [Kernel syscall stubs](#kernel-syscall-stubs-80) and `config/SLUS-20836/syscalls.txt` |
| C++ runtime | `std::exception`, `std::bad_alloc`, `std::bad_exception`, RTTI |
| Video | MPEG-2 decoder strings (`slice_start_code`, `macroblock_address_increment`) |
| Graphics data | PNG decoder (zlib), full CRC32 impl at `0x00221a20` |
| Engine | `ig*` object system (see `docs/engine/reflection-metadata.md`) |

## Kernel syscall stubs (80)

All 80 are the PS2 SDK's `libkernel` stubs, and they are the only SDK names in the
binary. Each is exactly 16 bytes:

```
li    $v1, <number>      # 24030000 | number  (addiu v1, zero, N)
syscall                  # 0000000c
jr    $ra
nop
```

**80 stubs / 1,280 bytes / 68 distinct numbers**, at `0x0010aae0..0x00114070`. Fifteen use
the `0xFF80..0xFFFF` range (`i*`, `_i*`, `isceSif*` variants, the interrupt-control
entry points), e.g. `iResumeThread` = 65478, `_iEnableIntc` = 65510; the rest are 2..131
(`SetGsCrt` 2, `_Exit` 4, `SleepThread` 50, `FlushCache` 100). The number is read from the
bytes; the *name* comes from the SDK's published syscall table. The ELF has no symbol
table, so the names are inferred, the numbers are not.

Five copies of syscall 90, five of 116 (`setup_tlbfunc`) and three of 91 exist at
different addresses (`0x001137b8`, `0x001141b8`, `0x00114220`, …): the game links the same
stub in more than once, which is also why `tools/split.py` suffixes duplicate names with
`__<va>`.

`config/SLUS-20836/syscalls.txt` is the table. The stubs are assembly in
the original, and here `src/sony/libkernl/klib.S`, an owner-approved assembly source
([assembly sources](assembly-sources.md)). MWCC's own assembler rejects the `syscall` mnemonic without an operand
(`unexpected end of line`).

Three functions stand in the table with the number `-`. They are no stubs, and the split does **not** skip them: `entry` (`0x00100008`), the start-up code, and libkernl's
`iWakeupThread` and `iSuspendThread` (`src/sony/libkernl/thread.c`). The two call the stubs `_iWakeupThread` and `_iSuspendThread`, or, when a thread names itself, leave the request to libkernl's own thread.

Sample of the non-`i` stubs:
```
0x0010aae0 SetGsCrt   2     0x0010ace0 CreateThread      32
0x0010ab00 _Exit      4     0x0010ad20 ExitDeleteThread  36
0x0010ab20 _LoadExecPS2  6  0x0010ade0 ReferThreadStatus 48
0x0010abc0 AddIntcHandler 16   0x0010aee0 CreateSema   64
0x0010abf0 AddDmacHandler 18   0x0010b1b0 sceSifStopDma 107
0x0010b2a0 sceSifSetDma 119   0x0010b2e0 sceSifSetReg  121
```
**No game-specific *symbol* survives.** Every gameplay function name in `data/functions.json`
is a later recovery (RTTI/vtables, reflection), not an original symbol.

The zeroed memory from `0x00554b00` on holds the variables these pages name. Their addresses are the same in every run.
