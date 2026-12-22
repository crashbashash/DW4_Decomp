/* CRI SNDF: the sound-data transfer library's public calls (starting and stopping it, the server the game
 * runs each frame, the per-port bank transfers and the control messages). */
#ifndef DW4_CRI_CRI_SNDF_H
#define DW4_CRI_CRI_SNDF_H

#ifdef __cplusplus
extern "C" {
#endif

#define SNDF_MAX_PORT 32     /* ports, each with one sound bank; a call's channel is the port's number */

/* The commands of SNDF_SeqCommand, for the sequence that plays under an id from 1 to 255. */
enum SndfSeqCmd {
    SNDF_SEQ_SET = 1,       /* value: the sequence data */
    SNDF_SEQ_PLAY = 2,
    SNDF_SEQ_STOP = 3,
    SNDF_SEQ_VOLUME = 4,
    SNDF_SEQ_PAN = 5,       /* value: 0 left, 64 middle, 127 right */
    SNDF_SEQ_OWN_PAN = 6,   /* back to the places its tones have by themselves */
    SNDF_SEQ_GETSTATUS = 7, /* returns the sequence's state, SNDF_SEQ_VOICES and SNDF_SEQ_NOTES */
    SNDF_SEQ_PITCH = 8      /* value: cents */
};

/* The bits of a sequence's state: 0 is silent and over. */
#define SNDF_SEQ_VOICES 1    /* some of its voices still sound */
#define SNDF_SEQ_NOTES 2     /* it still has notes to play */

/* What SNDF_GetTransferStatus says of a bank that SNDF_StartTransfer was given. */
enum SndfTransferStatus {
    SNDF_TRANSFER_NONE = 0,
    SNDF_TRANSFER_BUSY = 1,
    SNDF_TRANSFER_END = 2,
    SNDF_TRANSFER_RETRY = 3     /* its last command to the IOP found another one running */
};

/* What the calls return below 0; the numbers overlap between the groups of calls. */
enum SndfErr {
    SNDF_ERR_CHANNEL = -1,      /* no such channel */
    SNDF_ERR_REFUSED = -1,      /* the queue is full, or the call does not take what it was given */
    SNDF_ERR_NO_AREA = -2,      /* banks: SNDF_SetPortSizes gave the port no room */
    SNDF_ERR_PORT_OPEN = -3,
    SNDF_ERR_NO_SIZES = -4,     /* SNDF_SetPortSizes has not been called */
    SNDF_ERR_SIZE = -6,         /* the bank is larger than its port */
    SNDF_ERR_IOP_MEMORY = -10,
    SNDF_ERR_LOADING = -20,     /* the port still gets a bank */
    SNDF_ERR_MSG = -2,          /* messages: not one this call takes */
    SNDF_ERR_SOUND = -2,        /* sounds: no such sound, or no slot free for one more */
    SNDF_ERR_SEQ = -10,         /* sequences: 0 is no id */
    SNDF_ERR_MSG_BUSY = -3,
    SNDF_ERR_BUSY = -30,        /* another call is entering a command */
    SNDF_ERR_PRM = -128,
    SNDF_ERR_RPC_BUSY = -256    /* another command to the IOP runs */
};

/* The messages, by what SNDFI.IRX does with them. The calls below put the value and the channel in.
 *
 * SNDF_SendSysMessage: what sounds, for every channel. */
#define SNDF_MSG_STOP_ALL 0xA0000100
#define SNDF_MSG_STOP_SONGS 0xA0000200
#define SNDF_MSG_STOP_EFFECTS 0xA0000300        /* the effects that are sequences */
#define SNDF_MSG_STOP_CURVES 0xA0000400         /* the sounds of SNDF_SetCurveSound */

/* SNDF_SendControl: the output, for every channel. */
#define SNDF_MSG_STEREO 0xA0000800
#define SNDF_MSG_MONO 0xA0000900
#define SNDF_MSG_SURROUND 0xA0002900            /* sounds behind the listener get one side's phase turned */
#define SNDF_MSG_MASTER_VOLUME 0xA0010000

/* SNDF_SendControl: the song of a channel. A part of it plays either a program of the bank or, like a drum kit, the
 * bank's tones, one a key; the two have volumes of their own. */
#define SNDF_MSG_PAUSE 0xA0020000               /* no value */
#define SNDF_MSG_RESUME 0xA0030000              /* no value */
#define SNDF_MSG_VOLUME 0xA0040000
#define SNDF_MSG_VOLUME_OFFSET 0xA0050000       /* -64 to 63; twice this is added to the volume */
#define SNDF_MSG_TRANSPOSE 0xA0070000           /* semitones */
#define SNDF_MSG_FADE_IN 0xA0090000             /* for the next song: 0 takes one second, 127 one minute */
#define SNDF_MSG_FADE_OUT 0xA00A0000            /* the same times; the song ends with it */
#define SNDF_MSG_TONE_VOLUME 0xA0100000
#define SNDF_MSG_TONE_VOLUME_OFFSET 0xA0110000
#define SNDF_MSG_SKIP_SILENT 0xA0280000         /* part 1 to 16: a note without volume takes no voice */
#define SNDF_MSG_KEEP_SILENT 0xA0290000         /* it does, which is the rule */

/* SNDF_GetControl only. */
#define SNDF_GET_VOICE_COUNT 0x100

/* SNDF_SendCtrlChange: MIDI's control changes for a part of a channel. The _NEXT ones leave the notes that sound as
 * they are. */
#define SNDF_MSG_PART_VOLUME 0xB0070000
#define SNDF_MSG_PART_PAN 0xB00A0000
#define SNDF_MSG_PART_REVERB 0xB00D0000         /* 0 off, else on */
#define SNDF_MSG_PART_PITCH 0xB0100000          /* cents; goes out as the two below */
#define SNDF_MSG_PART_SEMITONES 0xB0110000
#define SNDF_MSG_PART_FINE_PITCH 0xB0120000
#define SNDF_MSG_PART_VOLUME_NEXT 0xB0270000
#define SNDF_MSG_PART_PAN_NEXT 0xB02A0000
#define SNDF_MSG_PART_REVERB_NEXT 0xB02D0000
#define SNDF_MSG_PART_PITCH_NEXT 0xB0300000     /* cents; goes out as the two below */
#define SNDF_MSG_PART_SEMITONES_NEXT 0xB0310000
#define SNDF_MSG_PART_FINE_PITCH_NEXT 0xB0320000
#define SNDF_MSG_PART_NOTES_OFF 0xB0780000      /* no value */

/* SNDF_SetMasterParam: the reverb, bank number * 256 + number of the preset in that bank. */
#define SNDF_MSG_REVERB 0xA4000000
#define SNDF_MSG_REVERB_BANK 0xA4700000         /* goes out first, with the upper byte */
#define SNDF_REVERB_OFF 127                     /* as the preset */

/* SNDF_SetCurveSound: 16 sounds, like an engine's, each played at a value from 0 to 255. The bank has curves from the
 * value to the volume, the pan and the pitch. */
#define SNDF_MSG_CURVE_SOUND 0xA5000000         /* which: bank number * 256 + number in that bank */
#define SNDF_MSG_CURVE_BANK 0xA5700000          /* goes out first, with the upper byte */
#define SNDF_MSG_CURVE_VOLUME 0xA5100000
#define SNDF_MSG_CURVE_PAN 0xA5200000
#define SNDF_MSG_CURVE_VALUE 0xA6000000         /* plays it at the value; 0 ends it */
#define SNDF_MSG_CURVE_SEMITONES 0xA7000000
#define SNDF_MSG_CURVE_FINE_PITCH 0xA7100000    /* 64ths of a semitone */

/* SNDF_SendSoundControl: the sounds of SNDF_PrepareSound. */
#define SNDF_MSG_STOP_SOUNDS 0xA0000500         /* all of them */
#define SNDF_MSG_STOP_CHANNEL_SOUNDS 0xA0001500 /* those from the channel's bank */
#define SNDF_MSG_SOUND_VOLUME 0xA0120000        /* of those from the channel's bank */

/* Per port, the IOP space a bank needs: its table size and its PCM size. */
typedef struct SndfTables {
    int tblSize[SNDF_MAX_PORT];
    int pcmSize[SNDF_MAX_PORT];
} SndfTables;

/* SNDF_Init's parameters, as the IOP side's init command (0x1300) uses them. */
typedef struct SndfInitParam {
    int iopWorkSize;  /* bytes of IOP memory the IOP side allocates when iopWork is 0 */
    void *iopWork;    /* an IOP work area the caller provides, or 0 */
    int initSound;    /* nonzero: the IOP side initialises libsd and sets the master volumes */
    int dmaChannel;   /* the SPU2 DMA channel of the voice transfers */
} SndfInitParam;

struct SndfBank;

int SNDF_Init(SndfInitParam *prm);
int SNDF_Finish(void);
int SNDF_Start(void);
int SNDF_Stop(void);
int SNDF_SetPortSizes(SndfTables *tables);
int SNDF_LoadBank(unsigned int channel, struct SndfBank *bank);
int SNDF_StartTransfer(unsigned int channel, struct SndfBank *bank);
int SNDF_LoadIopBank(unsigned int channel, int iopAddr);
int SNDF_OpenPort(unsigned int channel);
int SNDF_FreePort(unsigned int channel);
int SNDF_SendSysMessage(unsigned int message);
int SNDF_GetControl(unsigned int channel, int kind);
int SNDF_GetCtrlChange(unsigned int channel, int part, int kind);
int SNDF_GetPlayStatus(unsigned int channel);
int SNDF_GetEvent(void);
int SNDF_GetErrorMessage(void);
int SNDF_GetProcTime(void);
void SNDF_GetPortSizes(int *tblSize, int *pcmSize);
void SNDF_GetEffect(unsigned char *bank, unsigned char *preset);
void SNDF_GetVoiceCount(int *songs0, int *others0, int *songs1, int *others1);
void SNDF_GetQueueCount(int *eeQueued, int *iopQueued);
void SNDF_ClearQueue(void);
void SNDF_SetCallback(void (*func)(int channel, int event));
int SNDF_GetOutputMode(void);
int SNDF_GetSoundStatus(int id);
int SNDF_SeqCommand(unsigned int cmd, unsigned char id, int value);
int SNDF_GetTransferStatus(unsigned int channel);
void SNDF_ExecServer(void);
int SNDF_SendControl(unsigned int channel, unsigned int cmd, int value);
int SNDF_SetMasterParam(unsigned int kind, unsigned int value);
int SNDF_SendChMessage(unsigned int channel, unsigned int message);
int SNDF_SendVoiceMessage(unsigned int channel, unsigned int kind, unsigned int data1, unsigned int data2);
int SNDF_SendCtrlChange(int channel, int part, unsigned int cmd, int value);
int SNDF_SetCurveSound(unsigned int id, unsigned int kind, unsigned int value);
int SNDF_PrepareSound(unsigned int message, int twoVoices);
int SNDF_PlaySound(int id);
int SNDF_StopSound(int id);
int SNDF_SetSoundPosition(int id, unsigned short angle, unsigned short distance);
int SNDF_SetSoundPitch(int id, int cents);
int SNDF_SendSoundControl(unsigned int channel, unsigned int kind, unsigned int value);

#ifdef __cplusplus
}
#endif

#endif
