/* sifcmd.c - libkernl's SIF command layer (libkernl.a sifcmd.o): the handler tables the IOP's
 * commands are dispatched through, the software registers, and sending commands over SIF0/SIF1. */
#include "dw4/sony/asm_line.h"
#include "dw4/sony/eeregs.h"
#include "dw4/sony/sif.h"
#include "dw4/support/eekernel.h"
#include "dw4/support/eekernel_gp.h"
#include "dw4/sony/libkernl.h"

/* sceSifSendCmd modes: wait-free (interrupt-level) send, and write back the extra data first */
#define SIF_CMD_M_INTR 0x1
#define SIF_CMD_M_WBDC 0x4
/* the sizes a command packet may have */
#define SIF_CMD_PACKET_MIN 16
#define SIF_CMD_PACKET_MAX 112

/* the system commands' handler table */
#define SIF_SYS_CMD_MAX 32
#define SOFT_REGS 32

#define D_STAT_CIS_SIF0 (1 << DMAC_SIF0)

int AddDmacHandler(int channel, int (*handler)(int), int next);
int sceSifSetDChain(void);

static int _cmd_init_check = 0;
static char _pckt_buffer[128] __attribute__((aligned(64)));
static char _send_buffer[64];
static sceSifCmdChangeAddr _csdata;
static int sif0_handleid;
static sceSifCmdState _data_table;
static sceSifCmdData _sys_buffer[SIF_SYS_CMD_MAX] __attribute__((aligned(64)));
static unsigned int soft_reg[SOFT_REGS];

unsigned int isceSifSetDma(sceSifDmaData *transfers, int count);
static int _sceSifCmdIntrHdlr(int channel);
int isceSifSetDChain(void);

typedef int quadword __attribute__((mode(TI)));

static void _set_sreg(sceSifCmdSRegData *packet, sceSifCmdState *state)
{
    state->sregs[packet->index] = packet->value;
}

static void _change_addr(sceSifCmdChangeAddr *packet, sceSifCmdState *state)
{
    state->iopbuf = packet->iopbuf;
}

unsigned int sceSifGetSreg(int reg)
{
    return soft_reg[reg];
}

unsigned int sceSifSetSreg(int reg, unsigned int value)
{
    soft_reg[reg] = value;
    return value;
}

sceSifCmdState *sceSifGetDataTable(void)
{
    return &_data_table;
}

void sceSifInitCmd(void)
{
    int i;

    DIntr();
    if (_cmd_init_check) {
        EIntr();
        return;
    }
    _cmd_init_check = 1;
    _data_table.pktbuf = UNCACHED(_pckt_buffer);
    _data_table.unused = UNCACHED(_send_buffer);
    _data_table.sysCount = SIF_SYS_CMD_MAX;
    _data_table.iopbuf = 0;
    _data_table.sysTable = _sys_buffer;
    _data_table.userTable = 0;
    _data_table.userCount = 0;
    _data_table.sregs = soft_reg;
    for (i = 0; i < SIF_SYS_CMD_MAX; i++) {
        _sys_buffer[i].func = 0;
        _sys_buffer[i].data = 0;
    }
    for (i = 0; i < SOFT_REGS; i++) {
        soft_reg[i] = 0;
    }
    _sys_buffer[SIF_CMD_CHANGE_ADDR & ~SIF_CMD_SYSTEM].func = (sceSifCmdHandler)_change_addr;
    _sys_buffer[SIF_CMD_CHANGE_ADDR & ~SIF_CMD_SYSTEM].data = &_data_table;
    _sys_buffer[SIF_CMD_SET_SREG & ~SIF_CMD_SYSTEM].func = (sceSifCmdHandler)_set_sreg;
    _sys_buffer[SIF_CMD_SET_SREG & ~SIF_CMD_SYSTEM].data = &_data_table;
    EIntr();
    FlushCache(0);
    if (D_STAT & D_STAT_CIS_SIF0) {
        D_STAT = D_STAT_CIS_SIF0;
    }
    if (!(D5_CHCR & D_CHCR_STR)) {
        sceSifSetDChain();
    }
    sif0_handleid = AddDmacHandler(DMAC_SIF0, _sceSifCmdIntrHdlr, 0);
    EnableDmac(DMAC_SIF0);
    _data_table.iopbuf = (void *)sceSifGetReg(SIF_SYSREG_SUBADDR);
    if (_data_table.iopbuf) {
        _csdata.iopbuf = _pckt_buffer;
        sceSifSendCmd(SIF_CMD_CHANGE_ADDR, &_csdata, sizeof(_csdata), 0, 0, 0);
        return;
    }
    while (!(sceSifGetReg(SIF_REG_SMFLAG) & SIF_STAT_CMDINIT));
    _data_table.iopbuf = (void *)sceSifGetReg(SIF_REG_SUBADDR);
    sceSifSetReg(SIF_SYSREG_SUBADDR, (unsigned int)_data_table.iopbuf);
    sceSifSetReg(SIF_SYSREG_MAINADDR, (unsigned int)&_data_table);
    _csdata.iopbuf = _pckt_buffer;
    _csdata.hdr.opt = 0;
    sceSifSendCmd(SIF_CMD_INIT_CMD, &_csdata, sizeof(_csdata), 0, 0, 0);
}

void sceSifExitCmd(void)
{
    DisableDmac(DMAC_SIF0);
    RemoveDmacHandler(DMAC_SIF0, sif0_handleid);
    _cmd_init_check = 0;
}

sceSifCmdData *sceSifSetCmdBuffer(sceSifCmdData *table, int count)
{
    sceSifCmdData *old = _data_table.userTable;
    _data_table.userTable = table;
    _data_table.userCount = count;
    return old;
}

sceSifCmdData *sceSifSetSysCmdBuffer(sceSifCmdData *table, int count)
{
    sceSifCmdData *old = _data_table.sysTable;
    _data_table.sysTable = table;
    _data_table.sysCount = count;
    return old;
}

void sceSifAddCmdHandler(unsigned int cid, sceSifCmdHandler func, void *data)
{
    if (cid & SIF_CMD_SYSTEM) {
        _data_table.sysTable[cid & ~SIF_CMD_SYSTEM].func = func;
        _data_table.sysTable[cid & ~SIF_CMD_SYSTEM].data = data;
        _data_table.sysTable[cid & ~SIF_CMD_SYSTEM].gp = GetGp();
    } else {
        _data_table.userTable[cid].func = func;
        _data_table.userTable[cid].data = data;
        _data_table.userTable[cid].gp = GetGp();
    }
}

void sceSifRemoveCmdHandler(unsigned int cid)
{
    if (cid & SIF_CMD_SYSTEM) {
        _data_table.sysTable[cid & ~SIF_CMD_SYSTEM].func = 0;
        return;
    }
    _data_table.userTable[cid].func = 0;
}

static unsigned int _sceSifSendCmd(unsigned int cid, int mode, void *packet, int size, void *src,
                                   void *dest, int len)
{
    sceSifDmaData transfers[2];
    sceSifCmdHdr *hdr = packet;
    int count;

    if (size < SIF_CMD_PACKET_MIN || size > SIF_CMD_PACKET_MAX) {
        return 0;
    }
    count = 0;
    if (len > 0) {
        hdr->dsize = len;
        transfers[0].data = (unsigned int)src;
        transfers[0].addr = (unsigned int)dest;
        hdr->dest = (unsigned int)dest;
        transfers[0].size = len;
        transfers[0].mode = 0;
        count = 1;
        if (mode & SIF_CMD_M_WBDC) {
            sceSifWriteBackDCache(src, len);
        }
    } else {
        hdr->dsize = 0;
        hdr->dest = 0;
    }
    transfers[count].data = (unsigned int)packet;
    transfers[count].addr = (unsigned int)_data_table.iopbuf;
    transfers[count].size = size;
    hdr->cid = cid;
    hdr->psize = size;
    transfers[count].mode = SIF_DMA_ERT | SIF_DMA_INT_O;
    sceSifWriteBackDCache(packet, size);
    count++;
    if (mode & SIF_CMD_M_INTR) {
        return isceSifSetDma(transfers, count);
    }
    return sceSifSetDma(transfers, count);
}

unsigned int sceSifSendCmd(unsigned int cid, void *packet, int size, void *src, void *dest, int len)
{
    return _sceSifSendCmd(cid, 0, packet, size, src, dest, len);
}

unsigned int isceSifSendCmd(unsigned int cid, void *packet, int size, void *src, void *dest, int len)
{
    return _sceSifSendCmd(cid, SIF_CMD_M_INTR, packet, size, src, dest, len);
}

/* The SIF0 DMA-completion handler: copies the command the IOP left in the receive buffer, re-arms the
 * channel and runs the command's handler on the $gp it was registered with. */
static int _sceSifCmdIntrHdlr(int channel)
{
    quadword packet[SIF_CMD_PACKET_MAX / sizeof(quadword)];
    sceSifCmdState *state = &_data_table;
    volatile sceSifCmdHdr *hdr = _data_table.pktbuf;
    quadword *src;
    sceSifCmdHandler func;
    /* the packet size, its quadword count, then the command index (matching construct: as two variables 14 words
     * differ) */
    int n;
    int i;

    /* no command came */
    if ((n = hdr->psize) == 0) {
        return 0;
    }
    n = (n + 15) / 16;
    hdr->psize = 0; /* taken */
    src = (quadword *)hdr;
    for (i = 0; i < n; i++) {
        packet[i] = *src++;
    }
    isceSifSetDChain();
    /* the library's own commands and the program's have a table each; one without a handler is dropped */
    hdr = (sceSifCmdHdr *)packet;
    if (hdr->cid & SIF_CMD_SYSTEM) {
        n = hdr->cid & ~SIF_CMD_SYSTEM;
        if (n < state->sysCount && (func = state->sysTable[n].func)) {
            void *gp = SetGp(state->sysTable[n].gp);

            func(packet, state->sysTable[n].data);
            SetGp(gp);
        }
    } else {
        n = hdr->cid;
        if (n < state->userCount && (func = state->userTable[n].func)) {
            void *gp = SetGp(state->userTable[n].gp);

            func(packet, state->userTable[n].data);
            SetGp(gp);
        }
    }
    __asm__("sync.l; ei");
    return 0;
}

/* Writes back and invalidates the data cache lines of [ptr, ptr + size), 64 bytes each: Sony's own assembly. */
void sceSifWriteBackDCache(void *ptr, int size)
{
#define DHWBIN 0x18 /* the cache instruction's "hit write-back invalidate" for the data cache */
#define ptr    $4
#define size   $5
#define mask   $25 /* -64: the start of a cache line */
#define line   $8  /* the line to write back */
#define last   $9  /* the last line */
#define bytes  $10 /* from the first line to the last */
#define lines  $11 /* how many there are */
#define single $9  /* the lines beyond a multiple of eight, which go first */
#define eights $10 /* passes of eight lines left */
    __asm__(
        LINE(.set noreorder)
        LINE(lui mask, 0xffff)
        LINE(ori mask, mask, 0xffc0)
        LINE(blez size, $LwriteBack_done)
        LINE(  addu bytes, ptr, size)
        LINE(and line, ptr, mask)
        LINE(addiu bytes, bytes, -1)  /* the last byte */
        LINE(and last, bytes, mask)
        LINE(subu bytes, last, line)
        LINE(srl lines, bytes, 6)
        LINE(addiu lines, lines, 1)
        LINE(andi single, lines, 7)
        LINE(beqz single, $LwriteBack_eights)
        LINE(  srl eights, lines, 3)
        LINE($LwriteBack_single:)
        LINE(sync)
        LINE(cache DHWBIN, 0(line))
        LINE(sync)
        LINE(nop)
        LINE(addiu single, single, -1)
        LINE(bgtz single, $LwriteBack_single)
        LINE(  addiu line, line, 64)
        LINE($LwriteBack_eights:)
        LINE(beqz eights, $LwriteBack_done)
        LINE($LwriteBack_eight:)
        LINE(  addiu eights, eights, -1)  /* the delay slot on the first turn */
        LINE(sync)
        LINE(cache DHWBIN, 0(line))
        LINE(sync)
        LINE(cache DHWBIN, 64(line))
        LINE(sync)
        LINE(cache DHWBIN, 128(line))
        LINE(sync)
        LINE(cache DHWBIN, 192(line))
        LINE(sync)
        LINE(cache DHWBIN, 256(line))
        LINE(sync)
        LINE(cache DHWBIN, 320(line))
        LINE(sync)
        LINE(cache DHWBIN, 384(line))
        LINE(sync)
        LINE(cache DHWBIN, 448(line))
        LINE(sync)
        LINE(bgtz eights, $LwriteBack_eight)
        LINE(  addiu line, line, 512)
        LINE($LwriteBack_done:)
        LINE(jr $31)
        LINE(  nop)
    );
#undef DHWBIN
#undef ptr
#undef size
#undef mask
#undef line
#undef last
#undef bytes
#undef lines
#undef single
#undef eights
}
