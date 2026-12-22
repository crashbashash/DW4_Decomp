/* CRI SJX: joins an EE-side SJ line to an IOP-side SJ over DTX. On every exchange the send callback
 * gathers the chunks waiting on each joined line into a list for the IOP, and the receive callback puts
 * back the chunks the IOP returns. */
#include "dw4/cri/sj.h"
#include <string.h>
#include "dw4/cri/sndf.h"
#include "dw4/cri/dtx.h"
#include "dw4/cri/adxmsg.h"
#include "dw4/sony/sifdev.h"

#define SJX_MAX_OBJ 32
#define SJX_MAX_SEND 128
#define SJX_WK_SIZE 2256          /* the work area of either side, before it is aligned */
#define SJX_DTX_WKLEN 2176        /* sizeof(SjxList) and the DTX trailer, rounded up */
#define SJX_DTX_ID 0

enum SjxRpc {
    SJX_RPC_CREATE = 0,
    SJX_RPC_DESTROY = 1,
    SJX_RPC_START = 3
};

struct SjxObj {
    signed char used;
    unsigned short xid;     /* resets so far, sent with every chunk */
    SjObj *sjsrc;           /* the EE-side SJ */
    void *sjdst;            /* the IOP-side SJ */
    int lin;
    void *iopsjx;           /* the IOP's handle for this join */
};

/* One chunk in an exchange list. The EE sends the IOP's handle, the IOP answers with the SjxObj. */
typedef struct SjxEntry {
    signed char busy;
    signed char line;
    unsigned short xid;
    void *sjx;
    SjChunk ck;
} SjxEntry;

typedef struct SjxList {
    int nentry;
    int rsv[3];
    SjxEntry entry[SJX_MAX_SEND];
} SjxList;

static char *sjx_build = "\nSJX Ver.1.08 Build:Oct  6 2004 11:47:21\n";
static int sjx_init_cnt = 0;
static char *sjx_eewk = 0;
static void *sjx_iopheap = 0;
static char *sjx_iopwk = 0;
static SjxObj sjx_obj[SJX_MAX_OBJ] = {0};
static DtxObj *sjx_dtx = 0;
static int sjx_wklen = 0;
static char sjx_eewkbuf[SJX_WK_SIZE] = {0};

/* The IOP has sent its list: every piece of a ring it has finished with goes back into the EE's stream joint, on the line named.
 * An entry that is `busy` is not to be touched. No buffer at all is a fatal error: it stops here. */
void sjx_rcvcbf(void *obj, void *buf, int size)
{
    SjxList *list = buf;
    SjxEntry *entry;
    SjObj *sj;
    int nentry;
    int i;

    if (list == 0) {
        for (;;) {
        }
    }
    nentry = list->nentry;
    SJCRS_Lock();
    for (i = 0; i < nentry; i++) {
        entry = &list->entry[i];
        if (entry->busy == 0) {
            sj = ((SjxObj *)entry->sjx)->sjsrc;
            SJ_PutChunk(sj, entry->line, &entry->ck);
        }
    }
    SJCRS_Unlock();
}

void sjx_sndcbf(void *obj, void *buf, int size)
{
    SjxList *list = buf;
    SjxObj *sjx;
    SjxEntry *entry;
    SjChunk ck;
    int nentry;
    int i;

    entry = list->entry;
    nentry = 0;
    SJCRS_Lock();
    sjx = sjx_obj;
    for (i = 0; i < SJX_MAX_OBJ; i++, sjx++) {
        if (sjx->used != 1) {
            continue;
        }
        for (;;) {
            if (nentry == SJX_MAX_SEND) {
                goto full;
            }
            SJ_GetChunk(sjx->sjsrc, sjx->lin, SJCK_LEN_MAX, &ck);
            if (ck.len == 0) {
                break;
            }
            entry[nentry].busy = 0;
            entry[nentry].sjx = sjx->iopsjx;
            entry[nentry].line = sjx->lin;
            entry[nentry].ck = ck;
            entry[nentry].xid = sjx->xid;
            nentry++;
        }
    }
full:
    SJCRS_Unlock();
    list->nentry = nentry;
}

void SJX_ExecServer(void)
{
    DTX_ExecServer();
}

void SJX_Init(void)
{
    if (sjx_init_cnt == 0) {
        memset(sjx_eewkbuf, 0, sizeof(sjx_eewkbuf));
        DTX_Init();
        sjx_wklen = SJX_DTX_WKLEN;
        sjx_eewk = DTX_ALIGN_WORK(sjx_eewkbuf);
        if (sjx_iopheap == 0) {
            sjx_iopheap = sceSifAllocIopHeap(SJX_WK_SIZE);
            if (sjx_iopheap == 0) {
                ADXMSG_PrintErr("E0100301: SJX_Init can't allocate IOP Heap\n");
                for (;;) {
                }
            }
        }
        sjx_iopwk = DTX_ALIGN_WORK(sjx_iopheap);
        sjx_dtx = DTX_Create(SJX_DTX_ID, sjx_eewk, sjx_iopwk, sjx_wklen);
        if (sjx_dtx == 0) {
            ADXMSG_PrintErr("E0100302: SJX_Init can't create DTX\n");
            for (;;) {
            }
        }
        DTX_SetRcvCbf(sjx_dtx, sjx_rcvcbf, 0);
        DTX_SetSndCbf(sjx_dtx, sjx_sndcbf, 0);
        DTX_CallUrpc(SJX_RPC_START, 0, 0, 0, 0);
    }
    sjx_init_cnt++;
}

void SJX_Finish(void)
{
    if (--sjx_init_cnt == 0) {
        DTX_Destroy(sjx_dtx);
        sjx_dtx = 0;
        if (sjx_iopheap != 0) {
            sceSifFreeIopHeap(sjx_iopheap);
            sjx_iopheap = 0;
        }
        DTX_Finish();
    }
}

SjxObj *SJX_Create(SjObj *sj, void *sjrmt, int line)
{
    int request[4];
    SjxObj *sjx;
    int i;

    for (i = 0; i < SJX_MAX_OBJ; i++) {
        sjx = &sjx_obj[i];
        if (sjx->used == 0) {
            break;
        }
    }
    if (i == SJX_MAX_OBJ) {
        return 0;
    }
    memset(sjx, 0, sizeof(*sjx));
    sjx->sjsrc = sj;
    sjx->lin = line;
    sjx->sjdst = sjrmt;
    request[0] = (int)sj;
    request[1] = (int)sjrmt;
    request[2] = line;
    request[3] = (int)sjx;
    sjx->iopsjx = (void *)DTX_CallUrpc(SJX_RPC_CREATE, request, 4, request, 1);
    if (sjx->iopsjx == 0) {
        ADXMSG_PrintErr("E0100401: can't create SJX of IOP\n");
        return 0;
    }
    sjx->used = 1;
    return sjx;
}

void SJX_Destroy(SjxObj *sjx)
{
    int request[1];

    request[0] = (int)sjx->iopsjx;
    DTX_CallUrpc(SJX_RPC_DESTROY, request, 1, 0, 0);
    sjx->used = 0;
}

/* Begins a new count: the number of resets goes to the IOP with every chunk. Nothing in the game calls it. */
void SJX_Reset(SjxObj *sjx)
{
    sjx->xid = sjx->xid + 1;
}
