#ifndef DW4_IGPSX2AUDIOSOURCE_H
#define DW4_IGPSX2AUDIOSOURCE_H

/* One of the context's sources: the element of igPsx2AudioSourceList. The flags named by their bit are the
 * ones whose meaning the code does not show. */
struct igPsx2AudioSource {
    unsigned int _startPosition; /* where a streamed sound starts */
    int _streamBufferSize;      /* a multiple of 64 */
    unsigned char _used : 1;
    unsigned char _stereo : 1;
    unsigned char _streamed : 1;
    unsigned char _resident : 1;
    unsigned char _flag8_4 : 1;
    unsigned char _playing : 1;
    unsigned char _startPlaying : 1;
    unsigned char _startPaused : 1;
    unsigned char _takesNoData : 1;
    unsigned char _flag9_1 : 1;
    unsigned char _flag9_2 : 1;
    unsigned char _loop : 1;
    unsigned char _dirty : 1;
    unsigned char _flag9_5 : 1;
    unsigned char _paused : 1;
    unsigned char _flag9_7 : 1;
    unsigned char _flag10 : 5;
    unsigned char _flag10_5 : 3;
    /* the changes flush() has not sent yet */
    union {
        unsigned char _pending;
        struct {
            unsigned char _volume : 1;
            unsigned char _pitch : 1;
            unsigned char _value28 : 1;
            unsigned char _play : 1;
            unsigned char _source : 1;
            unsigned char _stop : 1;
        } _changed;
    };
    int _pitch;
    float _leftGain;
    float _rightGain;
    float _volume;
    int _value28;
    int _partner;
};

/* PlayRequest::mode: where the sound is kept, and whether it waits to be started. */
enum PlayMode { kPlayResidentPaused = 1, kPlayResident = 2, kPlayStreamedPaused = 3, kPlayStreamed = 4 };

/* setSourceFormat's argument. */
struct PlayRequest {
    char pad[8];
    float start;
    int channels;
    int pad16;
    int mode;
};

/* The IOP sound module's commands; those for one source carry its index in the low 16 bits. */
enum SoundCommand {
    kSoundCommandInit = 0x20000,
    kSoundCommandClose = 0x30000,
    kSoundCommandSetMasterVolume0 = 0x40000,
    kSoundCommandSetMasterVolume1 = 0x40001,
    kSoundCommandBatch = 0x50000,
    kSoundCommandLoadFile = 0x60000,
    kSoundCommandLoadData = 0x70000,
    kSoundCommandGetLoadStatus = 0x80000,
    kSoundCommandDestroy = 0x90000,
    kSoundCommandSetFlags = 0xD0000,
    kSoundCommandPlayWithFlags = 0x200000,
    kSoundCommandStop = 0x210000,
    kSoundCommandSetStartPosition = 0x240000,
    kSoundCommandSetPitch = 0x250000,
    kSoundCommandSetValue28 = 0x260000,
    kSoundCommandSetVolume = 0x270000,
    kSoundCommandPlay = 0x2A0000,
    kSoundCommandLink = 0x2B0000,
    kSoundCommandPause = 0x2D0000
};

/* The first byte of a load command: where the IOP module keeps the sound. */
enum SoundLoadFlags {
    kSoundLoadResident = 2,
    kSoundLoadStreamed = 4,
    kSoundLoadAuto = 8,       /* the module chooses and says which in its reply */
    kSoundLoadPaused = 16
};
/* What kSoundCommandLoadFile carries; the path runs on to the end of the message. */
struct LoadFileMessage {
    unsigned char flags;         /* SoundLoadFlags */
    unsigned char bufferSize[3]; /* low byte first */
    char path[4];
};
/* What a load command answers. */
enum SoundLoadReply { kSoundReplyFailed = -1, kSoundReplyResident = 1, kSoundReplyStreamed = 2 };

#endif
