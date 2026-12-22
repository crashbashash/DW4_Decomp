/* CRI DTX: a data exchange between the EE and an IOP-side server over SIF DMA and RPC; each exchange
 * hands the send callback a buffer to fill and the receive callback the IOP's answer; src/cri/dtx.c. */
#ifndef DW4_CRI_DTX_H
#define DW4_CRI_DTX_H

#ifdef __cplusplus
extern "C" {
#endif

typedef struct DtxObj DtxObj;

#define DTX_MAX_OBJ 16

/* The work areas of both sides start on, and are sized in, whole cache lines. */
#define DTX_ALIGN 64
/* An aligned address inside an area allocated DTX_ALIGN bytes larger. */
#define DTX_ALIGN_WORK(area) ((char *)(((int)(area) + DTX_ALIGN) & ~(DTX_ALIGN - 1)))

/* The physical address of EE memory, as a SIF DMA transfer takes it. */
#define DTX_DMA_ADDR(p) ((unsigned int)(p) & 0x0fffffff)

typedef void (*DtxCbf)(void *obj, void *buf, int size);

/* nonzero: DTX_ExecHndl sends to the IOP; ADXT_Init and ADXT_Finish switch it */
extern int dtx_send_sw;

DtxObj *DTX_Open(unsigned int id);
void DTX_Close(DtxObj *dtx);
DtxObj *DTX_Create(unsigned int id, char *eewk, void *iopwk, int wklen);
void DTX_Destroy(DtxObj *dtx);
void DTX_SetRcvCbf(DtxObj *dtx, DtxCbf func, void *obj);
void DTX_SetSndCbf(DtxObj *dtx, DtxCbf func, void *obj);
void DTX_ExecHndl(DtxObj *dtx);
void DTX_Init(void);
void DTX_Finish(void);
/* Calls the IOP procedure fno with nsend words; its nrecv words of answer go to recv, and the first one is returned. */
int DTX_CallUrpc(int fno, int *send, int nsend, int *recv, int nrecv);
void DTX_ExecServer(void);

#ifdef __cplusplus
}
#endif

#endif
