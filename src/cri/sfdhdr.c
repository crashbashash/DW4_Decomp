/* SFHDS: the CRI header of a movie, a packet of private stream 2 at its start. It is read through SFH (sfh.c) into SfdHdrInf:
 * versions, streams, sizes, lengths. */
#include "dw4/cri/sfdply.h"
#include "dw4/cri/sfh.h"
#include "dw4/cri/mcp.h"
#include "dw4/cri/sfd.h"
#include "dw4/cri/mps.h"

typedef int (*SfhGetFn)(SfhHn *sfh, int *value);
typedef int (*SfhGetStmFn)(SfhHn *sfh, unsigned char id, int *value);

#define PRV2_START_CODE (0x100 | MPS_STMID_PRV2)
#define PACK_HDR_LEN 12
#define PKET_HDR_LEN 6            /* start code and length */

static int sfhds_sfhlib_work[SFH_WORK_SIZE(SFH_MAX_HN) / sizeof(int)];

int sfhds_IsPrvate2PketStart(unsigned char *p);
int sfhds_SetHdrRaw(SfdPly *hn, unsigned char *data, int size);
int sfhds_ReadLong(unsigned char *p);
void sfhds_SetHdrSeek(SfdPly *hn);
void sfhds_CopyFhd(SfdHdrInf *dst, SfdHdrInf *src);
SfdHdrInf *sfhds_GetHd(SfdPly *hn);
void sfhds_DoProcessHdr(SfhHn *sfh, SfdHdrInf *hdr);
void sfhds_AnlyHead(SfhHn *sfh, SfdHdrInf *hdr);
void sfhds_AnlySys(SfhHn *sfh, SfdHdrMux *mux);
int sfhds_AnlyUsedStmid(SfhHn *sfh, int first, int last);
void sfhds_AnlyAudio(SfhHn *sfh, int id, SfdHdrAudio *audio);
void sfhds_AnlyVideo(SfhHn *sfh, int id, SfdHdrVideo *video);
int sfhds_CallN(SfhHn *sfh, SfhGetFn get);
int sfhds_CallS(SfhHn *sfh, int id, SfhGetStmFn get);
void sfhds_SetMvInf(SfdPly *hn);

void SFHDS_Init(void) {
    SFH_Init(SFH_MAX_HN, (SfhHn *)sfhds_sfhlib_work);
}

void SFHDS_Finish(void) {
    SFH_Finish();
}

void SFHDS_InitFhd(SfdHdrInf *hdr) {
    hdr->valid = 0;
    hdr->verMajor = 0;
    hdr->verMinor = 0;
    hdr->byteRate = 0;
    hdr->size = 0;
}

void SFHDS_FinishFhd(SfdHdrInf *hdr) {
    hdr->valid = 0;
    hdr->byteRate = 0;
    hdr->size = 0;
}

/* Takes a packet of private stream `stm` when it is a CRI header, which begins with the pack header before the packet: 1 then.
 * *set says that it is the handle's first. */
int SFHDS_SetHdr(SfdPly *hn, int stm, unsigned char *pket, int size, int *set) {
    *set = 0;
    if (stm != 2) {
        return 0;
    }
    pket -= PKET_HDR_LEN;
    size += PKET_HDR_LEN;
    if (!sfhds_IsPrvate2PketStart(pket)) {
        pket -= 2; /* a 32-bit length */
        size += 2;
        if (!sfhds_IsPrvate2PketStart(pket)) {
            return 0;
        }
    }
    pket -= PACK_HDR_LEN;
    size += PACK_HDR_LEN;
    if (!SFHDS_IsSfdHeader(pket, size)) {
        return 0;
    }
    *set = sfhds_SetHdrRaw(hn, pket, size);
    return 1;
}

int sfhds_IsPrvate2PketStart(unsigned char *p) {
    return sfhds_ReadLong(p) == PRV2_START_CODE;
}

int sfhds_ReadLong(unsigned char *p) {
    return (((((p[0] << 8) | p[1]) << 8) | p[2]) << 8) | p[3];
}

int SFHDS_IsSfdHeader(unsigned char *p, int size) {
    SfhHn *sfh;
    int ok;

    sfh = SFH_Create(p, size);
    if (sfh == 0) {
        return 0;
    }
    if (SFH_IsSfdHeader(sfh, &ok) == 0) {
        ok = 0;
    }
    SFH_Destroy(sfh);
    return ok;
}

int sfhds_SetHdrRaw(SfdPly *hn, unsigned char *data, int size) {
    void (*callback)(int obj, unsigned char *data, int size);
    int obj;
    int len;
    SfdHdrInf *hdr;

    callback = (void (*)(int, unsigned char *, int))SFSET_GetCond(hn, SFD_COND_SFH_FN);
    obj = SFSET_GetCond(hn, SFD_COND_SFH_OBJ);
    if (callback != 0) {
        callback(obj, data, size);
    }
    hdr = &hn->hdr;
    if (hdr->valid != 0) {
        return 0;
    }
    len = size > (int)sizeof(hdr->data) ? sizeof(hdr->data) : size;
    MEM_Copy(hn->hdr.data, data, len);
    hdr->size = len;
    SFHDS_ProcessHdr(hdr);
    sfhds_SetMvInf(hn);
    sfhds_SetHdrSeek(hn);
    return 1;
}

void sfhds_SetHdrSeek(SfdPly *hn) {
    SfdHdrInf *rec = sfhds_GetHd(hn);

    if (rec != 0) {
        sfhds_CopyFhd(rec, &hn->hdr);
    }
}

void sfhds_CopyFhd(SfdHdrInf *dst, SfdHdrInf *src) {
    *dst = *src;
}

/* After a seek: takes over the movie's CRI header from the seek record, since the packet with it is at the start of the file. */
void SFHDS_ReprocessHdr(SfdPly *hn) {
    SfdHdrInf *hdr = &hn->hdr;
    SfdHdrInf *rec = sfhds_GetHd(hn);

    if (rec != 0) {
        sfhds_CopyFhd(hdr, rec);
        SFHDS_ProcessHdr(hdr);
        sfhds_SetMvInf(hn);
    }
}

/* The header kept in the seek record, which describes the first file only: 0 once a second one is played. */
SfdHdrInf *sfhds_GetHd(SfdPly *hn) {
    if (hn->see.rec == 0) {
        return 0;
    }
    if (SFMPS_GetConcatCnt(hn) > 0) {
        return 0;
    }
    return &hn->see.rec->hdrInf;
}

void SFHDS_ProcessHdr(SfdHdrInf *hdr) {
    SfhHn *sfh;

    sfh = SFH_Create(hdr->data, hdr->size);
    if (sfh != 0) {
        sfhds_DoProcessHdr(sfh, hdr);
        SFH_Destroy(sfh);
    }
}

/* Reads all fields of a CRI header into *hdr; it stays invalid when the header is none. */
void sfhds_DoProcessHdr(SfhHn *sfh, SfdHdrInf *hdr) {
    int ok;
    int major;
    int minor;
    int byteRate;
    int version;

    if (SFH_IsSfdHeader(sfh, &ok) == 0) {
        ok = 0;
    }
    if (ok == 0) {
        return;
    }
    if (SFH_AnlyHdrToolVer(sfh, &major, &minor) == 0) {
        major = 0;
        minor = 0;
    }
    hdr->verMajor = major;
    hdr->verMinor = minor;
    version = SFH_VERSION(major, minor);
    if (SFH_AnlyByteRate(sfh, &byteRate) == 0) {
        byteRate = 0;
    }
    if (version < SFH_VERSION(1, 10)) { /* negative: not to be used (sfcre_AnalySfh) */
        byteRate = -byteRate;
    }
    hdr->byteRate = byteRate;
    sfhds_AnlyHead(sfh, hdr);
    sfhds_AnlySys(sfh, &hdr->mux);
    hdr->stmidPrv1 = sfhds_AnlyUsedStmid(sfh, MPS_STMID_PRV1, MPS_STMID_PRV1);
    hdr->stmidPrv2 = sfhds_AnlyUsedStmid(sfh, MPS_STMID_PRV2, MPS_STMID_PRV2);
    hdr->stmidAud = sfhds_AnlyUsedStmid(sfh, MPS_STMID_AUDIO, MPS_STMID_AUDIO + MPS_NSTM_AUDIO - 1);
    hdr->stmidVid = sfhds_AnlyUsedStmid(sfh, MPS_STMID_VIDEO, MPS_STMID_VIDEO + MPS_NSTM_VIDEO - 1);
    sfhds_AnlyAudio(sfh, hdr->stmidAud, &hdr->audio);
    sfhds_AnlyVideo(sfh, hdr->stmidVid, &hdr->video);
    hdr->valid = 1;
}

void sfhds_AnlyHead(SfhHn *sfh, SfdHdrInf *hdr) {
    hdr->hdrSize = sfhds_CallN(sfh, SFH_AnlyHdrSiz);
    hdr->packType = sfhds_CallN(sfh, SFH_AnlyPackType);
    hdr->pketSizLen = sfhds_CallN(sfh, SFH_AnlyPketSizLen);
    if (hdr->pketSizLen == -1) {
        hdr->pketSizLen = 2;
    }
    hdr->packSize = sfhds_CallN(sfh, SFH_AnlyPackSiz);
}

void sfhds_AnlySys(SfhHn *sfh, SfdHdrMux *mux) {
    mux->numElemTot = sfhds_CallN(sfh, SFH_AnlyNumElemTot);
    mux->numElemAud = sfhds_CallN(sfh, SFH_AnlyNumElemAud);
    mux->numElemVid = sfhds_CallN(sfh, SFH_AnlyNumElemVid);
    mux->numElemPrv = sfhds_CallN(sfh, SFH_AnlyNumElemPrv);
    mux->maxPlyLenAud = sfhds_CallN(sfh, SFH_AnlyMaxPlyLenAud);
    mux->maxPlyLenVid = sfhds_CallN(sfh, SFH_AnlyMaxPlyLenVid);
    mux->maxFrmNum = sfhds_CallN(sfh, SFH_AnlyMaxFrmNum);
}

/* The first stream id in [first, last] the header lists, or 0. */
int sfhds_AnlyUsedStmid(SfhHn *sfh, int first, int last) {
    int exist;
    int id;

    for (id = first; id <= last; id++) {
        if (SFH_IsExistStmId(sfh, (unsigned char)id, &exist) != 0 && exist != 0) {
            return id;
        }
    }
    return 0;
}

void sfhds_AnlyAudio(SfhHn *sfh, int id, SfdHdrAudio *audio) {
    if (id != 0) {
        audio->codec = sfhds_CallS(sfh, id, SFH_AnlyElemCodecAud);
        audio->layer = sfhds_CallS(sfh, id, SFH_AnlyElemLayer);
        audio->nch = sfhds_CallS(sfh, id, SFH_AnlyElemChNum);
        audio->sfreq = sfhds_CallS(sfh, id, SFH_AnlyElemSmpHz);
    }
}

void sfhds_AnlyVideo(SfhHn *sfh, int id, SfdHdrVideo *video) {
    int hasFtr;

    video->codec = sfhds_CallS(sfh, id, SFH_AnlyElemCodecVid);
    video->bitRate = sfhds_CallS(sfh, id, SFH_AnlyElemBitRate);
    if (SFH_AnlyElemPicSz(sfh, id, &video->width, &video->height) == 0) {
        video->width = -1;
        video->height = -1;
    }
    video->frameRate = sfhds_CallS(sfh, id, SFH_AnlyElemPicRate);
    if (SFH_IsEffFtrInf(sfh, id, &hasFtr) == 0) {
        hasFtr = 0;
    }
    video->hasFtr = hasFtr != 0;
    if (hasFtr == 0) {
        return;
    }
    video->colType = sfhds_CallS(sfh, id, SFH_AnlyFtrColType);
    video->picType = sfhds_CallS(sfh, id, SFH_AnlyFtrPicType);
    video->fixFlg = sfhds_CallS(sfh, id, SFH_AnlyFtrFixFlg);
    video->shcFixFlg = sfhds_CallS(sfh, id, SFH_AnlyFtrShcFixFlg);
    video->expand = sfhds_CallS(sfh, id, SFH_AnlyFtrExpand);
    video->gopN = sfhds_CallS(sfh, id, SFH_AnlyFtrGopN);
    video->gopM = sfhds_CallS(sfh, id, SFH_AnlyFtrGopM);
}

/* A header value, or -1 when the header does not give it. */
int sfhds_CallN(SfhHn *sfh, SfhGetFn get) {
    int value;

    if (get(sfh, &value) != 0) {
        return value;
    }
    return -1;
}

int sfhds_CallS(SfhHn *sfh, int id, SfhGetStmFn get) {
    int value;

    if (get(sfh, id, &value) == 0) {
        return -1;
    }
    return value;
}

void sfhds_SetMvInf(SfdPly *hn) {
    SfdHdrMux *mux = &hn->hdr.mux;
    SfdMvInf *inf = &hn->mvInf;

    inf->audioBound = mux->numElemAud;
    inf->videoBound = mux->numElemVid;
    inf->privateBound = mux->numElemPrv;
}

int SFHDS_GetPketLenField(void) {
    return 2;
}

/* The version of the movie's header (SFH_VERSION), or 0 before a header has been read. */
int SFHDS_GetMuxVerNum(void *sfd) {
    SfdPly *hn = sfd;
    SfdHdrInf *hdr = &hn->hdr;

    if (hdr->valid == 0) {
        return 0;
    }
    return SFH_VERSION(hdr->verMajor, hdr->verMinor);
}

/* The colour type of the video stream (SFH_COLTYPE_CCS, 0 or others), -1 when the header does not give it. */
int SFHDS_GetColType(void *sfd) {
    SfdPly *hn = sfd;
    SfdHdrVideo *video = &hn->hdr.video;

    if (hn->hdr.valid == 0) {
        return -1;
    }
    if (video->hasFtr == 0) {
        return -1;
    }
    return video->colType;
}
