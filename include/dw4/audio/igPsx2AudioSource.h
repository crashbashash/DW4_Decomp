#ifndef DW4_AUDIO_IGPSX2AUDIOSOURCE_H
#define DW4_AUDIO_IGPSX2AUDIOSOURCE_H

/* One of the context's sources: the element of igPsx2AudioSourceList. The flag
 * bits without a use are named by their position. */
struct igPsx2AudioSource {
    unsigned int _sampleRate; /* of a VAG sound without a header */
    int _streamBufferSize;      /* a multiple of 64 */
    unsigned char _used : 1;
    unsigned char _stereo : 1;
    unsigned char _vag : 1;
    unsigned char _wav : 1; /* PCM: has no pitch */
    unsigned char _option : 1;       /* for the sound module, which alone knows its meaning */
    unsigned char _playing : 1;
    unsigned char _formatGiven : 1;
    unsigned char _hasHeader : 1;
    unsigned char _takesNoData : 1;
    unsigned char _streamed : 1; /* cannot seek, and its loop is settled once it is sent */
    unsigned char _core : 1;
    unsigned char _loop : 1;
    unsigned char _dirty : 1;
    unsigned char _voiceGiven : 1;
    unsigned char _paused : 1;
    unsigned char _flag9_7 : 1;
    unsigned char _voice : 5;
    unsigned char _flag10_5 : 3;
    /* the changes flush() has not sent yet */
    union {
        unsigned char _pending;
        struct {
            unsigned char _volume : 1;
            unsigned char _pitch : 1;
            unsigned char _position : 1;
            unsigned char _play : 1;
            unsigned char _source : 1;
            unsigned char _stop : 1;
        } _changed;
    };
    int _pitch;
    float _leftGain;
    float _rightGain;
    float _volume;
    int _position;
    int _partner;
};

/* What a sound's samples are: setSourceFormat's argument. */
struct igWaveFormat : public igObject {
    enum DataType { UNKNOWN, MS_WAV, RAW_PCM, PSX2_VAG, PSX2_ADPCM, GAMECUBE_ADPCM, RAW_PCM_BIG_ENDIAN, XBOX_ADPCM };

    float _sampleRate;
    int _channels;
    int _bitsPerSample;
    int _dataType; /* DataType */
};

/* The IOP sound module: its RPC server, and the SIF commands it sends back. */
enum { kSoundServerId = 0x12111 };
enum SoundSifCommand { kSoundSifStreamRequest = 0, kSoundSifSourceEnd = 3 };

/* The volume of the SPU2, its highest, for one channel. */
enum { kSoundFullVolume = 0x3FFF };

/* The IOP sound module's commands; those for one source carry its index in the low 16 bits. */
enum SoundCommand {
    kSoundCommandGetModuleInfo = 0x10000,
    kSoundCommandInit = 0x20000,
    kSoundCommandClose = 0x30000,
    kSoundCommandSetMasterVolume0 = 0x40000,
    kSoundCommandSetMasterVolume1 = 0x40001,
    kSoundCommandBatch = 0x50000,
    kSoundCommandLoadFile = 0x60000,
    kSoundCommandLoadData = 0x70000,
    kSoundCommandGetLoadStatus = 0x80000,
    kSoundCommandDestroy = 0x90000,
    kSoundCommandGetPosition = 0xB0000,
    kSoundCommandSetFlags = 0xD0000,
    kSoundCommandGetModuleStatus = 0xE0000,
    kSoundCommandPlayWithFlags = 0x200000,
    kSoundCommandStop = 0x210000,
    kSoundCommandSetSampleRate = 0x240000,
    kSoundCommandSetPitch = 0x250000,
    kSoundCommandSetPosition = 0x260000,
    kSoundCommandSetVolume = 0x270000,
    kSoundCommandPlay = 0x2A0000,
    kSoundCommandLink = 0x2B0000,
    kSoundCommandPause = 0x2D0000
};

/* The first byte of a load command: what the sound is. */
enum SoundLoadFlags {
    kSoundLoadWav = 2,
    kSoundLoadVag = 4,
    kSoundLoadAuto = 8,       /* the module finds out and says which in its reply */
    kSoundLoadHeader = 16     /* the sound starts with its file header */
};
/* What kSoundCommandInit carries. */
struct SoundInitMessage {
    int sdInitValue;
    int maxWavCount;
    int maxVagCount;
    int unused;
};
/* What kSoundCommandLoadData carries. */
struct LoadDataMessage {
    unsigned int flagsAndBufferSize; /* SoundLoadFlags in the low byte */
    int size;
    int parameter;
    unsigned int address;
};
/* What kSoundCommandLoadFile carries; the path runs on to the end of the message. */
struct LoadFileMessage {
    unsigned char flags;         /* SoundLoadFlags */
    unsigned char bufferSize[3]; /* low byte first */
    char path[4];
};
/* What a load command answers. */
enum SoundLoadReply { kSoundReplyFailed = -1, kSoundReplyWav = 1, kSoundReplyVag = 2 };
/* What kSoundCommandGetLoadStatus answers once the data is there. */
enum { kSoundLoaded = 2 };

/* One of the commands flush() sends together: what it would be on its own, then what it would carry. */
struct SoundBatchCommand {
    int command;
    int data[3];
};
/* The two batches flush() fills in turn, while the IOP may still read the other. */
enum { kSoundBatchSize = 256, kSoundBatchCount = 2 };

#endif
