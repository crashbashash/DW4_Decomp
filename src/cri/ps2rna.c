/* CRI PS2RNA (PS2RNA Ver.1.30): the ADX renderer whose voices play on the IOP. Each handle feeds its
 * channels from EE stream joints to IOP ones through DTR transfers; its settings are kept twice,
 * as set (ee_) and as last sent (iop_), and the DTX send callback turns every difference into an IOP command.
 * With voices set up but none to play, the library is off and every entry point does nothing. */
#include "dw4/cri/sj.h"
#include "dw4/cri/ps2rna.h"
#include "dw4/cri/dtx.h"
#include "dw4/cri/dtr.h"
#include "dw4/cri/cricfg.h"
#include "dw4/cri/adxmsg.h"
#include <string.h>
#include "dw4/sony/sifdev.h"

#define PS2RNA_MAX_OBJ 16
#define PS2RNA_MAX_PSJ 32
#define PS2RNA_DEF_NVOICE 16
#define PS2RNA_DEF_IOP_WKSIZE 0x41000
#define PS2RNA_VOICE_IOP_WKSIZE 0x4100 /* PS2RNA_RMT_WKSIZE + PS2RNA_PSJ_BUFSIZE */
#define PS2RNA_RMT_WKSIZE 256           /* IOP work per SJRMT */
#define PS2RNA_UNI_WKSIZE 256           /* EE work per SJUNI */
#define PS2RNA_PSJ_BUFSIZE 0x4000       /* IOP buffer per voice */
#define PS2RNA_DTX_ID 1
#define PS2RNA_DTX_HEAPSIZE 2256
#define PS2RNA_DEF_SFREQ 48000
#define PS2RNA_BIT_PER_SMPL 16
#define PS2RNA_MIN_OUTVOL (-999)
#define PS2RNA_MAX_OUTPAN 15
#define PS2RNA_MAX_PORT 2
#define PS2RNA_MAX_CMD 128              /* commands in one exchange */
#define PS2RNA_DTX_BSIZE 2176           /* sizeof(Ps2RnaCmdList) and the DTX trailer, rounded up */
#define PS2RNA_IOP_VOICE_WKSIZE 1024    /* IOP work of the renderer per voice */

/* DTX remote procedures on the IOP side */
enum Ps2RnaRpc {
    PS2RNA_RPC_CREATE = 8,
    PS2RNA_RPC_DESTROY = 9,
    PS2RNA_RPC_INIT = 10,
    PS2RNA_RPC_OUTMODE = 11,
    PS2RNA_RPC_INIT_PORT = 12,
    PS2RNA_RPC_FINISH_PORT = 13,
    PS2RNA_RPC_START_AUX = 14,
    PS2RNA_RPC_STOP_AUX = 15,
    PS2RNA_RPC_OPEN_PORT = 16,
    PS2RNA_RPC_CLOSE_PORT = 17
};

/* The commands the send callback queues for the IOP, one per setting. */
enum Ps2RnaCmdCode {
    PS2RNA_CMD_PLAY = 2,
    PS2RNA_CMD_NCH = 3,
    PS2RNA_CMD_SFREQ = 4,
    PS2RNA_CMD_OUTVOL = 5,
    PS2RNA_CMD_STOPFLAG = 8,
    PS2RNA_CMD_OUTPAN = 9,
    PS2RNA_CMD_AUXSW = 10,
    PS2RNA_CMD_OUTMODE = 11,
    PS2RNA_CMD_DUALSW = 12,
    PS2RNA_CMD_OUTBALANCE = 13
};

typedef struct Ps2RnaCmd {
    short op;   /* Ps2RnaCmdCode */
    void *id;   /* the IOP handle, 0 for the output mode */
    int val;
    int val2;
} Ps2RnaCmd;

/* The block one DTX exchange carries to the IOP. */
typedef struct Ps2RnaCmdList {
    int ncmd;
    int rsv[3];
    Ps2RnaCmd cmd[PS2RNA_MAX_CMD];
} Ps2RnaCmdList;

/* ps2rna_port_mode, the output ports the IOP reported: port 0, port 1 or both. */
#define PS2RNA_PORT_BOTH 2

static char *volatile ps2rna_ver_ptr = "\nPS2RNA Ver.1.30 Build:Oct  6 2004 11:47:43\n";
/* The gain in 1/256 for each tenth of a decibel of attenuation, 256 * 10^(-i / 200) rounded down; silent from 48.2 dB
 * on. */
static int ps2rna_vol_tbl[1000] = {
    256, 253, 250, 247, 244, 241, 238, 236, 233, 230, 228, 225, 222, 220, 217, 215, 212, 210, 208, 205, 203, 201, 198,
    196, 194, 191, 189, 187, 185, 183, 181, 179, 177, 175, 173, 171, 169, 167, 165, 163, 161, 159, 157, 156, 154, 152,
    150, 149, 147, 145, 143, 142, 140, 139, 137, 135, 134, 132, 131, 129, 128, 126, 125, 123, 122, 121, 119, 118, 117,
    115, 114, 113, 111, 110, 109, 107, 106, 105, 104, 103, 101, 100, 99, 98, 97, 96, 95, 94, 92, 91, 90, 89, 88, 87,
    86, 85, 84, 83, 82, 81, 80, 80, 79, 78, 77, 76, 75, 74, 73, 72, 72, 71, 70, 69, 68, 68, 67, 66, 65, 65, 64, 63,
    62, 62, 61, 60, 60, 59, 58, 57, 57, 56, 56, 55, 54, 54, 53, 52, 52, 51, 51, 50, 49, 49, 48, 48, 47, 47, 46, 46,
    45, 45, 44, 43, 43, 42, 42, 41, 41, 41, 40, 40, 39, 39, 38, 38, 37, 37, 37, 36, 36, 35, 35, 34, 34, 34, 33, 33,
    32, 32, 32, 31, 31, 31, 30, 30, 30, 29, 29, 29, 28, 28, 28, 27, 27, 27, 26, 26, 26, 25, 25, 25, 25, 24, 24, 24,
    23, 23, 23, 23, 22, 22, 22, 22, 21, 21, 21, 21, 20, 20, 20, 20, 19, 19, 19, 19, 18, 18, 18, 18, 18, 17, 17, 17,
    17, 17, 16, 16, 16, 16, 16, 15, 15, 15, 15, 15, 15, 14, 14, 14, 14, 14, 14, 13, 13, 13, 13, 13, 13, 12, 12, 12,
    12, 12, 12, 12, 11, 11, 11, 11, 11, 11, 11, 11, 10, 10, 10, 10, 10, 10, 10, 10, 9, 9, 9, 9, 9, 9, 9, 9, 9, 8, 8,
    8, 8, 8, 8, 8, 8, 8, 8, 8, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 5, 5, 5, 5,
    5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 3, 3, 3, 3, 3, 3, 3,
    3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2,
    2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
    1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
};
static int ps2rna_nvoice = 0;
static int ps2rna_iop_wksize = 0;
static int ps2rna_setup_voice = 0;
static void *ps2rna_iop_heap = 0;
static char *ps2rna_iop_work = 0;
static signed char ps2rna_iop_alloced = 0;
static int ps2rna_rna_heap_size = 0;
static void *ps2rna_rna_heap = 0;
static void *ps2rna_rna_work = 0;
static int ps2rna_rna_nvoice = 0;
static int ps2rna_nste = 0;
static int ps2rna_nmono = 0;
static int ps2rna_aux_on = 0;
static int ps2rna_outmode = 0;
static int ps2rna_iop_outmode = 0;
static int ps2rna_port_on[PS2RNA_MAX_PORT] = {0};
static int ps2rna_port_mode = 0;
static int ps2rna_init_cnt = 0;
static char *ps2rna_dtx_eewk = 0;
static void *ps2rna_dtx_heap = 0;
static char *ps2rna_dtx_iopwk = 0;
static Ps2RnaPsj ps2rna_psj[PS2RNA_MAX_PSJ] = {0};
static char ps2rna_psj_buf[PS2RNA_MAX_PSJ][PS2RNA_UNI_WKSIZE] = {0};
/* nothing reads this */
static char ps2rna_psj_reserved[256] = {0};
static Ps2Rna ps2rna_obj[PS2RNA_MAX_OBJ] = {0};
static DtxObj *ps2rna_dtx = 0;
static int ps2rna_dtx_bsize = 0;
static char ps2rna_dtx_eebuf[PS2RNA_DTX_HEAPSIZE] = {0};
void ps2rna_sndcbf(void *obj, void *buf, int size);
void ps2rna_init_port(void);

#define PS2RNA_IS_OFF() (ps2rna_setup_voice == 1 && ps2rna_nvoice <= 0)

void ps2rna_exec_one(Ps2Rna *rna);

void PS2RNA_SetupVoice(int nste, int nmono)
{
    int nvoice;

    if (nste < 0) {
        ADXMSG_PrintErr("PS2RNA_SetupVoice:Illigal parameter(nste=%d).", nste);
        return;
    }
    if (nmono < 0) {
        ADXMSG_PrintErr("PS2RNA_SetupVoice:Illigal parameter(nmono=%d).", nmono);
        return;
    }
    nvoice = nste * 2 + nmono;
    if (nvoice > PS2RNA_MAX_PSJ) {
        ADXMSG_PrintErr("PS2RNA_SetupVoice:The set-up value exceeded maximum(MAX=%d).", PS2RNA_MAX_PSJ);
        return;
    }
    ps2rna_nvoice = nvoice;
    ps2rna_nste = nste;
    ps2rna_nmono = nmono;
    ps2rna_iop_wksize = nvoice * PS2RNA_VOICE_IOP_WKSIZE;
    ps2rna_setup_voice = 1;
}

/* Allocates the IOP work once and builds one SJRMT/SJUNI/SJX path per voice; any failure hangs. */
void ps2rna_init_psj(void)
{
    Ps2RnaPsj *psj;
    char *work;
    int i;

    if (ps2rna_setup_voice == 0) {
        ps2rna_nvoice = PS2RNA_DEF_NVOICE;
        ps2rna_iop_wksize = PS2RNA_DEF_IOP_WKSIZE;
    }
    if (ps2rna_iop_heap == 0) {
        ps2rna_iop_heap = sceSifAllocIopHeap(ps2rna_iop_wksize + DTX_ALIGN);
        if (ps2rna_iop_heap == 0) {
            ADXMSG_PrintErr("PS2RNA: E01112903: Failed, sceSifAllocIopHeap(%d) in ps2rna_init_psj\n",
                            ps2rna_iop_wksize + DTX_ALIGN);
            for (;;) {
            }
        }
        ADXMSG_PrintErr("PS2RNA: sceSifAllocIopHeap(%d) ret=0x%08x\n", ps2rna_iop_wksize + DTX_ALIGN, ps2rna_iop_heap);
        ps2rna_iop_work = DTX_ALIGN_WORK(ps2rna_iop_heap);
        ps2rna_iop_alloced = 1;
    }
    memset(ps2rna_psj, 0, sizeof(ps2rna_psj));
    work = ps2rna_iop_work;
    for (i = 0; i < ps2rna_nvoice; i++) {
        psj = &ps2rna_psj[i];
        psj->used = 0;
        if ((int)work & (DTX_ALIGN - 1)) {
            ADXMSG_PrintErr("E0110101: ps2rna_init_psj wk size error\n");
            for (;;) {
            }
        }
        psj->sjrmt = SJUNI_CreateRmt(SJUNI_MODE_JOIN, work, PS2RNA_RMT_WKSIZE);
        work += PS2RNA_RMT_WKSIZE;
        if (psj->sjrmt == 0) {
            ADXMSG_PrintErr("E0110102: ps2rna_init_psj: can't creat SJUNI_CreaetRmt\n");
            for (;;) {
            }
        }
        if ((int)work & (DTX_ALIGN - 1)) {
            ADXMSG_PrintErr("E0110103: ps2rna_init_psj: wk size error\n");
            for (;;) {
            }
        }
        psj->sjuni = SJUNI_Create(SJUNI_MODE_JOIN, ps2rna_psj_buf[i], PS2RNA_UNI_WKSIZE);
        if (psj->sjuni == 0) {
            ADXMSG_PrintErr("E0110104: ps2rna_init_psj: can't creat SJUNI_Creaet\n");
            for (;;) {
            }
        }
        psj->ck.len = PS2RNA_PSJ_BUFSIZE;
        psj->ck.data = work;
        SJ_PutChunk(psj->sjuni, SJ_LIN_FREE, &psj->ck);
        work += PS2RNA_PSJ_BUFSIZE;
        psj->sjx = SJX_Create(psj->sjuni, psj->sjrmt, SJ_LIN_DATA);
        if (psj->sjx == 0) {
            ADXMSG_PrintErr("E0110105: ps2rna_init_psj: can't creat SJX_Create\n");
            for (;;) {
            }
        }
    }
}

void ps2rna_finish_psj(void)
{
    Ps2RnaPsj *psj;
    int i;

    for (i = 0; i < ps2rna_nvoice; i++) {
        psj = &ps2rna_psj[i];
        if (psj->sjrmt != 0) {
            SJRMT_Destroy(psj->sjrmt);
        }
        if (psj->sjuni != 0) {
            SJ_Destroy(psj->sjuni);
        }
        if (psj->sjx != 0) {
            SJX_Destroy(psj->sjx);
        }
        memset(psj, 0, sizeof(*psj));
    }
    if (ps2rna_iop_alloced == 1) {
        sceSifFreeIopHeap(ps2rna_iop_heap);
        ps2rna_iop_heap = 0;
        ps2rna_iop_alloced = 0;
    }
}

Ps2RnaPsj *ps2rna_get_psj(void)
{
    Ps2RnaPsj *psj = 0;
    int i;

    for (i = 0; i < ps2rna_nvoice; i++) {
        psj = &ps2rna_psj[i];
        if (psj->used == 0) {
            break;
        }
    }
    if (i == ps2rna_nvoice) {
        return 0;
    }
    psj->used = 1;
    return psj;
}

void ps2rna_release_psj(Ps2RnaPsj *psj)
{
    psj->used = 0;
}

/* The DTX receive callback: the IOP's reply is a spin count to wait out; no reply hangs. */
void ps2rna_rcvcbf(void *obj, void *buf, int size)
{
    int *reply = buf;
    int spin;

    if (reply == 0) {
        for (;;) {
        }
    }
    spin = *reply;
    if (spin > 0) {
        while (--spin) {
        }
    }
}

/* The DTX send callback: queues a command for each setting that differs from what the IOP was last told, a stop
 * before the settings and a start after them. What does not fit waits for the next exchange.
 * matching construct: the gotos; natural (break): 224 words differ */
void ps2rna_sndcbf(void *obj, void *buf, int size)
{
    Ps2RnaCmdList *list = buf;
    Ps2RnaCmd *cmd = list->cmd;
    Ps2Rna *rna;
    int ncmd = 0;
    int i;
    int ch;

    for (i = 0; i < PS2RNA_MAX_OBJ; i++) {
        rna = &ps2rna_obj[i];
        if (rna->used != 1) {
            continue;
        }
        if (ncmd == PS2RNA_MAX_CMD) {
            goto full;
        }
        if (ps2rna_outmode != ps2rna_iop_outmode) {
            cmd[ncmd].op = PS2RNA_CMD_OUTMODE;
            cmd[ncmd].id = 0;
            cmd[ncmd].val = ps2rna_outmode;
            ps2rna_iop_outmode = ps2rna_outmode;
            ncmd++;
        }
        if (ncmd == PS2RNA_MAX_CMD) {
            goto full;
        }
        if (rna->ee_stopflag != rna->iop_stopflag) {
            cmd[ncmd].op = PS2RNA_CMD_STOPFLAG;
            cmd[ncmd].id = rna->ioprna;
            cmd[ncmd].val = rna->ee_stopflag;
            rna->iop_stopflag = rna->ee_stopflag;
            ncmd++;
        }
        if (ncmd == PS2RNA_MAX_CMD) {
            goto full;
        }
        if (rna->ee_plysw == 0 && rna->iop_plysw == 1) {
            cmd[ncmd].op = PS2RNA_CMD_PLAY;
            cmd[ncmd].id = rna->ioprna;
            cmd[ncmd].val = rna->ee_plysw;
            rna->iop_plysw = rna->ee_plysw;
            ncmd++;
        }
        if (ncmd == PS2RNA_MAX_CMD) {
            goto full;
        }
        if (rna->ee_auxsw != rna->iop_auxsw) {
            cmd[ncmd].op = PS2RNA_CMD_AUXSW;
            cmd[ncmd].id = rna->ioprna;
            cmd[ncmd].val = rna->ee_auxsw;
            rna->iop_auxsw = rna->ee_auxsw;
            ncmd++;
        }
        if (ncmd == PS2RNA_MAX_CMD) {
            goto full;
        }
        if (rna->ee_dualsw != rna->iop_dualsw) {
            cmd[ncmd].op = PS2RNA_CMD_DUALSW;
            cmd[ncmd].id = rna->ioprna;
            cmd[ncmd].val = rna->ee_dualsw;
            rna->iop_dualsw = rna->ee_dualsw;
            ncmd++;
        }
        if (ncmd == PS2RNA_MAX_CMD) {
            goto full;
        }
        if (rna->ee_nch != rna->iop_nch) {
            cmd[ncmd].op = PS2RNA_CMD_NCH;
            cmd[ncmd].id = rna->ioprna;
            cmd[ncmd].val = rna->ee_nch;
            rna->iop_nch = rna->ee_nch;
            ncmd++;
        }
        if (ncmd == PS2RNA_MAX_CMD) {
            goto full;
        }
        if (rna->ee_sfreq != rna->iop_sfreq) {
            cmd[ncmd].op = PS2RNA_CMD_SFREQ;
            cmd[ncmd].val = rna->ee_sfreq;
            rna->iop_sfreq = rna->ee_sfreq;
            cmd[ncmd].id = rna->ioprna;
            ncmd++;
        }
        if (ncmd == PS2RNA_MAX_CMD) {
            goto full;
        }
        if (rna->ee_vol != rna->iop_vol) {
            int gain = ps2rna_vol_tbl[-rna->ee_vol];

            cmd[ncmd].op = PS2RNA_CMD_OUTVOL;
            cmd[ncmd].id = rna->ioprna;
            cmd[ncmd].val = 0;
            cmd[ncmd].val2 = gain;
            rna->iop_vol = rna->ee_vol;
            ncmd++;
        }
        if (ncmd == PS2RNA_MAX_CMD) {
            goto full;
        }
        if (ncmd == PS2RNA_MAX_CMD - 1) {
            goto full;
        }
        for (ch = 0; ch < rna->ee_nch; ch++) {
            if (rna->ee_pan[ch] != rna->iop_pan[ch]) {
                cmd[ncmd].op = PS2RNA_CMD_OUTPAN;
                cmd[ncmd].id = rna->ioprna;
                cmd[ncmd].val = ch;
                cmd[ncmd].val2 = rna->ee_pan[ch];
                rna->iop_pan[ch] = rna->ee_pan[ch];
                ncmd++;
            }
        }
        if (rna->ee_balance != rna->iop_balance) {
            cmd[ncmd].op = PS2RNA_CMD_OUTBALANCE;
            cmd[ncmd].val = rna->ee_balance;
            rna->iop_balance = rna->ee_balance;
            cmd[ncmd].id = rna->ioprna;
            ncmd++;
        }
        if (ncmd == PS2RNA_MAX_CMD) {
            goto full;
        }
        if (rna->ee_plysw == 1 && rna->iop_plysw == 0) {
            cmd[ncmd].op = PS2RNA_CMD_PLAY;
            cmd[ncmd].id = rna->ioprna;
            cmd[ncmd].val = rna->ee_plysw;
            rna->iop_plysw = rna->ee_plysw;
            ncmd++;
        }
        if (ncmd == PS2RNA_MAX_CMD) {
            goto full;
        }
    }
full:
    list->ncmd = ncmd;
}

void PS2RNA_Init(void)
{
    int prm[3];

    ps2rna_ver_ptr;
    if (PS2RNA_IS_OFF()) {
        return;
    }
    if (ps2rna_init_cnt == 0) {
        SJRMT_Init();
        SJX_Init();
        DTX_Init();
        ps2rna_init_port();
        ps2rna_init_psj();
        memset(ps2rna_dtx_eebuf, 0, PS2RNA_DTX_HEAPSIZE);
        ps2rna_dtx_bsize = PS2RNA_DTX_BSIZE;
        ps2rna_dtx_eewk = DTX_ALIGN_WORK(ps2rna_dtx_eebuf);
        if (ps2rna_dtx_heap == 0) {
            ps2rna_dtx_heap = sceSifAllocIopHeap(PS2RNA_DTX_HEAPSIZE);
            if (ps2rna_dtx_heap == 0) {
                ADXMSG_PrintErr("PS2RNA: E01112902: Failed, sceSifAllocIopHeap(%d) in PS2RNA_Init.",
                                PS2RNA_DTX_HEAPSIZE);
                for (;;) {
                }
            }
        }
        ADXMSG_PrintErr("PS2RNA: sceSifAllocIopHeap(%d) ret=0x%08x\n", PS2RNA_DTX_HEAPSIZE, ps2rna_dtx_heap);
        ps2rna_dtx_iopwk = DTX_ALIGN_WORK(ps2rna_dtx_heap);
        ps2rna_dtx = DTX_Create(PS2RNA_DTX_ID, ps2rna_dtx_eewk, ps2rna_dtx_iopwk, ps2rna_dtx_bsize);
        if (ps2rna_dtx == 0) {
            ADXMSG_PrintErr("E0100302: PS2RNA_Init can't create DTX\n");
            for (;;) {
            }
        }
        DTX_SetRcvCbf(ps2rna_dtx, ps2rna_rcvcbf, 0);
        DTX_SetSndCbf(ps2rna_dtx, ps2rna_sndcbf, 0);
        if (ps2rna_rna_heap == 0) {
            ps2rna_rna_nvoice = ps2rna_nvoice;
            ps2rna_rna_heap_size = ps2rna_nvoice * PS2RNA_IOP_VOICE_WKSIZE + DTX_ALIGN;
            ps2rna_rna_heap = sceSifAllocIopHeap(ps2rna_rna_heap_size);
            if (ps2rna_rna_heap == 0) {
                ADXMSG_PrintErr("E02041101: Failed, sceSifAllocIopHeap(%d) in PS2RNA_Init.", ps2rna_rna_heap_size);
                for (;;) {
                }
            }
            ADXMSG_PrintErr("PS2RNA: sceSifAllocIopHeap(%d) ret=0x%08x\n", ps2rna_rna_heap_size, ps2rna_rna_heap);
        }
        ps2rna_rna_work = (void *)(((int)ps2rna_rna_heap + DTX_ALIGN - 1) & ~(DTX_ALIGN - 1));
        prm[0] = ps2rna_rna_nvoice;
        prm[1] = (int)ps2rna_rna_work;
        prm[2] = ps2rna_rna_heap_size;
        DTX_CallUrpc(PS2RNA_RPC_INIT, prm, 3, 0, 0);
    }
    ps2rna_init_cnt++;
}

void PS2RNA_SendOutMode(int outmode)
{
    int arg;

    if (!PS2RNA_IS_OFF()) {
        arg = outmode;
        DTX_CallUrpc(PS2RNA_RPC_OUTMODE, &arg, 1, 0, 0);
    }
}

/* Tells the IOP the output rate (CRI CFG's BASE_SFREQ, else 48 kHz) and opens the ports it reports. */
void ps2rna_init_port(void)
{
    int base_sfreq;
    int sfreq;
    int reply;
    int mode;

    if (PS2RNA_IS_OFF()) {
        return;
    }
    if (CRICFG_Read("BASE_SFREQ", &base_sfreq) == 0) {
        sfreq = base_sfreq;
    } else {
        sfreq = PS2RNA_DEF_SFREQ;
    }
    ps2rna_port_mode = mode = DTX_CallUrpc(PS2RNA_RPC_INIT_PORT, &sfreq, 1, &reply, 1);
    ps2rna_outmode = 0;
    ps2rna_iop_outmode = 0;
    if (mode == PS2RNA_PORT_BOTH) {
        ps2rna_port_on[0] = 1;
        ps2rna_port_on[1] = 1;
    } else {
        ps2rna_port_on[mode] = 1;
        ps2rna_port_on[mode == 0] = 0;
    }
}

void ps2rna_finish_port(void)
{
    if (!PS2RNA_IS_OFF()) {
        DTX_CallUrpc(PS2RNA_RPC_FINISH_PORT, 0, 0, 0, 0);
        ps2rna_port_on[0] = 0;
        ps2rna_port_on[1] = 0;
    }
}

void PS2RNA_StartAux(void)
{
    if (!PS2RNA_IS_OFF() && ps2rna_aux_on != 1) {
        DTX_CallUrpc(PS2RNA_RPC_START_AUX, 0, 0, 0, 0);
        ps2rna_aux_on = 1;
    }
}

void PS2RNA_StopAux(void)
{
    if (!PS2RNA_IS_OFF()) {
        if (ps2rna_aux_on != 0) {
            DTX_CallUrpc(PS2RNA_RPC_STOP_AUX, 0, 0, 0, 0);
            ps2rna_aux_on = 0;
        }
    }
}

/* A handle's aux switch can only be turned on while aux output runs. */
void PS2RNA_SetAuxSw(Ps2Rna *rna, int sw)
{
    if (PS2RNA_IS_OFF()) {
        return;
    }
    if (rna->ee_auxsw == sw) {
        return;
    }
    if (ps2rna_aux_on == 0 && sw == 1) {
        return;
    }
    rna->ee_auxsw = sw;
}

void PS2RNA_SetDualSw(Ps2Rna *rna, int sw)
{
    if (!PS2RNA_IS_OFF() && ps2rna_port_mode == PS2RNA_PORT_BOTH && rna->ee_dualsw != sw) {
        rna->ee_dualsw = sw;
    }
}

signed char PS2RNA_GetDualSw(Ps2Rna *rna)
{
    return rna->iop_dualsw;
}

void PS2RNA_OpenPort(unsigned int port)
{
    int arg[4];

    if (PS2RNA_IS_OFF()) {
        return;
    }
    if (port < PS2RNA_MAX_PORT && ps2rna_port_on[port] != 1) {
        arg[0] = port;
        DTX_CallUrpc(PS2RNA_RPC_OPEN_PORT, arg, 1, 0, 0);
        ps2rna_port_on[port] = 1;
    }
}

void PS2RNA_ClosePort(unsigned int port)
{
    int arg[4];

    if (PS2RNA_IS_OFF()) {
        return;
    }
    if (port < PS2RNA_MAX_PORT && ps2rna_port_on[port] != 0) {
        arg[0] = port;
        DTX_CallUrpc(PS2RNA_RPC_CLOSE_PORT, arg, 1, 0, 0);
        ps2rna_port_on[port] = 0;
    }
}

int PS2RNA_IsPortOpen(unsigned int port)
{
    int on = 0;

    if (port < PS2RNA_MAX_PORT) {
        on = ps2rna_port_on[port];
    }
    return on;
}

void PS2RNA_Finish(void)
{
    if (PS2RNA_IS_OFF()) {
        return;
    }
    if (--ps2rna_init_cnt == 0) {
        sceSifFreeIopHeap(ps2rna_rna_heap);
        ps2rna_rna_heap = 0;
        DTX_Destroy(ps2rna_dtx);
        ps2rna_dtx = 0;
        sceSifFreeIopHeap(ps2rna_dtx_heap);
        ps2rna_dtx_heap = 0;
        ps2rna_finish_psj();
        ps2rna_finish_port();
        DTX_Finish();
        SJX_Finish();
        SJRMT_Finish();
    }
}

Ps2Rna *PS2RNA_Create(SjObj **sjo, int nch)
{
    int arg[4];
    int reply;
    Ps2RnaPsj *psj;
    int i;
    int j;
    int k;
    Ps2Rna *rna;

    for (i = 0; i < PS2RNA_MAX_OBJ; i++) {
        rna = &ps2rna_obj[i];
        if (rna->used == 0) {
            break;
        }
    }
    if (i == PS2RNA_MAX_OBJ) {
        return 0;
    }
    if (PS2RNA_IS_OFF()) {
        rna->used = 1;
        return rna;
    }
    memset(rna, 0, sizeof(*rna));
    rna->maxnch = nch;
    for (i = 0; i < nch; i++) {
        psj = ps2rna_get_psj();
        rna->psj[i] = psj;
        if (psj == 0) {
            ADXMSG_PrintErr("E1072601: not enough PSJ handle\n");
            for (j = 0; j < nch; j++) {
                psj = rna->psj[j];
                if (psj != 0) {
                    ps2rna_release_psj(psj);
                }
            }
            return 0;
        }
    }
    arg[0] = nch;
    arg[1] = 0;
    for (i = 0; i < nch; i++) {
        arg[2 + i] = (int)rna->psj[i]->sjrmt;
    }
    rna->ioprna = (void *)DTX_CallUrpc(PS2RNA_RPC_CREATE, arg, 4, &reply, 1);
    if (rna->ioprna == 0) {
        ADXMSG_PrintErr("E0100401: can't create PS2RNA of IOP\n");
        return 0;
    }
    for (i = 0; i < nch; i++) {
        rna->dtr[i] = DTR_Create(sjo[i], rna->psj[i]->sjuni);
        if (rna->dtr[i] == 0) {
            ADXMSG_PrintErr("E1072602: can't create DTR handle\n");
            for (k = 0; k < nch; k++) {
                if (rna->dtr[k] != 0) {
                    DTR_Destroy(rna->dtr[k]);
                }
                if (rna->ioprna != 0) {  /* A bug of the original: destroyed once per channel */
                    arg[0] = (int)rna->ioprna;
                    DTX_CallUrpc(PS2RNA_RPC_DESTROY, arg, 1, 0, 0);
                }
                if (rna->psj[k] != 0) {
                    ps2rna_release_psj(rna->psj[k]);
                }
            }
            return 0;
        }
    }
    for (i = 0; i < nch; i++) {
        rna->sjo[i] = sjo[i];
    }
    rna->ee_plysw = 0;
    rna->iop_plysw = 0;
    rna->ee_nch = nch;
    rna->iop_nch = nch;
    rna->ee_auxsw = 0;
    rna->iop_auxsw = 0;
    rna->ee_vol = 0;
    rna->iop_vol = 0;
    rna->ee_dualsw = ps2rna_port_mode;
    rna->iop_dualsw = ps2rna_port_mode;
    rna->ee_stopflag = 0;
    rna->iop_stopflag = 0;
    for (i = 0; i < nch; i++) {
        rna->ee_pan[i] = 0;
        rna->iop_pan[i] = 0;
    }
    rna->trnsw = 0;
    rna->dtrstop_flg = 1;
    rna->ee_balance = 0;
    rna->iop_balance = 0;
    rna->rsv = 0;
    rna->obuf_size = SJ_GetNumData(sjo[0], SJ_LIN_DATA) + SJ_GetNumData(sjo[0], SJ_LIN_FREE);
    rna->iop_buf_size = PS2RNA_PSJ_BUFSIZE;
    rna->used = 1;
    return rna;
}

void PS2RNA_Destroy(Ps2Rna *rna)
{
    int arg[4];
    int i;

    if (!PS2RNA_IS_OFF()) {
        for (i = 0; i < rna->maxnch; i++) {
            if (rna->dtr[i] != 0) {
                DTR_Destroy(rna->dtr[i]);
            }
        }
        arg[0] = (int)rna->ioprna;
        DTX_CallUrpc(PS2RNA_RPC_DESTROY, arg, 1, 0, 0);
        for (i = 0; i < rna->maxnch; i++) {
            if (rna->psj[i] != 0) {
                ps2rna_release_psj(rna->psj[i]);
            }
        }
    }
    rna->used = 0;
}

void PS2RNA_Start(void)
{
    if (!PS2RNA_IS_OFF()) {
        ADXMSG_PrintErr("PS2RNA_Start: not implemented\n");
    }
}

void PS2RNA_SetTransSw(Ps2Rna *rna, int sw);
void PS2RNA_SetPlaySw(Ps2Rna *rna, int sw);

void PS2RNA_Stop(Ps2Rna *rna)
{
    if (PS2RNA_IS_OFF()) {
        return;
    }
    PS2RNA_SetTransSw(rna, 0);
    PS2RNA_SetPlaySw(rna, 0);
}

/* Switches a handle's transfers to the IOP. They stop at once; on means only that ps2rna_exec_one starts them as soon as the
 * IOP's buffers are empty. */
void PS2RNA_SetTransSw(Ps2Rna *rna, int sw)
{
    int nch = rna->ee_nch;
    int i;

    if (PS2RNA_IS_OFF()) {
        return;
    }
    rna->trnsw = sw;
    if (sw == 1) {
        return;
    }
    for (i = 0; i < nch; i++) {
        DTR_Stop(rna->dtr[i]);
        rna->dtrstop_flg = 1;
        rna->trnsw = 0;
    }
}

void PS2RNA_SetPlaySw(Ps2Rna *rna, int sw)
{
    if (!PS2RNA_IS_OFF()) {
        rna->ee_plysw = sw;
    }
}

void PS2RNA_SetOutMode(int outmode)
{
    if (!PS2RNA_IS_OFF()) {
        ps2rna_outmode = outmode;
    }
}

int PS2RNA_GetOutMode(void)
{
    if (PS2RNA_IS_OFF()) {
        return 0;
    }
    return ps2rna_outmode;
}

void PS2RNA_SetStopFlag(Ps2Rna *rna, int flag)
{
    if (!PS2RNA_IS_OFF()) {
        rna->ee_stopflag = flag;
    }
}

void PS2RNA_ClearBuf(void)
{
    if (!PS2RNA_IS_OFF()) {
        ADXMSG_PrintErr("PS2RNA_ClearBuf: not implemented\n");
    }
}

void PS2RNA_SetPcmType(void)
{
    if (!PS2RNA_IS_OFF()) {
        ADXMSG_PrintErr("PS2RNA_SetPcmType: not implemented\n");
    }
}

void PS2RNA_GetTime(Ps2Rna *rna, int *ncount, int *tscale)
{
    if (!PS2RNA_IS_OFF()) {
        *ncount = 0;
        *tscale = PS2RNA_DEF_SFREQ;
    }
}

int PS2RNA_GetNumData(Ps2Rna *rna)
{
    SjObj *sjuni;

    if (PS2RNA_IS_OFF()) {
        return 0;
    }
    sjuni = rna->psj[0]->sjuni;
    return (PS2RNA_PSJ_BUFSIZE - SJ_GetNumData(sjuni, SJ_LIN_FREE)) / 2;
}

/* The samples (2 bytes each) that the first channel's IOP buffer has room for; the others are filled in step. */
int PS2RNA_GetNumRoom(Ps2Rna *rna)
{
    SjObj *sjuni;

    if (PS2RNA_IS_OFF()) {
        return 0;
    }
    sjuni = rna->psj[0]->sjuni;
    return SJ_GetNumData(sjuni, SJ_LIN_FREE) / 2;
}

/* Once every channel's IOP buffer is empty, starts the transfers of a handle that waits for them. */
void ps2rna_exec_one(Ps2Rna *rna)
{
    SjChunk ck;
    int nfree;
    int i;

    if (rna->trnsw != 1) {
        return;
    }
    nfree = 0;
    for (i = 0; i < rna->ee_nch; i++) {
        if (DTR_GetStat(rna->dtr[i]) != DTR_STAT_EXEC) {
            if (SJ_GetNumData(rna->psj[i]->sjuni, SJ_LIN_FREE) == rna->iop_buf_size) {
                nfree++;
            }
        }
    }
    if (nfree != rna->ee_nch) {
        return;
    }
    for (i = 0; i < rna->ee_nch; i++) {
        SJ_GetChunk(rna->psj[i]->sjuni, SJ_LIN_FREE, SJCK_LEN_MAX, &ck);
        SJ_PutChunk(rna->psj[i]->sjuni, SJ_LIN_FREE, &ck);
        SJ_GetChunk(rna->psj[i]->sjuni, SJ_LIN_FREE, SJCK_LEN_MAX, &ck);
        if (ck.len != rna->iop_buf_size) {
            for (;;) {
            }
        }
        SJ_PutChunk(rna->psj[i]->sjuni, SJ_LIN_FREE, &ck);
        rna->ee_stopflag = 0;
        DTR_Start(rna->dtr[i]);
    }
}

void PS2RNA_ExecServer(void)
{
    int i;

    if (PS2RNA_IS_OFF()) {
        return;
    }
    SJCRS_BeginSvr();
    for (i = 0; i < PS2RNA_MAX_OBJ; i++) {
        if (ps2rna_obj[i].used == 1) {
            ps2rna_exec_one(&ps2rna_obj[i]);
        }
    }
    SJCRS_EndSvr();
    DTR_ExecServer();
    SJX_ExecServer();
}

void PS2RNA_SetStartSmpl(void)
{
    if (!PS2RNA_IS_OFF()) {
        ADXMSG_PrintErr("PS2RNA_SetStartSmpl: not implemented\n");
    }
}

void PS2RNA_SetNumChan(Ps2Rna *rna, int nch)
{
    if (!PS2RNA_IS_OFF()) {
        rna->ee_nch = nch;
    }
}

void PS2RNA_SetSfreq(Ps2Rna *rna, int sfreq)
{
    if (!PS2RNA_IS_OFF()) {
        rna->ee_sfreq = sfreq;
    }
}

void PS2RNA_SetOutVol(Ps2Rna *rna, int vol)
{
    if (!PS2RNA_IS_OFF()) {
        if (vol > 0) {
            vol = 0;
        }
        if (vol < PS2RNA_MIN_OUTVOL) {
            vol = PS2RNA_MIN_OUTVOL;
        }
        rna->ee_vol = vol;
    }
}

void PS2RNA_SetOutPan(Ps2Rna *rna, int ch, int pan)
{
    int clamped;

    if (!PS2RNA_IS_OFF()) {
        clamped = -PS2RNA_MAX_OUTPAN;
        if (pan >= -PS2RNA_MAX_OUTPAN) {
            clamped = pan;
        }
        if (clamped > PS2RNA_MAX_OUTPAN) {
            clamped = PS2RNA_MAX_OUTPAN;
        }
        rna->ee_pan[ch] = clamped;
    }
}

void PS2RNA_SetOutBalance(Ps2Rna *rna, int balance)
{
    if (!PS2RNA_IS_OFF()) {
        rna->ee_balance = balance;
    }
}

void PS2RNA_SetBitPerSmpl(Ps2Rna *rna, int bps)
{
    if (PS2RNA_IS_OFF()) {
        return;
    }
    if (bps != PS2RNA_BIT_PER_SMPL) {
        ADXMSG_PrintErr("PS2RNA_SetBitPerSmpl: not support %d bps\n", bps);
    }
}

int PS2RNA_GetStartSmpl(void)
{
    if (PS2RNA_IS_OFF()) {
        return 0;
    }
    ADXMSG_PrintErr("PS2RNA_GetStartSmpl: not implemented\n");
    return 0;
}

int PS2RNA_GetSfreq(Ps2Rna *rna)
{
    if (PS2RNA_IS_OFF()) {
        return 0;
    }
    return rna->ee_sfreq;
}

int PS2RNA_GetOutVol(Ps2Rna *rna)
{
    if (PS2RNA_IS_OFF()) {
        return 0;
    }
    return rna->ee_vol;
}

int PS2RNA_GetOutPan(Ps2Rna *rna, int ch)
{
    if (PS2RNA_IS_OFF()) {
        return 0;
    }
    return rna->ee_pan[ch];
}

int PS2RNA_GetOutBalance(Ps2Rna *rna)
{
    if (PS2RNA_IS_OFF()) {
        return 0;
    }
    return rna->ee_balance;
}

int PS2RNA_GetBitPerSmpl(void)
{
    if (PS2RNA_IS_OFF()) {
        return PS2RNA_BIT_PER_SMPL;
    }
    return PS2RNA_BIT_PER_SMPL;
}

int PS2RNA_IsOverflow(void)
{
    if (PS2RNA_IS_OFF()) {
        return 0;
    }
    ADXMSG_PrintErr("PS2RNA_IsOverflow: not implemented\n");
    return 0;
}

void PS2RNA_ClearOverflow(void)
{
    if (!PS2RNA_IS_OFF()) {
        ADXMSG_PrintErr("PS2RNA_ClearOverflow: not implemented\n");
    }
}

void PS2RNA_Flush(void)
{
}

int PS2RNA_DiscardData(Ps2Rna *rna, int nsmpl)
{
    if (PS2RNA_IS_OFF()) {
        return 0;
    }
    ADXMSG_PrintErr("PS2RNA_DiscardData: not implemented\n");
    return 0;
}

void PS2RNA_SetTotalNumSmpl(void)
{
    if (!PS2RNA_IS_OFF()) {
        ADXMSG_PrintErr("PS2RNA_SetTotalNumSmpl: not implemented\n");
    }
}

int PS2RNA_SetStmHdInfo(Ps2Rna *rna, char *info)
{
    if (PS2RNA_IS_OFF()) {
        return 0;
    }
    ADXMSG_PrintErr("PS2RNA_SetStmHdInfo: not implemented\n");
    return 0;
}

/* The two buffers (stream joints) the samples of a channel go through on their way to the sound processor: SjUni on this processor, SjRmt on
 * the IOP. Only ADXT's debugging print asks for them. */
SjObj *PS2RNA_GetSjUni(Ps2Rna *rna, int ch)
{
    if (PS2RNA_IS_OFF()) {
        return 0;
    }
    return rna->psj[ch]->sjuni;
}

void *PS2RNA_GetSjRmt(Ps2Rna *rna, int ch)
{
    if (PS2RNA_IS_OFF()) {
        return 0;
    }
    return rna->psj[ch]->sjrmt;
}
