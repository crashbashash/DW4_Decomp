/* CRI SNDF: the EE side of the driver for sound banks, sequences and sound effects. The work is done on the IOP by
 * SNDFI.IRX: commands that need an answer are remote calls (sndf_CallRpc); messages, sequence and sound commands wait
 * in a queue that SNDF_ExecServer sends once a frame. */
#include "dw4/cri/sndf.h"
#include <string.h>
#include "dw4/sony/sif.h"
#include "dw4/sony/sifdev.h"
#include "dw4/sony/libkernl.h"
#include "dw4/sony/libsdr.h"

/* sdrdrv's remote calls (Sony sdrcmd.h) */
#define rSdVoiceTrans 0x80D0
#define rSdVoiceTransStatus 0x80F0

/* The RPC server ids of SNDFI.IRX: 'SNDF' takes the commands, 'SFSV' the per-frame server call. */
#define SNDF_RPC_CMD_ID 0x534E4446
#define SNDF_RPC_SVR_ID 0x53465356

/* The commands of the first; those with a port carry it in their low byte. */
enum SndfRpc {
    SNDF_RPC_START = 0x100,
    SNDF_RPC_STOP = 0x200,
    SNDF_RPC_SET_PORT_SIZES = 0x300,
    SNDF_RPC_FREE_PORT = 0x700,
    SNDF_RPC_LOAD_IOP_BANK = 0x800,
    SNDF_RPC_OPEN_PORT = 0xA00,
    SNDF_RPC_GET_EVENT = 0xE00,
    SNDF_RPC_INIT = 0x1300,
    SNDF_RPC_SET_STATUS_BLOCK = 0x1600,
    SNDF_RPC_SET_CALLBACK = 0x1700,
    SNDF_RPC_EXEC_SERVER = 0x8000,  /* the only one of the second */
    SNDF_RPC_CLEAR_QUEUE = 0xF900,
    SNDF_RPC_GET_ERROR = 0xFB00,
    SNDF_RPC_GET_EFFECT = 0xFC00,
    SNDF_RPC_GET_VOICE_COUNT = 0xFD00,
    SNDF_RPC_GET_PORT_SIZES = 0xFE00
};

#define SNDF_BIND_WAIT 10000            /* turns between two tries to bind a server */
#define SNDF_SPU_BANK_ADDR 0x20000      /* the first port's place in the sound memory */
#define SNDF_MIN_BUF_SIZE 0x8000        /* the IOP buffer of an upload: as much as is free, within these */
#define SNDF_MAX_BUF_SIZE 0x100000
#define SNDF_WHOLE_DMA_BLOCKS(size) (((size) >> 6) << 6)    /* rounded down to 64 bytes */
#define SNDF_SEQ_ADDR_FLAG 0x80000000   /* marks the address of sequence data */

static int sndf_rpc_busy = 0;
static int sndf_initialized = 0;
static int sndf_started = 0;
static char *const volatile sndf_version = "\nSNDF Ver.2.09c Build:Oct  4 2004 20:48:06\n";
static int sndf_dma_channel = 0;
SndfContext *sndf_ctx = 0;
int sndf_pan_remap[180] = {
    158, 159, 160, 161, 162, 163, 164, 165, 166, 167, 168, 169, 170, 171, 172,
    173, 174, 175, 176, 177, 178, 179, 0, 1, 3, 5, 7, 9, 11, 13,
    15, 17, 19, 21, 23, 25, 27, 29, 31, 33, 35, 37, 39, 41, 43,
    45, 47, 49, 51, 53, 55, 57, 59, 61, 63, 65, 67, 69, 71, 73,
    75, 77, 79, 81, 83, 85, 87, 89, 90, 91, 92, 93, 94, 95, 96,
    97, 98, 99, 100, 101, 102, 103, 104, 105, 106, 107, 108, 109, 110, 111,
    112, 113, 114, 114, 115, 115, 116, 116, 117, 117, 118, 118, 119, 119, 120,
    120, 121, 121, 122, 122, 123, 123, 124, 124, 125, 125, 126, 126, 127, 127,
    128, 128, 129, 129, 130, 130, 131, 131, 132, 132, 133, 133, 134, 134, 135,
    135, 135, 136, 136, 137, 137, 138, 138, 139, 139, 140, 140, 141, 141, 142,
    142, 143, 143, 144, 144, 145, 145, 146, 146, 147, 147, 148, 148, 149, 149,
    150, 150, 151, 151, 152, 152, 153, 153, 154, 154, 155, 155, 156, 156, 157
};

static int sndf_rpc_buf[64] __attribute__((aligned(64)));
static SndfOutbox sndf_svr_sendbuf __attribute__((aligned(64)));
static SndfReply sndf_svr_recvbuf __attribute__((aligned(64)));
static struct _sif_client_data sndf_cmd_client;  /* the IOP's SNDF command server */
static struct _sif_client_data sndf_svr_client;  /* the IOP's SFSV server */
static int sndf_rpc_init_flag;  /* nothing reads it */
static SndfStatus sndf_status __attribute__((aligned(64)));
static SndfContext sndf_context;

int SNDF_Init(SndfInitParam *prm)
{
    int wait;
    int result;
    int arg[4];

    sndf_rpc_init_flag = 1;
    sndf_version;  /* read so that it is linked */
    sceSifInitRpc(0);
    while (1) {
        if (sceSifBindRpc(&sndf_cmd_client, SNDF_RPC_CMD_ID, 0) < 0) {
            while (1) {
            }
        }
        wait = SNDF_BIND_WAIT;
        while (wait--) {
        }
        if (sndf_cmd_client.serve != 0) {
            break;
        }
    }
    while (1) {
        if (sceSifBindRpc(&sndf_svr_client, SNDF_RPC_SVR_ID, 0) < 0) {
            while (1) {
            }
        }
        wait = SNDF_BIND_WAIT;
        while (wait--) {
        }
        if (sndf_svr_client.serve != 0)
            break;  /* matching construct: no braces; natural: 42 words differ */
    }
    arg[0] = prm->iopWorkSize;
    arg[1] = (int)prm->iopWork;
    arg[2] = prm->initSound;
    arg[3] = prm->dmaChannel;
    sndf_dma_channel = prm->dmaChannel;
    result = sndf_CallRpc(SNDF_RPC_INIT, arg, 4, sizeof(int));
    if (result == 0) {
        sndf_initialized = 1;
    }
    return result;
}

int SNDF_Finish(void)
{
    int result = -1;

    if (sndf_initialized != 0) {
        sndf_initialized = 0;
        result = 0;
    }
    return result;
}

int SNDF_Start(void)
{
    int result = -1;
    int req[1];

    if (sndf_initialized != 0) {
        sndf_ctx = &sndf_context;
        sndf_CallRpc(SNDF_RPC_START, 0, 0, 2 * sizeof(int));
        result = sndf_rpc_buf[0];
        sndf_ctx->iopBase = sndf_rpc_buf[1];
        memset(&sndf_status, 0, sizeof(sndf_status));
        memset(&sndf_svr_sendbuf, 0, sizeof(sndf_svr_sendbuf));
        if (result == 0) {
            req[0] = (int)&sndf_status;
            sndf_ctx->statusResult = sndf_CallRpc(SNDF_RPC_SET_STATUS_BLOCK, req, 1, sizeof(int));
        }
        sndf_InitContext();
        if (result == 0) {
            sndf_started = 1;
        }
    }
    return result;
}

void sndf_InitContext(void)
{
    unsigned int i;

    sndf_ctx->count = 0;
    sndf_ctx->writeIndex = 0;
    sndf_ctx->readIndex = 0;
    sndf_ctx->sending = 0;
    sndf_ctx->sizesSet = 0;
    sndf_ctx->mode = SNDF_MODE_STEREO;
    sndf_ctx->reserved = 0;
    sndf_ctx->transferFunc = 0;
    sndf_ctx->eventFunc = 0;
    sndf_ctx->transIdle = 1;
    for (i = 0; i < SNDF_MAX_PORT; i++) {
        sndf_ctx->portOpen[i] = 0;
        sndf_ctx->transferState[i] = SNDF_TRANSFER_NONE;
        sndf_ctx->transferMode[i] = SNDF_TRANSFER_BY_SNDF;
        sndf_ctx->transferResult[i] = 0;
        sndf_ctx->transferPort[i] = SNDF_NO_TRANSFER;
    }
    for (i = 0; i < SNDF_QUEUE_LEN; i++) {
        sndf_ctx->ring[i].kind = SNDF_QUEUE_FREE;
    }
}

int SNDF_Stop(void)
{
    int reply;
    int result = -1;

    if (sndf_started != 0) {
        reply = sndf_CallRpc(SNDF_RPC_STOP, 0, 0, sizeof(int));
        sndf_started = 0;
        result = reply;
    }
    return result;
}

int SNDF_SetPortSizes(SndfTables *tables)
{
    SndfTables request;
    int result;
    int i;

    sndf_ctx->sizesSet = 1;
    for (i = 0; i < SNDF_MAX_PORT; i++) {
        request.tblSize[i] = tables->tblSize[i];
        request.pcmSize[i] = tables->pcmSize[i];
    }
    result = sndf_CallRpc(SNDF_RPC_SET_PORT_SIZES, (int *)&request, sizeof(request) / sizeof(int), sizeof(int));
    if (result == 0) {
        for (i = 0; i < SNDF_MAX_PORT; i++) {
            sndf_ctx->tables.tblSize[i] = tables->tblSize[i];
            sndf_ctx->tables.pcmSize[i] = tables->pcmSize[i];
        }
    }
    return result;
}

/* Loads a bank and waits for it. */
int SNDF_LoadBank(unsigned int channel, SndfBank *bank)
{
    int status;

    if (sndf_ctx->transIdle == 0) {
        return SNDF_ERR_BUSY;
    }
    SNDF_StartTransfer(channel, bank);
    do {
        sndf_ExecTransfer(channel);
        status = SNDF_GetTransferStatus(channel);
    } while (status == SNDF_TRANSFER_BUSY);
    if (status == SNDF_TRANSFER_END) {
        status = 0;
    }
    return status;
}

/* Sends a bank's tables to the IOP and sets its wave data up for sndf_ExecTransfer to send, block by block. */
int SNDF_StartTransfer(unsigned int channel, SndfBank *bank)
{
    sceSifDmaData dma;
    int tblAddr;
    int result;
    unsigned int dmaid;
    unsigned int nfree;
    unsigned int waveSize;

    if (bank == 0) {
        return SNDF_ERR_PRM;
    }
    if (sndf_ctx->transferPort[channel] != SNDF_NO_TRANSFER) {
        return SNDF_ERR_LOADING;
    }
    SyncDCache(bank, (char *)bank + bank->size - 1);
    if (channel >= SNDF_MAX_PORT) {
        return SNDF_ERR_CHANNEL;
    }
    if (sndf_ctx->sizesSet == 0) {
        return SNDF_ERR_NO_SIZES;
    }
    result = sndf_GetPortArea(channel, &tblAddr, &sndf_ctx->transfers[channel].spuAddr);
    if (result < 0) {
        return result;
    }
    if (sndf_ctx->tables.tblSize[channel] < bank->headerSize) {
        return SNDF_ERR_SIZE;
    }
    if (sndf_ctx->tables.pcmSize[channel] < bank->waveSize) {
        return SNDF_ERR_SIZE;
    }
    dma.data = (unsigned int)bank;
    dma.addr = tblAddr;
    dma.size = bank->headerSize;
    dma.mode = 0;
    dmaid = sceSifSetDma(&dma, 1);
    while (sceSifDmaStat(dmaid) >= 0) {
    }
    sndf_ctx->transfers[channel].bufferSize = SNDF_MIN_BUF_SIZE;
    nfree = sceSifQueryMaxFreeMemSize();
    if (nfree != -1) {
        if (sndf_ctx->transfers[channel].bufferSize < SNDF_WHOLE_DMA_BLOCKS(nfree)) {
            sndf_ctx->transfers[channel].bufferSize = SNDF_WHOLE_DMA_BLOCKS(nfree);
        }
    }
    if (sndf_ctx->transfers[channel].bufferSize > SNDF_MAX_BUF_SIZE - 1) {
        sndf_ctx->transfers[channel].bufferSize = SNDF_MAX_BUF_SIZE;
    }
    sndf_ctx->transfers[channel].iopBuffer = sceSifAllocIopHeap(sndf_ctx->transfers[channel].bufferSize);
    if (sndf_ctx->transfers[channel].iopBuffer == 0) {
        return SNDF_ERR_IOP_MEMORY;
    }
    sndf_ctx->transferState[channel] = SNDF_TRANSFER_BUSY;
    sndf_ctx->transferMode[channel] = SNDF_TRANSFER_BY_SNDF;
    sndf_ctx->transferPort[channel] = channel & 0xFF;
    waveSize = bank->waveSize;
    sndf_ctx->transfers[channel].data = (char *)bank + bank->waveOffset;
    sndf_ctx->transfers[channel].remaining = waveSize;
    if (waveSize < sndf_ctx->transfers[channel].bufferSize) {
        sndf_ctx->transfers[channel].bufferSize = waveSize;
    }
    sndf_ctx->transfers[channel].state = SNDF_STEP_SEND;
    return result;
}

/* Loads a bank that lies in IOP memory. */
int SNDF_LoadIopBank(unsigned int channel, int iopAddr)
{
    int request[1];
    int result;

    if (channel >= SNDF_MAX_PORT) {
        return SNDF_ERR_CHANNEL;
    }
    request[0] = iopAddr;
    result = sndf_CallRpc(channel | SNDF_RPC_LOAD_IOP_BANK, request, 1, sizeof(int));
    if (result == 0) {
        sndf_ctx->portOpen[channel] = 1;
    }
    return result;
}

int SNDF_OpenPort(unsigned int channel)
{
    int result;

    if (channel >= SNDF_MAX_PORT) {
        return SNDF_ERR_CHANNEL;
    }
    result = sndf_CallRpc(channel | SNDF_RPC_OPEN_PORT, 0, 0, sizeof(int));
    if (result == 0) {
        sndf_ctx->portOpen[channel] = 1;
    }
    return result;
}

int SNDF_FreePort(unsigned int channel)
{
    int result;

    if (channel >= SNDF_MAX_PORT) {
        return SNDF_ERR_CHANNEL;
    }
    result = sndf_CallRpc(channel | SNDF_RPC_FREE_PORT, 0, 0, sizeof(int));
    if (result == 0) {
        sndf_ctx->portOpen[channel] = 0;
    }
    return result;
}

/* Where a closed port's bank goes: the ports lie one after the other. */
int sndf_GetPortArea(unsigned int channel, int *tblAddr, int *spuAddr)
{
    int result = 0;
    int tblOffset = 0;
    int pcmOffset = 0;
    unsigned int i;

    if (channel >= SNDF_MAX_PORT) {
        return SNDF_ERR_CHANNEL;
    }
    if (sndf_ctx->tables.tblSize[channel] != 0 && sndf_ctx->tables.pcmSize[channel] != 0) {
        if (sndf_ctx->portOpen[channel] == 0) {
            for (i = 0; i < channel; i++) {
                tblOffset += sndf_ctx->tables.tblSize[i];
                pcmOffset += sndf_ctx->tables.pcmSize[i];
            }
            *tblAddr = sndf_ctx->iopBase + tblOffset;
            *spuAddr = pcmOffset + SNDF_SPU_BANK_ADDR;
        } else {
            result = SNDF_ERR_PORT_OPEN;
        }
    } else {
        result = SNDF_ERR_NO_AREA;
    }
    return result;
}

/* Stops everything that sounds, or all of one sort, on every channel. */
int SNDF_SendSysMessage(unsigned int message)
{
    switch (message) {
    case SNDF_MSG_STOP_ALL:
    case SNDF_MSG_STOP_SONGS:
    case SNDF_MSG_STOP_EFFECTS:
    case SNDF_MSG_STOP_CURVES:
        break;
    default:
        return SNDF_ERR_MSG;
    }
    return sndf_SendMessage(SNDF_SWAP32(message));
}

/* The volumes of a channel's song, by the message that sets them; for the fades, how far the fade has come. A channel
 * whose fade in has not begun should give 0, but the IOP reports the channel's number and this looks for its bit. */
int SNDF_GetControl(unsigned int channel, int kind)
{
    if (channel >= SNDF_MAX_PORT) {
        return SNDF_ERR_PRM;
    }
    switch (kind) {
    case SNDF_MSG_VOLUME:
        return sndf_status.ports[channel][SNDF_PORT_VOLUME];
    case SNDF_MSG_TONE_VOLUME:
        return sndf_status.ports[channel][SNDF_PORT_TONE_VOLUME];
    case SNDF_MSG_FADE_IN:
        if ((sndf_status.fadeInChannel >> channel) & 1) {
            return 0;
        }
        /* fall through */
    case SNDF_MSG_FADE_OUT:
        return sndf_status.ports[channel][SNDF_PORT_FADE_VOLUME];
    case SNDF_GET_VOICE_COUNT:
        return sndf_status.voiceCount[channel];
    }
    return SNDF_ERR_PRM;
}

/* The volume or the pan (-64 to 63) of a part of a channel, from the first of its mixers. */
int SNDF_GetCtrlChange(unsigned int channel, int part, int kind)
{
    if (channel >= SNDF_MAX_PORT) {
        return SNDF_ERR_PRM;
    }
    switch (kind) {
    case SNDF_MSG_PART_VOLUME_NEXT:
        return sndf_status.mixers[sndf_status.parts[channel][part].mixer[0]].volume;
    case SNDF_MSG_PART_PAN_NEXT:
        return sndf_status.mixers[sndf_status.parts[channel][part].mixer[0]].pan - 64;
    }
    return SNDF_ERR_PRM;
}

/* 0: no sequence plays from the channel's bank, 256: one does, 257: the first one found is paused. */
int SNDF_GetPlayStatus(unsigned int channel)
{
    int result = 0;
    int i;
    SndfStatus *status;
    SndfTrack *tracks;

    if (channel >= SNDF_MAX_PORT) {
        return SNDF_ERR_CHANNEL;
    }
    status = &sndf_status;
    tracks = status->tracks;
    for (i = 0; i < SNDF_MAX_TRACK; i++) {
        if ((tracks[i].flags & SNDF_TRACK_USED) && tracks[i].channel == (unsigned char)channel) {
            result = 256;
            if (tracks[i].flags & SNDF_TRACK_PAUSED) {
                result = 257;
            }
            break;
        }
    }
    return result;
}

int SNDF_GetEvent(void)
{
    return sndf_CallRpc(SNDF_RPC_GET_EVENT, 0, 0, sizeof(int));
}

/* The message of the last sound that could not be prepared because its pitch is out of range. */
int SNDF_GetErrorMessage(void)
{
    return sndf_CallRpc(SNDF_RPC_GET_ERROR, 0, 0, sizeof(int));
}

int SNDF_GetProcTime(void)
{
    return sndf_status.procTime;
}

/* The ports' sizes as the IOP has them. A bug of the original: only the first of the two lists is fetched, so pcmSize gets
 * what was in the buffer before. */
void SNDF_GetPortSizes(int *tblSize, int *pcmSize)
{
    int i;

    sndf_CallRpc(SNDF_RPC_GET_PORT_SIZES, 0, 0, SNDF_MAX_PORT * sizeof(int));
    for (i = 0; i < SNDF_MAX_PORT; i++) {
        *tblSize++ = sndf_rpc_buf[i];
        *pcmSize++ = sndf_rpc_buf[i + SNDF_MAX_PORT];
    }
}

/* The reverb in use, as SNDF_SetMasterParam chose it. */
void SNDF_GetEffect(unsigned char *bank, unsigned char *preset)
{
    sndf_CallRpc(SNDF_RPC_GET_EFFECT, 0, 0, 2 * sizeof(int));
    *bank = sndf_rpc_buf[0];
    *preset = sndf_rpc_buf[1];
}

/* How many voices of each of the SPU2's two cores play notes of sequences (`songs`) and other sounds. */
void SNDF_GetVoiceCount(int *songs0, int *others0, int *songs1, int *others1)
{
    sndf_CallRpc(SNDF_RPC_GET_VOICE_COUNT, 0, 0, 4 * sizeof(int));
    *songs0 = sndf_rpc_buf[0];
    *others0 = sndf_rpc_buf[1];
    *songs1 = sndf_rpc_buf[2];
    *others1 = sndf_rpc_buf[3];
}

void SNDF_GetQueueCount(int *eeQueued, int *iopQueued)
{
    *eeQueued = sndf_status.msgQueued;
    *iopQueued = sndf_status.iopMsgQueued;
}

void SNDF_ClearQueue(void)
{
    sndf_CallRpc(SNDF_RPC_CLEAR_QUEUE, 0, 0, sizeof(int));
}

void SNDF_SetCallback(void (*func)(int channel, int event))
{
    sndf_ctx->eventFunc = func;
    sndf_CallRpc(SNDF_RPC_SET_CALLBACK, 0, 0, sizeof(int));
}

int SNDF_GetOutputMode(void)
{
    return sndf_status.outputMode;
}

/* 1: plays, 0: prepared, -1: over, -2: no such id. */
int SNDF_GetSoundStatus(int id)
{
    int result = 0;
    int slot = id - 1;

    if ((unsigned int)slot < SNDF_MAX_SLOT) {
        if (sndf_ctx->slots[slot].used == 1) {
            if (sndf_ctx->slots[slot].playing != 0) {
                result = 1;
            }
        } else {
            result = -1;
        }
    } else {
        result = SNDF_ERR_SOUND;
    }
    return result;
}

/* Runs a command on the IOP; the answer, rsize bytes, stays in sndf_rpc_buf, and its first word is returned. */
int sndf_CallRpc(int cmd, int *args, int narg, int rsize)
{
    int i;

    if (sndf_rpc_busy == 0) {
        sndf_rpc_busy = 1;
        for (i = 0; i < narg; i++) {
            sndf_rpc_buf[i] = *args++;
        }
        sceSifCallRpc(&sndf_cmd_client, cmd, 0, sndf_rpc_buf, narg * 4, sndf_rpc_buf, rsize, 0, 0);
        sndf_rpc_busy = 0;
        return sndf_rpc_buf[0];
    }
    return SNDF_ERR_RPC_BUSY;
}

/* Puts a command into the queue that SNDF_ExecServer sends to the IOP. It is refused when the queue is full: then the count is
 * SNDF_QUEUE_LEN, 128, which as a signed char is below 0, or the entry to write is not free yet. A message (SNDF_QUEUE_MSG) is in value1. */
int sndf_PushCommand(unsigned short kind, unsigned short port, int command, int id, int value1, int value2)
{
    SndfContext *ctx = sndf_ctx;
    int result = 0;

    if ((signed char)ctx->count >= 0 && ctx->ring[ctx->writeIndex].kind == SNDF_QUEUE_FREE) {
        ctx->ring[ctx->writeIndex].kind = kind;
        ctx->ring[ctx->writeIndex].port = port;
        ctx->ring[ctx->writeIndex].command = command;
        ctx->ring[ctx->writeIndex].id = id;
        ctx->ring[ctx->writeIndex].value1 = value1;
        ctx->ring[ctx->writeIndex].value2 = value2;
        ctx->writeIndex = (ctx->writeIndex + 1) % SNDF_QUEUE_LEN;
        sndf_ctx->count++;
    } else {
        result = SNDF_ERR_REFUSED;
    }
    return result;
}

/* Queues a command for a sequence; SNDF_SEQ_GETSTATUS is answered at once from the status block. */
int SNDF_SeqCommand(unsigned int cmd, unsigned char id, int value)
{
    SndfContext *ctx = sndf_ctx;
    int result = 0;

    if (ctx->sending != 0) {
        return SNDF_ERR_BUSY;
    }
    ctx->sending = -1;
    if (id != 0) {
        if (cmd == SNDF_SEQ_GETSTATUS) {
            result = sndf_status.seqs[id].state;
        } else {
            switch (cmd) {
            case SNDF_SEQ_SET:
                result = sndf_PushCommand(SNDF_QUEUE_SEQ, SNDF_ALL_PORTS, SNDF_SEQ_SET, id,
                                          value | SNDF_SEQ_ADDR_FLAG, 0);
                break;
            case SNDF_SEQ_PLAY:
            case SNDF_SEQ_STOP:
            case SNDF_SEQ_VOLUME:
            case SNDF_SEQ_PAN:
            case SNDF_SEQ_OWN_PAN:
                result = sndf_PushCommand(SNDF_QUEUE_SEQ, SNDF_ALL_PORTS, cmd, id, value, 0);
                break;
            case SNDF_SEQ_PITCH:
                result = sndf_PushCommand(SNDF_QUEUE_SEQ, SNDF_ALL_PORTS, SNDF_SEQ_PITCH, id, SNDF_SEMITONES(value),
                                          SNDF_SEMITONE_REST(value));
                break;
            }
        }
    } else {
        result = SNDF_ERR_SEQ;
    }
    sndf_ctx->sending = 0;
    return result;
}

int SNDF_GetTransferStatus(unsigned int channel)
{
    int result = 0;
    int error;

    if (channel >= SNDF_MAX_PORT) {
        return SNDF_ERR_CHANNEL;
    }
    error = sndf_ctx->transferResult[channel];
    if (error != 0) {
        sndf_ctx->transferResult[channel] = 0;
        result = (error != SNDF_ERR_RPC_BUSY) ? error : SNDF_TRANSFER_RETRY;
    } else if (sndf_ctx->transferState[channel] == SNDF_TRANSFER_BUSY) {
        result = SNDF_TRANSFER_BUSY;
    } else if (sndf_ctx->transferState[channel] == SNDF_TRANSFER_END) {
        sndf_ctx->transferState[channel] = SNDF_TRANSFER_NONE;
        result = SNDF_TRANSFER_END;
    }
    return result;
}

/* Runs in an interrupt when the IOP has answered SNDF_ExecServer's call. Hands on the event the IOP reports, which a
 * sequence can raise, and marks the send buffer as free again. */
void sndf_SvrCallback(void *reply)
{
    SndfReply copy;
    int *src = (int *)reply;
    int *dst = (int *)&copy;
    int i;

    for (i = 0; i < 4; i++) {
        *dst++ = *src++;
    }
    if (sndf_ctx->eventFunc != 0 && copy.event != 0) {
        sndf_ctx->eventFunc(copy.channel, copy.event);
    }
    sndf_svr_sendbuf.count = 0;
    __asm__ ("sync");
    __asm__ ("ei");
}

/* Moves the next block of a channel's pending upload to its IOP buffer and on to SPU memory,
 * then frees the buffer once the whole bank has gone. */
void sndf_ExecTransfer(unsigned int channel)
{
    sceSifDmaData dma;
    unsigned int dmaid;

    if (sndf_ctx->transferState[channel] == SNDF_TRANSFER_BUSY && sndf_ctx->transferMode[channel] == SNDF_TRANSFER_BY_SNDF
        && (sndf_ctx->transIdle = sceSdRemote(1, rSdVoiceTransStatus, sndf_dma_channel, 0)) == 1) {
        if (sndf_ctx->transfers[channel].state == SNDF_STEP_SEND) {
            if (sndf_ctx->transfers[channel].remaining < sndf_ctx->transfers[channel].bufferSize) {
                sndf_ctx->transfers[channel].bufferSize = sndf_ctx->transfers[channel].remaining;
            }
            dma.data = (unsigned int)sndf_ctx->transfers[channel].data;
            dma.addr = (unsigned int)sndf_ctx->transfers[channel].iopBuffer;
            dma.size = sndf_ctx->transfers[channel].bufferSize;
            dma.mode = 0;
            dmaid = sceSifSetDma(&dma, 1);
            while (sceSifDmaStat(dmaid) >= 0) {
            }
            sceSdRemote(1, rSdVoiceTrans, sndf_dma_channel, 0, sndf_ctx->transfers[channel].iopBuffer,
                        sndf_ctx->transfers[channel].spuAddr, sndf_ctx->transfers[channel].bufferSize);
            sndf_ctx->transfers[channel].spuAddr += sndf_ctx->transfers[channel].bufferSize;
            sndf_ctx->transfers[channel].data += sndf_ctx->transfers[channel].bufferSize;
            sndf_ctx->transfers[channel].remaining -= sndf_ctx->transfers[channel].bufferSize;
            if (sndf_ctx->transfers[channel].remaining == 0) {
                sndf_ctx->transfers[channel].state = SNDF_STEP_CLOSE;
            }
        } else if (sndf_ctx->transfers[channel].state == SNDF_STEP_CLOSE) {
            sceSifFreeIopHeap(sndf_ctx->transfers[channel].iopBuffer);
            sndf_ctx->transferResult[channel] = SNDF_OpenPort(channel);
            sndf_ctx->transferState[channel] = SNDF_TRANSFER_END;
            sndf_ctx->transferPort[channel] = SNDF_NO_TRANSFER;
        }
    }
}

/* Once a frame: sends what is queued, unless the last call still runs, and moves the banks on. */
void SNDF_ExecServer(void)
{
    unsigned int i;
    SndfContext *ctx;

    /* The IOP writes sndf_status and clears slotsRead with it, so that the slots are taken over once. */
    InvalidDCache(&sndf_status, (char *)&sndf_status + sizeof(sndf_status) - 1);
    if (sndf_status.slotsRead == 0) {
        memcpy(sndf_ctx->slots, sndf_status.slots, sizeof(sndf_status.slots));
        sndf_status.slotsRead = 1;
    }
    /* Move the queue into the send buffer, which is empty once the last call has been answered. */
    if (sndf_ctx->count != 0 && sndf_svr_sendbuf.count == 0) {
        do {
            ctx = sndf_ctx;
            sndf_svr_sendbuf.ring[sndf_svr_sendbuf.count].kind = ctx->ring[ctx->readIndex].kind;
            sndf_svr_sendbuf.ring[sndf_svr_sendbuf.count].port = ctx->ring[ctx->readIndex].port;
            sndf_svr_sendbuf.ring[sndf_svr_sendbuf.count].command = ctx->ring[ctx->readIndex].command;
            sndf_svr_sendbuf.ring[sndf_svr_sendbuf.count].id = ctx->ring[ctx->readIndex].id;
            sndf_svr_sendbuf.ring[sndf_svr_sendbuf.count].value1 = ctx->ring[ctx->readIndex].value1;
            sndf_svr_sendbuf.ring[sndf_svr_sendbuf.count].value2 = ctx->ring[ctx->readIndex].value2;
            /* A bug of the original: with all 128 taken at once it stops before the last one is off the queue, so that one is sent
             * again with the next call. The game would have to start some thirty different sounds between two sends. */
            if (++sndf_svr_sendbuf.count >= SNDF_QUEUE_LEN) {
                break;
            }
            ctx->ring[ctx->readIndex].kind = SNDF_QUEUE_FREE;
            ctx->ring[ctx->readIndex].value1 = 0;
            ctx->readIndex = (ctx->readIndex + 1) % SNDF_QUEUE_LEN;
            sndf_ctx->count--;
        } while (sndf_ctx->count != 0);
    }
    /* The call is made with an empty buffer too; its answer brings the events. */
    if (sceSifCheckStatRpc(&sndf_svr_client.rpcd) == 0) {
        SyncDCache(&sndf_svr_sendbuf, (char *)&sndf_svr_sendbuf + sizeof(sndf_svr_sendbuf) - 1);
        sceSifCallRpc(&sndf_svr_client, SNDF_RPC_EXEC_SERVER, SIF_RPCM_NOWAIT, &sndf_svr_sendbuf,
                      sizeof(sndf_svr_sendbuf), &sndf_svr_recvbuf, sizeof(sndf_svr_recvbuf), sndf_SvrCallback,
                      &sndf_svr_recvbuf);
    }
    if (sndf_ctx->transferFunc != 0) {
        for (i = 0; i < SNDF_MAX_PORT; i++) {
            if ((sndf_ctx->transferMode[i] & SNDF_TRANSFER_BY_MASK) == SNDF_TRANSFER_BY_FUNC && sndf_ctx->transferState[i] == SNDF_TRANSFER_BUSY) {
                sndf_ctx->transferResult[i] = sndf_ctx->transferFunc(i);
            }
        }
    }
    for (i = 0; i < SNDF_MAX_PORT; i++) {
        sndf_ExecTransfer(i);
    }
}
