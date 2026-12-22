/* CRI DTX (data exchange): a work area that the EE and the IOP pass back and forth by SIF DMA, and remote procedure
 * calls to the IOP's side of it. SJX and PS2RNA each keep one exchange; SJRMT and PS2RNA make the calls. */
#include <stdio.h>
#include <string.h>
#include "dw4/support/eekernel.h"
#include "dw4/cri/svm.h"
#include "dw4/cri/sj.h"
#include "dw4/cri/dtx.h"
#include "dw4/cri/adxmsg.h"
#include "dw4/sony/libkernl.h"
#include "dw4/sony/sif.h"

#define DTX_RPC_ID 0x90000200
#define DTX_MAX_URPC 64
#define DTX_DEF_FILL 0xAA
#define DTX_UNCACHED 0x20000000  /* the address bit that bypasses the data cache */

/* The commands of the RPC server on either side. */
enum DtxRpc {
    DTX_RPC_CREATE = 2,
    DTX_RPC_DESTROY = 3,
    DTX_RPC_URPC = 0x400    /* the first of DTX_MAX_URPC that the libraries over DTX register */
};

enum DtxState {
    DTX_STATE_EE = 0,       /* the work area is ours to fill */
    DTX_STATE_IOP = 1       /* sent, and not yet answered */
};

/* The last 64 bytes of the work area: its last word counts the transfers, and a count above one's own says that a new
 * block has arrived. */
typedef struct DtxTrailer {
    int rsv[15];
    int count;
} DtxTrailer;

struct DtxObj {
    signed char used;       /* 0x00 */
    signed char wait_flag;  /* 0x01: DtxState */
    signed char send_flag;  /* 0x02: cleared to stop sending */
    char rsv;               /* 0x03 */
    void *dtxsvr;           /* 0x04: the IOP's handle */
    int ticket_no;          /* 0x08: transfers so far, both ways */
    char *dt;               /* 0x0c: our work area */
    int dtlen;              /* 0x10: what the callbacks may use of it: trlen without the trailer */
    DtxTrailer *ftr;        /* 0x14: uncached alias of dt + dtlen */
    void *trdt;             /* 0x18: the IOP's work area */
    int trlen;              /* 0x1c: the size of either */
    DtxCbf rcvcbf;          /* 0x20: called with a block that has arrived */
    void *rcvcbo;           /* 0x24 */
    DtxCbf sndcbf;          /* 0x28: called to fill the next one */
    void *sndcbo;           /* 0x2c */
    sceSifDmaData dma;      /* 0x30 */
    unsigned int dma_id;    /* 0x40 */
};

static char *dtx_build = "\nDTX Ver.1.08 Build:Oct  6 2004 11:47:40\n";
static int dtx_rpc_id = DTX_RPC_ID;
static volatile int dtx_proc_init_flag = 0;
int dtx_send_sw = 1;
static int dtx_def_rcvcbf_cnt = 0;
static int dtx_def_sndcbf_cnt = 0;
static int dtx_exechndl_cnt = 0;
static int dtx_init_cnt = 0;
static DtxObj dtx_clnt[32] = {0}; /* only the first sixteen are used */
static sceSifClientData dtx_rpc_client = {0};
static sceSifServeData dtx_sd = {0};
static sceSifQueueData dtx_qd = {0};
static char dtx_svrbuf[256] __attribute__((aligned(16))) = {0};
static void (*dtx_urpc_fn[DTX_MAX_URPC])(int obj, int *data, unsigned int nword) = {0};
static int dtx_urpc_obj[DTX_MAX_URPC] = {0};
static int dtx_sbuf[64] __attribute__((aligned(64)));
static int dtx_rbuf[64] __attribute__((aligned(64)));

/* The server for calls the other way, IOP to EE. Nothing starts it: dtx_svr_proc has no caller. */
void *dtx_rpc_func(unsigned int fno, void *buf, int size)
{
    int *data = buf;

    switch (fno) {
    case 0:
    case 1:
        break;
    case DTX_RPC_CREATE:
        data[0] = (int)DTX_Create(data[0], (char *)data[1], (void *)data[2], data[3]);
        break;
    case DTX_RPC_DESTROY:
        DTX_Destroy((DtxObj *)data[0]);
        break;
    default:
        if (fno - DTX_RPC_URPC < DTX_MAX_URPC && dtx_urpc_fn[fno - DTX_RPC_URPC] != 0) {
            dtx_urpc_fn[fno - DTX_RPC_URPC](dtx_urpc_obj[fno - DTX_RPC_URPC], data, (unsigned int)size / 4);
        }
        break;
    }
    return data;
}

int dtx_svr_proc(void)
{
    sceSifSetRpcQueue(&dtx_qd, GetThreadId());
    sceSifRegisterRpc(&dtx_sd, dtx_rpc_id, dtx_rpc_func, dtx_svrbuf, 0, 0, &dtx_qd);
    dtx_proc_init_flag = 1;
    sceSifRpcLoop(&dtx_qd);
    return 0;
}

void *dtx_create_rmt(unsigned int id, char *eewk, void *iopwk, int wklen)
{
    dtx_sbuf[0] = id;
    dtx_sbuf[1] = (int)eewk;
    dtx_sbuf[2] = (int)iopwk;
    dtx_sbuf[3] = wklen;
    sceSifCallRpc(&dtx_rpc_client, DTX_RPC_CREATE, 0, dtx_sbuf, 16, dtx_rbuf, 4, 0, 0);
    return (void *)dtx_rbuf[0];
}

void dtx_destroy_rmt(void *server)
{
    dtx_sbuf[0] = (int)server;
    sceSifCallRpc(&dtx_rpc_client, DTX_RPC_DESTROY, 0, dtx_sbuf, 4, dtx_rbuf, 0, 0, 0);
}

void dtx_def_rcvcbf(void *obj, void *buf, int size)
{
    dtx_def_rcvcbf_cnt++;
}

/* What a DTX sends as long as it has no callback of its own: a greeting with a count, and the rest filled up. */
void dtx_def_sndcbf(void *obj, void *buf, int size)
{
    int i;

    for (i = 0; i < size; i++) {
        ((char *)buf)[i] = DTX_DEF_FILL;
    }
    sprintf(buf, "Hello from EE (%d)", dtx_def_sndcbf_cnt);
    dtx_def_sndcbf_cnt++;
}

DtxObj *DTX_Open(unsigned int id)
{
    if (id >= DTX_MAX_OBJ) {
        return 0;
    }
    return &dtx_clnt[id];
}

void DTX_Close(DtxObj *dtx)
{
    dtx->rcvcbf = 0;
    dtx->rcvcbo = 0;
    dtx->sndcbf = 0;
    dtx->sndcbo = 0;
}

DtxObj *DTX_Create(unsigned int id, char *eewk, void *iopwk, int wklen)
{
    DtxObj *dtx;
    int size;

    if ((int)eewk & (DTX_ALIGN - 1)) {
        ADXMSG_PrintErr("eewk is not alignment 64 byte\n");
        return 0;
    }
    if ((int)iopwk & 31) {
        ADXMSG_PrintErr("iopwk is not alignment 32 byte\n");
        return 0;
    }
    if (wklen & (DTX_ALIGN - 1)) {
        ADXMSG_PrintErr("wklen=%d is not 64*N\n", wklen);
        return 0;
    }
    if (id >= DTX_MAX_OBJ) {
        ADXMSG_PrintErr("illeagal ID (%d) \n", id);
        return 0;
    }
    dtx = &dtx_clnt[id];
    if (dtx->used != 0) {
        return 0;
    }
    dtx->dtxsvr = dtx_create_rmt(id, eewk, iopwk, wklen);
    if (dtx->dtxsvr == 0) {
        ADXMSG_PrintErr("DTX_Create: can't create DTX of server\n");
        return 0;
    }
    size = wklen - (int)sizeof(DtxTrailer);
    dtx->dtlen = size;
    dtx->trlen = wklen;
    dtx->trdt = iopwk;
    dtx->ftr = (DtxTrailer *)((int)(eewk + size) | DTX_UNCACHED);
    dtx->ticket_no = 0;
    dtx->dt = eewk;
    dtx->wait_flag = DTX_STATE_EE;
    memset(eewk, 0, size);
    SyncDCache(dtx->dt, dtx->dt + dtx->dtlen + sizeof(DtxTrailer) - 1);
    InvalidDCache(dtx->dt, dtx->dt + dtx->dtlen + sizeof(DtxTrailer) - 1);
    dtx->rcvcbf = dtx_def_rcvcbf;
    dtx->sndcbf = dtx_def_sndcbf;
    dtx->rcvcbo = 0;
    dtx->sndcbo = 0;
    dtx->send_flag = 1;
    dtx->used = 1;
    return dtx;
}

void DTX_Destroy(DtxObj *dtx)
{
    dtx->send_flag = 0;
    while (dtx->wait_flag == DTX_STATE_IOP) {
        DTX_ExecServer();
    }
    dtx_destroy_rmt(dtx->dtxsvr);
    memset(dtx, 0, sizeof(DtxObj));
}

void DTX_SetRcvCbf(DtxObj *dtx, DtxCbf recv, void *obj)
{
    dtx->rcvcbf = recv;
    dtx->rcvcbo = obj;
}

void DTX_SetSndCbf(DtxObj *dtx, DtxCbf send, void *obj)
{
    dtx->sndcbf = send;
    dtx->sndcbo = obj;
}

/* Takes the IOP's answer when it has come, and sends the next block. */
void DTX_ExecHndl(DtxObj *dtx)
{
    dtx_exechndl_cnt++;
    if (dtx->wait_flag == DTX_STATE_IOP) {
        if (dtx->ticket_no < dtx->ftr->count) {
            InvalidDCache(dtx->dt, dtx->dt + dtx->dtlen - 1);
            dtx->rcvcbf(dtx->rcvcbo, dtx->dt, dtx->dtlen);
            dtx->ticket_no = dtx->ftr->count;
            dtx->wait_flag = DTX_STATE_EE;
        }
    }
    if (dtx->wait_flag == DTX_STATE_EE && dtx->send_flag == 1) {
        if (dtx_send_sw == 1) {
            dtx->sndcbf(dtx->sndcbo, dtx->dt, dtx->dtlen);
            dtx->ticket_no++;
            dtx->ftr->count = dtx->ticket_no;
            SyncDCache(dtx->dt, dtx->dt + dtx->dtlen - 1);
            InvalidDCache(dtx->dt, dtx->dt + dtx->dtlen + sizeof(DtxTrailer) - 1);
            dtx->dma.data = DTX_DMA_ADDR(dtx->dt);
            dtx->dma.addr = (unsigned int)dtx->trdt;
            dtx->dma.size = dtx->trlen;
            dtx->dma.mode = 0;
            dtx->dma_id = sceSifSetDma(&dtx->dma, 1);
            dtx->wait_flag = DTX_STATE_IOP;
        }
    }
}

/* The first call binds the RPC client, retrying after a delay until the IOP server answers; every call counts one more
 * user. */
void DTX_Init(void)
{
    int wait;

    if (dtx_init_cnt == 0) {
        while (1) {
            if (sceSifBindRpc(&dtx_rpc_client, dtx_rpc_id, 0) < 0) {
                ADXMSG_PrintErr("E0092101: DTX_Init bind errr\n");
                while (1) {
                }
            }
            if (dtx_rpc_client.serve != 0) {
                break;
            }
            wait = 0x10000;
            while (wait--) {
            }
        }
    }
    dtx_init_cnt++;
}

void DTX_Finish(void)
{
    DtxObj *dtx;
    int i;

    if (--dtx_init_cnt == 0) {
        dtx = dtx_clnt;
        for (i = 0; i < DTX_MAX_OBJ; i++, dtx++) {
            if (dtx->used == 1) {
                DTX_Destroy(dtx);
            }
        }
    }
}

int DTX_CallUrpc(int fno, int *send, int nsend, int *recv, int nrecv)
{
    int i;

    SVM_Lock();
    for (i = 0; i < nsend; i++) {
        dtx_sbuf[i] = send[i];
    }
    sceSifCallRpc(&dtx_rpc_client, fno + DTX_RPC_URPC, 0, dtx_sbuf, nsend * 4, dtx_rbuf, nrecv * 4, 0, 0);
    for (i = 0; i < nrecv; i++) {
        recv[i] = dtx_rbuf[i];
    }
    SVM_Unlock();
    return dtx_rbuf[0];
}

void DTX_ExecServer(void)
{
    DtxObj *dtx;
    int i;

    SJCRS_Lock();
    dtx = dtx_clnt;
    for (i = 0; i < DTX_MAX_OBJ; i++, dtx++) {
        if (dtx->used == 1) {
            DTX_ExecHndl(dtx);
        }
    }
    SJCRS_Unlock();
}
