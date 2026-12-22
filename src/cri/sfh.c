/* CRI SFH: reads the CRI header of a movie: one sector, in a packet of private stream 2 near the start of the file, with what the
 * multiplexer knew: versions, sizes, lengths and a record for each stream. SFD (sfdhdr.c) and MWSFD (mwsffrm.c) ask it. Each
 * getter returns 0 when the header has no such value. */

#include "dw4/cri/sfh.h"
#include <string.h>

typedef struct SfhStr12 {
    char text[12];
} SfhStr12;

typedef struct SfhStr32 {
    char text[32];
} SfhStr32;

typedef struct SfhStr64 {
    char text[64];
} SfhStr64;

/* The magic and the header version: "SofdecStream" padded to 24 characters. */
typedef struct SfhMagic {
    char text[24];
    unsigned char major;
    unsigned char minor;
} SfhMagic;

typedef struct SfhSysInf {
    int hdrSize;
    unsigned char packType;
    char pad5[3];
    short pketSizLen;     /* bytes of a packet's length field */
    char pad10[2];
    int packSize;
} SfhSysInf;

/* About all streams together. */
typedef struct SfhMuxInf {
    unsigned char numElem[4];  /* streams: all, audio, video, private */
    int byteRate;              /* from header version 1.10 */
    int maxPlyLenAud;          /* the longest stream, in milliseconds */
    int maxPlyLenVid;
    int maxFrmNum;
    int maxPicBytes;           /* the largest picture and the average one; from header version 2.25 */
    int avgPicBytes;
} SfhMuxInf;

/* One 64-byte stream descriptor; `id` is the MPEG stream id it describes. */
typedef struct SfhStm {
    SfhStr12 fname;          /* the source file and its date */
    SfhStr12 timStmp;
    unsigned char id;
    char pad25[64 - 25];
} SfhStm;

typedef struct SfhAudioStm {
    SfhStr12 fname;          /* the source file and its date */
    SfhStr12 timStmp;
    unsigned char id;
    unsigned char codec;
    unsigned char layer;     /* MPEG audio layer; valid when codec is 1 */
    unsigned char chNum;     /* channel count */
    int smpHz;
    unsigned char avail;
} SfhAudioStm;

#define BITRATE_UNKNOWN 0xFFFF

typedef struct SfhVideoStm {
    SfhStr12 fname;          /* the source file and its date */
    SfhStr12 timStmp;
    unsigned char id;
    unsigned char codec;
    unsigned short bitRate;
    unsigned char size[3];   /* 12-bit width, 12-bit height */
    unsigned char frmRateCode;
    unsigned char avail;     /* 1: the features that follow are given */
    unsigned char colType;
    unsigned char picType;
    unsigned char flags;     /* VIDEO_FIX, VIDEO_SHCFIX */
    unsigned char expand;
    unsigned char gopN;      /* pictures of a group; 64 and up: not told */
    unsigned char gopM;      /* the distance of its reference pictures */
    unsigned char fxType;    /* the composition, from header version 2.10 */
} SfhVideoStm;

#define VIDEO_FIX 0x01       /* constant bit rate */
#define VIDEO_SHCFIX 0x10    /* all sequence headers are the same */
#define GOP_NONE 64

#define SFH_NSTM 26

typedef struct SfhHdr {
    char pad0[32];
    SfhMagic magic;
    char pad58[6];
    SfhStr12 fname;       /* of the movie, and its date */
    SfhStr12 timStmp;
    char pad88[8];
    SfhStr32 toolInf;     /* "<tool> Ver.<major>.<minor>" */
    SfhSysInf sys;
    char pad144[32];
    SfhMuxInf mux;
    char pad204[20];
    SfhStr64 comment;
    char pad288[96];
    SfhStm stm[SFH_NSTM];
} SfhHdr;

#define SFH_HDR_SIZE 2048

enum {
    SFH_STAT_FREE = 0,
    SFH_STAT_INVALID = -1,
    SFH_STAT_CREATED = 1,
    SFH_STAT_ANALYSED = 2
};

typedef struct SfhPool {
    int maxHn;
    int nHn;
    SfhHn *hns;
} SfhPool;

enum {
    SFH_STM_AUDIO = 0xC0,
    SFH_STM_VIDEO = 0xE0,
    SFH_STM_PRIVATE = 0xBD
};

/* nothing reads these two; SFH_VER_DATE is a macro that was not defined */
const char sfh_version[] = " SFH Version 1.19SFH_VER_DATE";
const char sfh_copyright[] = "Copyright (c) 1999-2004 CRI-MW";

static char *sfh_verstr_ptr;
static SfhPool sfh_pool;
static int sfh_init_cnt;

void clearObjInf(SfhPool *pool);
void initObjInf(SfhPool *pool, int maxHn, SfhHn *hns);
void initSfhObj(SfhHn *hn);
void setHnCreate(SfhHn *hn, SfhHdr *hdr, unsigned int size);
void initLibWork(int count, SfhHn *hns);
int isFreeObj(SfhHn *hn);
int isEffectiveVer(SfhHn *hn);
int isEffectiveObj(SfhHn *hn);
SfhStm *searchStmId(SfhHdr *hdr, int id);
int SFH_AnlyHdrToolInf(SfhHn *hn, char *out);
int SFH_AnlyHdrToolVer(SfhHn *hn, int *major, int *minor);
int getToolVer(char *text, int *major, int *minor);
char *convAsciiToDigit(char *text, int *value);
void *getElemInfPtr(SfhHn *hn, int id);
int getPicRate(int code);
int isEnableAudFtr(int id, SfhAudioStm *stm);
int isEnableVidFtr(int id, SfhVideoStm *stm);
int chkStmId(int id);

char *SFH_GetSbverStr(void) {
    return "\nCRI SFH/PS2EE Ver.1.19 Build:Oct  6 2004 11:36:25\n";
}

/* Nothing calls it. The name speaks of the size of a structure, but it tells whether `stat` is the state of an analysed
 * header. */
int SFH_CheckStructSiz(int stat) {
    return stat == SFH_STAT_ANALYSED;
}

void SFH_Init(int maxHn, SfhHn *hns) {
    char **verstr;

    if (sfh_init_cnt > 0) {
        return;
    }
    sfh_init_cnt++;
    /* matching construct: a plain assignment takes the address after the call (natural: 32 words differ) */
    verstr = &sfh_verstr_ptr;
    *verstr = SFH_GetSbverStr();
    initLibWork(maxHn, hns);
    initObjInf(&sfh_pool, maxHn, hns);
}

void SFH_Finish(void) {
    if (--sfh_init_cnt <= 0) {
        clearObjInf(&sfh_pool);
    }
}

SfhHn *SFH_Create(void *hdr, unsigned int size) {
    SfhHn *hn = 0;
    int maxHn = sfh_pool.maxHn;
    int nHn = sfh_pool.nHn;
    SfhHn *hns = sfh_pool.hns;
    int i;

    if (nHn >= maxHn) {
        return 0;
    }
    for (i = 0; i < maxHn; i++) {
        hn = &hns[i];
        if (isFreeObj(hn)) {
            break;
        }
    }
    setHnCreate(hn, hdr, size);
    sfh_pool.nHn++;
    return hn;
}

void SFH_Destroy(SfhHn *hn) {
    initSfhObj(hn);
    sfh_pool.nHn--;
}

void clearObjInf(SfhPool *pool) {
    pool->maxHn = 0;
    pool->nHn = 0;
    pool->hns = 0;
}

void initObjInf(SfhPool *pool, int maxHn, SfhHn *hns) {
    pool->hns = hns;
    pool->maxHn = maxHn;
    pool->nHn = 0;
}

void initSfhObj(SfhHn *hn) {
    hn->stat = SFH_STAT_FREE;
    hn->hdr = 0;
    hn->size = 0;
    hn->version = 0;
}

void setHnCreate(SfhHn *hn, SfhHdr *hdr, unsigned int size) {
    hn->stat = SFH_STAT_CREATED;
    hn->hdr = hdr;
    hn->size = size;
}

void initLibWork(int count, SfhHn *hns) {
    int i;

    for (i = 0; i < count; i++) {
        initSfhObj(&hns[i]);
    }
}

int isFreeObj(SfhHn *hn) {
    return hn->stat == SFH_STAT_FREE;
}

/* Analysed, and a header version this library reads (1.07, or 1.10 and later). */
int isEffectiveVer(SfhHn *hn) {
    int ok = isEffectiveObj(hn);

    if (ok != 0) {
        if (hn->version == SFH_VERSION(1, 7) || hn->version >= SFH_VERSION(1, 10)) {
            ok = 1;
        } else {
            ok = 0;
        }
    }
    return ok;
}

int isEffectiveObj(SfhHn *hn) {
    switch (hn->stat) {
    case SFH_STAT_INVALID:
    case SFH_STAT_FREE:
    case SFH_STAT_CREATED:
        return 0;
    }
    return 1;
}

int SFH_IsSfdHeader(SfhHn *hn, int *ok) {
    char *magic;
    int version[2]; /* major, minor */

    *ok = 0;
    magic = hn->hdr->magic.text;
    if (isFreeObj(hn) == 1) {
        return 0;
    }
    if (hn->size < SFH_HDR_SIZE) {
        hn->stat = SFH_STAT_INVALID;
        return 0;
    }
    if (memcmp(magic, "SofdecStream            ", 24) != 0) {
        hn->stat = SFH_STAT_INVALID;
        return 0;
    }
    hn->stat = SFH_STAT_ANALYSED;
    if (SFH_AnlyHdrToolVer(hn, &version[0], &version[1]) == 0) {
        return 0;
    }
    hn->version = SFH_VERSION(version[0], version[1]);
    *ok = 1;
    return 1;
}

int SFH_IsExistStmId(SfhHn *hn, unsigned char id, int *exist) {
    SfhHdr *hdr;

    *exist = 0;
    hdr = hn->hdr;
    if (isEffectiveVer(hn) == 0) {
        return 0;
    }
    if (searchStmId(hdr, id) != 0) {
        *exist = 1;
    } else {
        *exist = 0;
    }
    return 1;
}

/* Whether the header has the feature entry of audio or video stream `id` (it has from version 1.10 on), and in *avail whether
 * the details in it can be used. */
int SFH_IsEffFtrInf(SfhHn *hn, unsigned char id, int *avail) {
    void *stm;

    if (hn->version < SFH_VERSION(1, 10)) {
        return 0;
    }
    switch (chkStmId(id)) {
    case SFH_STM_AUDIO:
        stm = getElemInfPtr(hn, id);
        if (stm == 0) {
            return 0;
        }
        *avail = isEnableAudFtr(id, stm);
        return 1;
    case SFH_STM_VIDEO:
        stm = getElemInfPtr(hn, id);
        if (stm == 0) {
            return 0;
        }
        *avail = isEnableVidFtr(id, stm);
        return 1;
    }
    return 0;
}

SfhStm *searchStmId(SfhHdr *hdr, int id) {
    SfhStm *found = 0;
    SfhStm *stm;
    int i;

    for (i = 0; i < SFH_NSTM; i++) {
        stm = &hdr->stm[i];
        if (stm->id == id) {
            found = stm;
            break;
        }
    }
    return found;
}

int SFH_AnlySfdFname(SfhHn *hn, char *out) {
    SfhStr12 *fname = &hn->hdr->fname;

    if (isEffectiveVer(hn) == 0) {
        return 0;
    }
    memset(out, 0, sizeof(SfhStr12) + 1);
    *(SfhStr12 *)out = *fname;
    return 1;
}

int SFH_AnlySfdTimStmp(SfhHn *hn, char *out) {
    SfhHdr *hdr;

    *out = '\0';
    hdr = hn->hdr;
    if (isEffectiveVer(hn) == 0) {
        return 0;
    }
    memset(out, 0, sizeof(SfhStr12) + 1);
    *(SfhStr12 *)out = hdr->timStmp;
    return 1;
}

int SFH_AnlyHdrToolInf(SfhHn *hn, char *out) {
    SfhStr32 *tool;

    *out = '\0';
    tool = &hn->hdr->toolInf;
    if (isEffectiveObj(hn) == 0) {
        return 0;
    }
    memset(out, 0, sizeof(SfhStr32) + 1);
    *(SfhStr32 *)out = *tool;
    return 1;
}

/* The header's version or that of the tool, whichever is later. */
int SFH_AnlyHdrToolVer(SfhHn *hn, int *major, int *minor) {
    char tool[48];
    int toolMajor, toolMinor;
    SfhMagic *magic;
    int hdrMajor, hdrMinor, ok;

    *major = 0;
    *minor = 0;
    magic = &hn->hdr->magic;
    ok = SFH_AnlyHdrToolInf(hn, tool);
    if (ok == 0) {
        return ok;
    }
    hdrMajor = magic->major;
    hdrMinor = magic->minor;
    ok = getToolVer(tool, &toolMajor, &toolMinor);
    if (ok == 0) {
        return ok;
    }
    if (hdrMajor * 100 + hdrMinor >= toolMajor * 100 + toolMinor) {
        *major = hdrMajor;
        *minor = hdrMinor;
    } else {
        *major = toolMajor;
        *minor = toolMinor;
    }
    return 1;
}

int SFH_AnalyHdrComment(SfhHn *hn, char *out) {
    SfhStr64 *comment;

    *out = '\0';
    comment = &hn->hdr->comment;
    if (isEffectiveVer(hn) == 0) {
        return 0;
    }
    memset(out, 0, sizeof(SfhStr64) + 1);
    *(SfhStr64 *)out = *comment;
    return 1;
}

int SFH_AnlyHdrSiz(SfhHn *hn, int *value) {
    SfhSysInf *sys;

    *value = 0;
    sys = &hn->hdr->sys;
    if (isEffectiveVer(hn) == 0) {
        return 0;
    }
    *value = sys->hdrSize;
    return 1;
}

int SFH_AnlyPackType(SfhHn *hn, int *value) {
    SfhSysInf *sys;

    *value = -1;
    sys = &hn->hdr->sys;
    if (isEffectiveVer(hn) == 0) {
        return 0;
    }
    *value = sys->packType;
    return 1;
}

int SFH_AnlyPketSizLen(SfhHn *hn, int *value) {
    SfhSysInf *sys;

    *value = 0;
    sys = &hn->hdr->sys;
    if (isEffectiveVer(hn) == 0) {
        return 0;
    }
    *value = sys->pketSizLen;
    return 1;
}

int SFH_AnlyPackSiz(SfhHn *hn, int *value) {
    SfhSysInf *sys;

    *value = 0;
    sys = &hn->hdr->sys;
    if (isEffectiveVer(hn) == 0) {
        return 0;
    }
    *value = sys->packSize;
    return 1;
}

/* Finds the "Ver." marker in `text` and reads the "major.minor" after it. */
int getToolVer(char *text, int *major, int *minor) {
    char *found = strstr(text, "Ver.");

    if (found == 0) {
        return 0;
    }
    convAsciiToDigit(convAsciiToDigit(found + 4, major) + 1, minor);
    return 1;
}

/* Reads a run of decimal digits and returns the position after them. */
char *convAsciiToDigit(char *text, int *value) {
    char c = *text;
    int number = 0;

    while (c != '.' && c != ' ' && c != '\0' && (unsigned int)(c - '0') < 10) {
        text++;
        number = number * 10 + c - '0';
        c = *text;
    }
    *value = number;
    return text;
}

int SFH_AnlyNumElemTot(SfhHn *hn, int *value) {
    SfhMuxInf *mux;

    *value = 0;
    mux = &hn->hdr->mux;
    if (isEffectiveVer(hn) == 0) {
        return 0;
    }
    *value = mux->numElem[0];
    return 1;
}

int SFH_AnlyNumElemAud(SfhHn *hn, int *value) {
    SfhMuxInf *mux;

    *value = 0;
    mux = &hn->hdr->mux;
    if (isEffectiveVer(hn) == 0) {
        return 0;
    }
    *value = mux->numElem[1];
    return 1;
}

int SFH_AnlyNumElemVid(SfhHn *hn, int *value) {
    SfhMuxInf *mux;

    *value = 0;
    mux = &hn->hdr->mux;
    if (isEffectiveVer(hn) == 0) {
        return 0;
    }
    *value = mux->numElem[2];
    return 1;
}

/* The number of private streams, the last of the four counts of SfhMuxInf; returns 0 when the header is no use. */
int SFH_AnlyNumElemPrv(SfhHn *hn, int *value) {
    SfhMuxInf *mux;

    *value = 0;
    mux = &hn->hdr->mux;
    if (isEffectiveVer(hn) == 0) {
        return 0;
    }
    *value = mux->numElem[3]; /* all, audio, video, private */
    return 1;
}

/* The movie's bytes per second, from header version 1.10 on. */
int SFH_AnlyByteRate(SfhHn *hn, int *value) {
    SfhMuxInf *mux;

    *value = 0;
    mux = &hn->hdr->mux;
    if (isEffectiveVer(hn) == 0) {
        return 0;
    }
    if (hn->version < SFH_VERSION(1, 10)) {
        return 0;
    }
    *value = mux->byteRate;
    return 1;
}

int SFH_AnlyMaxPlyLenAud(SfhHn *hn, int *value) {
    SfhMuxInf *mux;

    *value = 0;
    mux = &hn->hdr->mux;
    if (isEffectiveVer(hn) == 0) {
        return 0;
    }
    *value = mux->maxPlyLenAud;
    return 1;
}

int SFH_AnlyMaxPlyLenVid(SfhHn *hn, int *value) {
    SfhMuxInf *mux;

    *value = 0;
    mux = &hn->hdr->mux;
    if (isEffectiveVer(hn) == 0) {
        return 0;
    }
    *value = mux->maxPlyLenVid;
    return 1;
}

int SFH_AnlyMaxFrmNum(SfhHn *hn, int *value) {
    SfhMuxInf *mux;

    *value = 0;
    mux = &hn->hdr->mux;
    if (isEffectiveVer(hn) == 0) {
        return 0;
    }
    *value = mux->maxFrmNum;
    return 1;
}

/* The size of the largest video picture, with the group header before it if it has one; 0 before version 2.25. Measured on the
 * game's opening movies, as is the next. */
int SFH_AnlyMaxPicBytes(SfhHn *hn, int *value) {
    SfhMuxInf *mux;

    *value = 0;
    mux = &hn->hdr->mux;
    if (hn->version < SFH_VERSION(2, 25)) {
        return 0;
    }
    *value = mux->maxPicBytes;
    return 1;
}

/* The average size of a video picture, rounded up. */
int SFH_AnlyAvgPicBytes(SfhHn *hn, int *value) {
    SfhMuxInf *mux;

    *value = 0;
    mux = &hn->hdr->mux;
    if (hn->version < SFH_VERSION(2, 25)) {
        return 0;
    }
    *value = mux->avgPicBytes;
    return 1;
}

int SFH_AnlyElemFname(SfhHn *hn, unsigned char id, char *out) {
    SfhStm *stm;

    *out = '\0';
    stm = getElemInfPtr(hn, id);
    if (stm == 0) {
        return 0;
    }
    memset(out, 0, sizeof(SfhStr12) + 1);
    *(SfhStr12 *)out = stm->fname;
    return 1;
}

int SFH_AnlyElemTimStmp(SfhHn *hn, unsigned char id, char *out) {
    SfhStm *stm;

    *out = '\0';
    stm = getElemInfPtr(hn, id);
    if (stm == 0) {
        return 0;
    }
    memset(out, 0, sizeof(SfhStr12) + 1);
    *(SfhStr12 *)out = stm->timStmp;
    return 1;
}

void *getElemInfPtr(SfhHn *hn, int id) {
    SfhHdr *hdr = hn->hdr;

    if (isEffectiveVer(hn) == 0) {
        return 0;
    }
    return searchStmId(hdr, id);
}

int SFH_AnlyElemCodecAud(SfhHn *hn, unsigned char id, int *value) {
    SfhAudioStm *stm;

    *value = -1;
    stm = getElemInfPtr(hn, id);
    if (stm == 0) {
        return 0;
    }
    if (chkStmId(id) != SFH_STM_AUDIO) {
        return 0;
    }
    *value = stm->codec;
    return 1;
}

int SFH_AnlyElemLayer(SfhHn *hn, unsigned char id, int *value) {
    SfhAudioStm *stm;

    *value = 0;
    stm = getElemInfPtr(hn, id);
    if (stm == 0) {
        return 0;
    }
    if (chkStmId(id) != SFH_STM_AUDIO) {
        return 0;
    }
    if (stm->codec != 1) {
        return 0;
    }
    *value = stm->layer;
    return 1;
}

int SFH_AnlyElemChNum(SfhHn *hn, unsigned char id, int *value) {
    SfhAudioStm *stm;

    *value = 0;
    stm = getElemInfPtr(hn, id);
    if (stm == 0) {
        return 0;
    }
    if (chkStmId(id) != SFH_STM_AUDIO) {
        return 0;
    }
    *value = stm->chNum;
    return 1;
}

int SFH_AnlyElemSmpHz(SfhHn *hn, unsigned char id, int *value) {
    SfhAudioStm *stm;

    *value = 0;
    stm = getElemInfPtr(hn, id);
    if (stm == 0) {
        return 0;
    }
    if (chkStmId(id) != SFH_STM_AUDIO) {
        return 0;
    }
    *value = stm->smpHz;
    return 1;
}

int SFH_AnlyElemCodecVid(SfhHn *hn, unsigned char id, int *value) {
    SfhVideoStm *stm;

    *value = -1;
    stm = getElemInfPtr(hn, id);
    if (stm == 0) {
        return 0;
    }
    if (chkStmId(id) != SFH_STM_VIDEO) {
        return 0;
    }
    *value = stm->codec;
    return 1;
}

/* A video stream's bit rate as the header has it; 0 when it does not know it. */
int SFH_AnlyElemBitRate(SfhHn *hn, unsigned char id, int *value) {
    SfhVideoStm *stm;
    unsigned short bitRate;

    *value = 0;
    stm = getElemInfPtr(hn, id);
    if (stm == 0) {
        return 0;
    }
    if (chkStmId(id) != SFH_STM_VIDEO) {
        return 0;
    }
    bitRate = stm->bitRate;
    *value = bitRate == BITRATE_UNKNOWN ? 0 : bitRate;
    return 1;
}

int SFH_AnlyElemPicSz(SfhHn *hn, unsigned char id, int *width, int *height) {
    SfhVideoStm *stm;
    unsigned char *size;

    *width = 0;
    *height = 0;
    stm = getElemInfPtr(hn, id);
    if (stm == 0) {
        return 0;
    }
    if (chkStmId(id) != SFH_STM_VIDEO) {
        return 0;
    }
    size = stm->size;
    *width = size[0];
    *width = (*width << 4) | (size[1] >> 4);
    *height = size[1];
    *height = ((*height << 8) | size[2]) & 0xFFF;
    return 1;
}

int SFH_AnlyElemPicRate(SfhHn *hn, unsigned char id, int *value) {
    SfhVideoStm *stm;

    *value = 0;
    stm = getElemInfPtr(hn, id);
    if (stm == 0) {
        return 0;
    }
    if (chkStmId(id) != SFH_STM_VIDEO) {
        return 0;
    }
    *value = getPicRate(stm->frmRateCode);
    return 1;
}

int SFH_AnlyFtrColType(SfhHn *hn, unsigned char id, int *value) {
    SfhVideoStm *stm;

    *value = -1;
    stm = getElemInfPtr(hn, id);
    if (stm == 0) {
        return 0;
    }
    if (isEnableVidFtr(id, stm) == 0) {
        return 0;
    }
    *value = stm->colType;
    return 1;
}

int SFH_AnlyFtrPicType(SfhHn *hn, unsigned char id, int *value) {
    SfhVideoStm *stm;

    *value = -1;
    stm = getElemInfPtr(hn, id);
    if (stm == 0) {
        return 0;
    }
    if (isEnableVidFtr(id, stm) == 0) {
        return 0;
    }
    *value = stm->picType;
    return 1;
}

int SFH_AnlyFtrFixFlg(SfhHn *hn, unsigned char id, int *value) {
    SfhVideoStm *stm;

    *value = 0;
    stm = getElemInfPtr(hn, id);
    if (stm == 0) {
        return 0;
    }
    if (isEnableVidFtr(id, stm) == 0) {
        return 0;
    }
    *value = stm->flags & VIDEO_FIX;
    return 1;
}

int SFH_AnlyFtrShcFixFlg(SfhHn *hn, unsigned char id, int *value) {
    SfhVideoStm *stm;
    int flags;

    *value = 0;
    stm = getElemInfPtr(hn, id);
    if (stm == 0) {
        return 0;
    }
    if (isEnableVidFtr(id, stm) == 0) {
        return 0;
    }
    flags = stm->flags & VIDEO_SHCFIX;
    *value = flags != 0;
    return 1;
}

int SFH_AnlyFtrExpand(SfhHn *hn, unsigned char id, int *value) {
    SfhVideoStm *stm;

    *value = 0;
    stm = getElemInfPtr(hn, id);
    if (stm == 0) {
        return 0;
    }
    if (isEnableVidFtr(id, stm) == 0) {
        return 0;
    }
    *value = stm->expand;
    return 1;
}

int SFH_AnlyFtrGopN(SfhHn *hn, unsigned char id, int *value) {
    SfhVideoStm *stm;
    int n;

    *value = -1;
    stm = getElemInfPtr(hn, id);
    if (stm == 0) {
        return 0;
    }
    if (isEnableVidFtr(id, stm) == 0) {
        return 0;
    }
    n = stm->gopN;
    *value = n;
    if (n >= GOP_NONE) {
        *value = -1;
    }
    return 1;
}

/* The distance of a video stream's reference pictures; -1 when the header does not tell it. */
int SFH_AnlyFtrGopM(SfhHn *hn, unsigned char id, int *value) {
    SfhVideoStm *stm;
    int gopM;

    *value = -1;
    stm = getElemInfPtr(hn, id);
    if (stm == 0) {
        return 0;
    }
    if (isEnableVidFtr(id, stm) == 0) {
        return 0;
    }
    gopM = stm->gopM;
    *value = gopM;
    if (gopM >= GOP_NONE) {
        *value = -1;
    }
    return 1;
}

/* A video stream's composition (SFH_FXTYPE_*), from header version 2.10 on; -1 before. */
int SFH_AnlyFtrFxType(SfhHn *hn, unsigned char id, int *value) {
    SfhVideoStm *stm;

    *value = -1;
    stm = getElemInfPtr(hn, id);
    if (stm == 0) {
        return 0;
    }
    if (isEnableVidFtr(id, stm) == 0) {
        return 0;
    }
    if (hn->version < SFH_VERSION(2, 10)) {
        return 0;
    }
    *value = stm->fxType;
    return 1;
}

/* An MPEG frame_rate_code as frames per 1000 seconds. */
int getPicRate(int code) {
    switch (code) {
    case 1: return 23976;
    case 2: return 24000;
    case 3: return 25000;
    case 4: return 29970;
    case 5: return 30000;
    case 6: return 50000;
    case 7: return 59940;
    case 8: return 60000;
    }
    return 0;
}

/* Whether `stm`, the header's entry of stream `id`, is that of an audio stream and has its details filled in: its avail is 1.
 * 2 and up, which this version does not know, count as no. */
int isEnableAudFtr(int id, SfhAudioStm *stm) {
    int isGiven = 0;
    unsigned char avail;

    if (chkStmId(id) != SFH_STM_AUDIO) {
        return 0;
    }
    avail = stm->avail;
    if (avail < 2) {
        isGiven = avail != 0;
    }
    return isGiven;
}

/* Whether `stm`, the header's entry of stream `id`, is that of a video stream and has its details (picture size and rate, for
 * example) filled in: its avail is 1. 2 and up, which this version does not know, count as no. */
int isEnableVidFtr(int id, SfhVideoStm *stm) {
    int isGiven = 0;
    unsigned char avail;

    if (chkStmId(id) != SFH_STM_VIDEO) {
        return 0;
    }
    avail = stm->avail;
    if (avail < 2) {
        isGiven = avail != 0;
    }
    return isGiven;
}

/* Audio streams 0xC0-0xDF, video streams 0xE0-0xEF, private streams 0xBD and 0xBF. */
int chkStmId(int id) {
    if ((unsigned int)(id - 0xC0) < 32) {
        return SFH_STM_AUDIO;
    }
    if ((unsigned int)(id - 0xE0) < 16) {
        return SFH_STM_VIDEO;
    }
    if (id == 0xBD || id == 0xBF) {
        return SFH_STM_PRIVATE;
    }
    return 0;
}
