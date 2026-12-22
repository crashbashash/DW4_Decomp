#include <stdio.h>
#include <string.h>
#include "dw4/support/eekernel.h"
#include "dw4/cri/svm.h"
#include "dw4/cri/sj.h"
#include "dw4/cri/dtx.h"
#include "dw4/cri/adxmsg.h"
#include "dw4/sony/libkernl.h"
#include "dw4/sony/sif.h"

/* The last 64 bytes of the work area the two processors pass back and forth: its last word counts the transfers, and a
 * count above one's own says that a new block has arrived. */
typedef struct DtxTrailer {
    int rsv[15];
    int count;
} DtxTrailer;

struct DtxObj {
    signed char used;       /* 0x00 */
    signed char state;      /* 0x01 */
    signed char flag;       /* 0x02 */
    char rsv;               /* 0x03 */
    int server;             /* 0x04 */
    int count;              /* 0x08 */
    char *eewk;             /* 0x0c */
    int size;               /* 0x10: wklen - 64 */
    DtxTrailer *trailer;    /* 0x14: uncached alias of eewk + size */
    int iopwk;              /* 0x18 */
    int wklen;              /* 0x1c */
    DtxCbf recv;            /* 0x20 */
    void *recv_obj;         /* 0x24 */
    DtxCbf send;            /* 0x28 */
    void *send_obj;         /* 0x2c */
    sceSifDmaData dma;      /* 0x30 */
    unsigned int dmaid;     /* 0x40 */
};

static char *dtx_build = "\nDTX Ver.1.08 Build:Oct  6 2004 11:47:40\n";
static int dtx_rpc_id = 0x90000200;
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
static void (*dtx_urpc_fn[64])(int object, int *data, unsigned int words) = {0};
static int dtx_urpc_obj[64] = {0};
static int dtx_sbuf[64] __attribute__((aligned(64)));
static int dtx_rbuf[64] __attribute__((aligned(64)));

void *dtx_rpc_func(unsigned int command, void *buf, int size)
{
    int *data = buf;

    switch (command) {
    case 0:
    case 1:
        break;
    case 2:
        data[0] = (int)DTX_Create(data[0], (char *)data[1], data[2], data[3]);
        break;
    case 3:
        DTX_Destroy((DtxObj *)data[0]);
        break;
    default:
        if (command - 0x400 < 64 && dtx_urpc_fn[command - 0x400] != 0) {
            dtx_urpc_fn[command - 0x400](dtx_urpc_obj[command - 0x400], data, (unsigned int)size / 4);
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

int dtx_create_rmt(unsigned int id, char *eewk, int iopwk, int wklen)
{
    dtx_sbuf[0] = id;
    dtx_sbuf[1] = (int)eewk;
    dtx_sbuf[2] = iopwk;
    dtx_sbuf[3] = wklen;
    sceSifCallRpc(&dtx_rpc_client, 2, 0, dtx_sbuf, 0x10, dtx_rbuf, 4, 0, 0);
    return dtx_rbuf[0];
}

void dtx_destroy_rmt(int server)
{
    dtx_sbuf[0] = server;
    sceSifCallRpc(&dtx_rpc_client, 3, 0, dtx_sbuf, 4, dtx_rbuf, 0, 0, 0);
}

void dtx_def_rcvcbf(void *obj, void *buf, int size)
{
    dtx_def_rcvcbf_cnt++;
}

void dtx_def_sndcbf(void *obj, void *buf, int size)
{
    int i;
    for (i = 0; i < size; i++) {
        ((char *)buf)[i] = 0xAA;
    }
    sprintf(buf, "Hello from EE (%d)", dtx_def_sndcbf_cnt);
    dtx_def_sndcbf_cnt++;
}

DtxObj *DTX_Open(unsigned int id)
{
    if (id >= 16) {
        return 0;
    }
    return &dtx_clnt[id];
}

void DTX_Close(DtxObj *dtx)
{
    dtx->recv = 0;
    dtx->recv_obj = 0;
    dtx->send = 0;
    dtx->send_obj = 0;
}

DtxObj *DTX_Create(unsigned int id, char *eewk, int iopwk, int wklen)
{
    DtxObj *dtx;
    int size;
    if ((int)eewk & 63) {
        ADXMSG_PrintErr("eewk is not alignment 64 byte\n");
        return 0;
    }
    if (iopwk & 31) {
        ADXMSG_PrintErr("iopwk is not alignment 32 byte\n");
        return 0;
    }
    if (wklen & 63) {
        ADXMSG_PrintErr("wklen=%d is not 64*N\n", wklen);
        return 0;
    }
    if (id >= 16) {
        ADXMSG_PrintErr("illeagal ID (%d) \n", id);
        return 0;
    }
    dtx = &dtx_clnt[id];
    if (dtx->used != 0) {
        return 0;
    }
    dtx->server = dtx_create_rmt(id, eewk, iopwk, wklen);
    if (dtx->server == 0) {
        ADXMSG_PrintErr("DTX_Create: can't create DTX of server\n");
        return 0;
    }
    size = wklen - 64;
    dtx->size = size;
    dtx->wklen = wklen;
    dtx->iopwk = iopwk;
    dtx->trailer = (DtxTrailer *)((int)(eewk + size) | 0x20000000);
    dtx->count = 0;
    dtx->eewk = eewk;
    dtx->state = 0;
    memset(eewk, 0, size);
    SyncDCache(dtx->eewk, dtx->eewk + dtx->size + 63);
    InvalidDCache(dtx->eewk, dtx->eewk + dtx->size + 63);
    dtx->recv = dtx_def_rcvcbf;
    dtx->send = dtx_def_sndcbf;
    dtx->recv_obj = 0;
    dtx->send_obj = 0;
    dtx->flag = 1;
    dtx->used = 1;
    return dtx;
}

void DTX_Destroy(DtxObj *dtx)
{
    dtx->flag = 0;
    while (dtx->state == 1) {
        DTX_ExecServer();
    }
    dtx_destroy_rmt(dtx->server);
    memset(dtx, 0, sizeof(DtxObj));
}

void DTX_SetRcvCbf(DtxObj *dtx, DtxCbf recv, void *obj)
{
    dtx->recv = recv;
    dtx->recv_obj = obj;
}

void DTX_SetSndCbf(DtxObj *dtx, DtxCbf send, void *obj)
{
    dtx->send = send;
    dtx->send_obj = obj;
}

void DTX_ExecHndl(DtxObj *dtx)
{
    dtx_exechndl_cnt++;
    if (dtx->state == 1) {
        if (dtx->count < dtx->trailer->count) {
            InvalidDCache(dtx->eewk, dtx->eewk + dtx->size - 1);
            dtx->recv(dtx->recv_obj, dtx->eewk, dtx->size);
            dtx->count = dtx->trailer->count;
            dtx->state = 0;
        }
    }
    if (dtx->state == 0 && dtx->flag == 1) {
        if (dtx_send_sw == 1) {
            dtx->send(dtx->send_obj, dtx->eewk, dtx->size);
            dtx->count++;
            dtx->trailer->count = dtx->count;
            SyncDCache(dtx->eewk, dtx->eewk + dtx->size - 1);
            InvalidDCache(dtx->eewk, dtx->eewk + dtx->size + 63);
            dtx->dma.data = (unsigned int)dtx->eewk & 0x0fffffff;
            dtx->dma.addr = dtx->iopwk;
            dtx->dma.size = dtx->wklen;
            dtx->dma.mode = 0;
            dtx->dmaid = sceSifSetDma(&dtx->dma, 1);
            dtx->state = 1;
        }
    }
}

/* DTX_Init: the first call binds the RPC client, retrying after a delay until the IOP server answers;
   every call counts one more user. */
void DTX_Init(void)
{
    int i;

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
            i = 0x10000;
            while (i--) {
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
        for (i = 0; i < 16; i++, dtx++) {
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
    sceSifCallRpc(&dtx_rpc_client, fno + 1024, 0, dtx_sbuf, nsend * 4, dtx_rbuf, nrecv * 4, 0, 0);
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
    for (i = 0; i < 16; i++, dtx++) {
        if (dtx->used == 1) {
            DTX_ExecHndl(dtx);
        }
    }
    SJCRS_Unlock();
}
