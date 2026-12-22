/* CRI SNDF, inside: the command queue, the messages and the state that src/cri/sndf.c and sndfcmd.c share, and the
 * block the IOP's side reports in. */
#ifndef DW4_CRI_SNDF_H
#define DW4_CRI_SNDF_H

#include "dw4/cri/cri_sndf.h"

struct _sif_client_data;

#define SNDF_QUEUE_LEN 128      /* commands the queue holds */
#define SNDF_MAX_SLOT 24        /* sounds at a time; their ids are 1 to SNDF_MAX_SLOT */
#define SNDF_MAX_TRACK 16       /* sequences at a time, songs and effects */
#define SNDF_MAX_PART 16        /* parts of a channel, MIDI's channels */
#define SNDF_ALL_PORTS 0xFFFF   /* SndfQueueEntry.port of a command that is for no single port */
#define SNDF_NO_TRANSFER 0xFF   /* SndfContext.transferPort of a port that gets no bank */

/* SndfQueueEntry.kind */
enum SndfQueueKind {
    SNDF_QUEUE_FREE = 0,
    SNDF_QUEUE_MSG = 1,         /* value1 is a message */
    SNDF_QUEUE_SEQ = 2,         /* command is a SndfSeqCmd, id the sequence's */
    SNDF_QUEUE_SOUND = 3        /* command is a SndfSoundCmd, id the sound's */
};

/* SndfQueueEntry.command of a sound */
enum SndfSoundCmd {
    SNDF_SOUND_PREPARE = 0xF00,     /* gives it a voice, silent still */
    SNDF_SOUND_PLAY = 0x1000,
    SNDF_SOUND_STOP = 0x1100,       /* it dies away as its tone says */
    SNDF_SOUND_POSITION = 0x1200,
    SNDF_SOUND_PITCH = 0x1800
};

/* The output modes, SndfContext.mode. */
#define SNDF_MODE_MONO 0
#define SNDF_MODE_STEREO 1
#define SNDF_MODE_SURROUND 2

/* A message has the form of a MIDI message: from the top byte down the status, with the part or the like in its low
 * half, what it sets, and the value: 0 to 127, or -64 to 63 around 64. SNDF_SWAP32 puts the status byte first in memory,
 * where sndf_SendMessage looks for it. */
#define SNDF_MSG_STATUS 0x80
#define SNDF_VALUE_BITS 0x7F00
#define SNDF_VALUE(value) (((value) & 0x7F) << 8)
#define SNDF_SIGNED_VALUE(value) ((((value) + 64) & 0x7F) << 8)
/* A pitch in cents as whole semitones and 64ths of one, both around 64. */
#define SNDF_SEMITONES(cents) ((cents) / 100 + 64)
#define SNDF_SEMITONE_REST(cents) (((cents) % 100 << 6) / 100 + 64)
/* matching construct: the same for SNDF_SendCtrlChange, with a multiplication instead of the shift */
#define SNDF_SEMITONE_REST_MUL(cents) (((cents) % 100) * 64 / 100 + 64)

typedef struct SndfQueueEntry {
    unsigned short kind;    /* SndfQueueKind */
    unsigned short port;
    int command;
    int id;
    int value1;
    int value2;
} SndfQueueEntry;

typedef struct SndfSlot {
    unsigned char used;
    unsigned char playing;  /* 0: prepared, 1: plays, 2: stopped and dying away */
    signed char result;     /* of the last command for this sound: 0, or below 0 when it failed */
    char rsv3;
} SndfSlot;

/* SndfContext.transferMode: who moves a bank; nothing here chooses SNDF_TRANSFER_BY_FUNC. */
enum SndfTransferBy {
    SNDF_TRANSFER_BY_SNDF = 0,  /* sndf_ExecTransfer */
    SNDF_TRANSFER_BY_FUNC = 1,  /* SndfContext.transferFunc */
    SNDF_TRANSFER_BY_MASK = 3   /* the bits that say so */
};

/* SndfTransfer.state */
enum SndfTransferStep {
    SNDF_STEP_SEND = 1,     /* blocks of the wave data are still to go */
    SNDF_STEP_CLOSE = 2     /* the last one is on its way */
};

/* A bank on its way to the sound memory, through a buffer on the IOP. */
typedef struct SndfTransfer {
    char rsv0[2];
    unsigned char state;    /* SndfTransferStep */
    char rsv3[5];
    unsigned int bufferSize;
    char rsv12[4];
    void *iopBuffer;
    char rsv20[4];
    int spuAddr;            /* where the next block goes */
    char rsv28[4];
    unsigned int remaining;
    char rsv36[12];
    char *data;             /* the next block */
} SndfTransfer;

/* The head of a sound bank: its tables, headerSize bytes from the start, go to the IOP, its wave data to the SPU2. */
typedef struct SndfBank {
    char rsv0[12];
    int size;
    unsigned int headerSize;
    char rsv20[4];
    unsigned int waveSize;
    int waveOffset;
} SndfBank;

/* The EE side of SNDF: the command queue the server call sends each frame, the sound slots, and the
 * per-port state of the bank uploads. */
typedef struct SndfContext {
    char rsv0[128];
    unsigned char portOpen[SNDF_MAX_PORT];
    int iopBase;                        /* IOP address of the first port's table area, from command 0x100 */
    SndfQueueEntry ring[SNDF_QUEUE_LEN];
    unsigned char count;
    unsigned char writeIndex;
    unsigned char readIndex;
    signed char sending;                /* a call is entering a command */
    unsigned char sizesSet;
    char rsv2729[3];
    int mode;
    int reserved;
    int transIdle;                      /* the SPU voice transfer status: 1 when the last block has arrived */
    int statusResult;
    SndfSlot slots[SNDF_MAX_SLOT];
    int transferState[SNDF_MAX_PORT];   /* SndfTransferStatus */
    int transferMode[SNDF_MAX_PORT];    /* SndfTransferBy */
    int transferResult[SNDF_MAX_PORT];
    int transferPort[SNDF_MAX_PORT];
    SndfTransfer transfers[SNDF_MAX_PORT];
    int (*transferFunc)(int channel);
    void (*eventFunc)(int channel, int event);
    SndfTables tables;
} SndfContext;

/* The IOP's answer to SNDF_ExecServer's call. */
typedef struct SndfReply {
    int refused;    /* 1: the commands before were still waiting, so these are lost */
    int channel;    /* the event's */
    int event;      /* 0: none */
    int rsv12;
} SndfReply;

typedef struct SndfOutbox {
    SndfQueueEntry ring[SNDF_QUEUE_LEN];
    unsigned int count;
    char rsv2564[60];
} SndfOutbox;

/* The values of a channel that SndfStatus.ports holds, by their place in its row; the first nine bytes are the IOP's own. */
enum SndfPortValue {
    SNDF_PORT_FADE_VOLUME = 9,          /* moved by SNDF_MSG_FADE_IN and SNDF_MSG_FADE_OUT */
    SNDF_PORT_VOLUME = 10,              /* SNDF_MSG_VOLUME */
    SNDF_PORT_TONE_VOLUME = 11,         /* SNDF_MSG_TONE_VOLUME */
    SNDF_PORT_VOLUME_OFFSET = 12,       /* around 64 */
    SNDF_PORT_TONE_VOLUME_OFFSET = 13,
    SNDF_PORT_SOUND_VOLUME = 14,        /* SNDF_MSG_SOUND_VOLUME */
    SNDF_PORT_SIZE = 16
};

/* The mixers that play a part of a channel: up to four at once, as numbers in SndfStatus.mixers, 0xFF for none. */
typedef struct SndfPart {
    unsigned char mixer[4];
} SndfPart;

typedef struct SndfMixer {
    unsigned char volume;
    unsigned char pan;
    char rsv2[2];
} SndfMixer;

/* SndfTrack.flags */
#define SNDF_TRACK_USED 0x80
#define SNDF_TRACK_PAUSED 1

/* A sequence that runs. The IOP's own row begins at `flags`; the 12 bytes before it belong to the row before, or to the
 * last three mixers. */
typedef struct SndfTrack {
    char rsv0[12];
    unsigned char flags;
    char rsv13;
    unsigned char channel;  /* whose bank it plays */
    char rsv15[25];
} SndfTrack;

/* A sequence of SNDF_SeqCommand, by its id. */
typedef struct SndfSeq {
    unsigned char rsv0;
    unsigned char state;    /* SNDF_SEQ_VOICES and SNDF_SEQ_NOTES */
    unsigned char rsv2[2];
} SndfSeq;

/* The status block the IOP side writes into EE memory each pass. */
typedef struct SndfStatus {
    unsigned char msgQueued;  /* messages from the EE still waiting on the IOP */
    unsigned char slotsRead;
    unsigned short fadeInChannel;  /* the channel SNDF_MSG_FADE_IN was last sent to */
    int procTime;             /* microseconds the IOP server's last pass took */
    unsigned char outputMode;
    unsigned char iopMsgQueued;  /* messages the IOP side queued itself */
    char rsv10[2];
    unsigned char ports[SNDF_MAX_PORT][SNDF_PORT_SIZE];  /* SndfPortValue */
    SndfPart parts[SNDF_MAX_PORT][SNDF_MAX_PART];
    SndfMixer mixers[61];     /* of 64 */
    SndfTrack tracks[SNDF_MAX_TRACK];
    char rsv3456[12];
    SndfSlot slots[SNDF_MAX_SLOT];
    SndfSeq seqs[256];
    unsigned char voiceCount[SNDF_MAX_PORT];
    char rsv4620[52];
} SndfStatus;

extern SndfContext *sndf_ctx;
extern int sndf_pan_remap[180];  /* the place to use for each place, one every two degrees, in surround */

unsigned int sceSifQueryMaxFreeMemSize(void);
int sndf_CallRpc(int cmd, int *args, int narg, int rsize);
void sndf_InitContext(void);
int sndf_GetPortArea(unsigned int channel, int *tblAddr, int *spuAddr);
int sndf_PushCommand(unsigned short kind, unsigned short port, int command, int id, int value1, int value2);
void sndf_ExecTransfer(unsigned int channel);
int sndf_SendMessage(unsigned int message);
void sndf_SvrCallback(void *reply);

#define SNDF_SWAP32(x) \
    ((((x) & 0xFF) << 24) | (((x) & 0xFF00) << 8) | (((x) & 0xFF0000) >> 8) | (((x) & 0xFF000000) >> 24))

#endif
