/* SFMPVP: the PS2 side of the SFD video module. Pictures are decoded by Sony's libmpeg on the IPU. The video packets are put
 * into a ring of their own (SFMPVP_Put, called by the demultiplexer) besides the handle's video ring; the DMA to the IPU runs
 * over it as a chain of 2 KB sectors. The viBuf functions, getFIFOindex, setD3_CHCR, setD4_CHCR, scTag2 and copy2area are
 * Sony's sample code for that (vibuf.c of ezmpegplay), with CRI's changes. */
#include "dw4/sony/eeregs.h"
#include "dw4/cri/sfdply.h"
#include "dw4/sony/libmpeg.h"
#include "dw4/support/eekernel.h"
#include <string.h>
#include "dw4/cri/mps.h"
#include "dw4/sony/libkernl.h"
#include "dw4/cri/sfd.h"
#include "dw4/cri/mpv.h"

#define D4_CHCR_CHAIN (D_CHCR_DIR | D_CHCR_MOD_CHAIN) /* from memory, following the tags; stopped */
#define UNCACHED_TAG(address) (((address) & 0x0FFFFFFF) | 0x20000000)

/* the tag that names the next tag's address, besides DMA_TAG_REFE (the last data) and DMA_TAG_REF (data at an address) */
#define DMA_TAG_NEXT 2
#define VIBUF_SCT_QWC (VIBUF_SCT_SIZE / 16)

static int sfmpvp_scempeg_useflag = 1;
static sceMpeg sfmpvp_bkup_buf;
static int sfmpvp_cb_error;
static char sfmpvp_dataerror[8];

extern int DeleteSema(int sema);
void sfmpvp_ConsumePsc(SfdPly *hn);

int mpegError(sceMpeg *mp, sceMpegCbDataError *cbdata, SfdPly *hn);
int mpegNodata(sceMpeg *mp, sceMpegCbData *cbdata, SfdPly *hn);
int mpegStopDMA(sceMpeg *mp, sceMpegCbData *cbdata, SfdPly *hn);
int mpegRestartDMA(int unused0, int unused1, SfdPly *hn);

/* four MPEG sequence end codes, for the IPU to stop on */
static const char sfmpv_seqend_codes[16] = {0, 0, 1, 0xB7, 0, 0, 1, 0xB7, 0, 0, 1, 0xB7, 0, 0, 1, 0xB7};

int viBufCreate(SfdViBuf *f, void *data, void *tag, int n, SfdViBufTs *ts, int n_ts);
int viBufReset(SfdViBuf *f);
void scTag2(long long *tag, long long addr, long long id, long long qwc);
void viBufBeginPut(SfdViBuf *f, char **first, int *firstSize, char **second, int *secondSize);
int viBufAddDMA(SfdViBuf *f);
void viBufEndPut(SfdViBuf *f, int bytes);
int viBufUnput(SfdViBuf *f, int count);
int viBufStopDMA(SfdViBuf *f);
int viBufRestartDMA(SfdViBuf *f);
int viBufDelete(SfdViBuf *f);
void viBufFlush(SfdViBuf *f);
int sfmpvp_PutVibuf(SfdViBuf *f, const char *src, int len);
void sfmpvp_SaveMpvp(SfdPly *hn);
void sfmpvp_RestoreMpvp(SfdPly *hn);
int copy2area(char *dst0, int size0, char *dst1, int size1, const char *src0, int len0, const char *src1, int len1);

/* The sector of the ring that the DMA address `position` lies in. After the end tag of the chain, which has no data and leads
 * back to the first one, the address stands right behind that tag (a tag has 16 bytes): that is sector 0. */
int getFIFOindex(SfdViBuf *f, int position) {
    if (position == ((f->n * 16 + (unsigned int)f->tag + 16) & 0x0FFFFFFF)) {
        return 0;
    }
    return (position - (int)f->data) / VIBUF_SCT_SIZE;
}

void sfmpvps2_setD3_CHCR(unsigned int chcr) {
    DIntr();
    D_ENABLEW = D_ENABLER | D_ENABLE_CPND;
    D3_CHCR = chcr;
    D_ENABLEW = D_ENABLER & ~D_ENABLE_CPND;
    EIntr();
}

void setD4_CHCR(unsigned int chcr) {
    DIntr();
    D_ENABLEW = D_ENABLER | D_ENABLE_CPND;
    D4_CHCR = chcr;
    D_ENABLEW = D_ENABLER & ~D_ENABLE_CPND;
    EIntr();
}

/* Writes a DMA tag: the count of quadwords in bits 0 to 15, the ID (DMA_TAG_*) in bits 28 to 30, the address from bit 32 on. */
void scTag2(long long *tag, long long addr, long long id, long long qwc) {
    *tag = (addr << 0x20) | ((unsigned long long) (id << 0x20) >> 4) | ((unsigned long long) (qwc << 0x20) >> 0x20);
}

void viBufEndPut(SfdViBuf *f, int bytes) {
    WaitSema(f->sema);
    f->readBytes += bytes;
    f->totalBytes += bytes;
    SignalSema(f->sema);
}

/* Takes back the last count bytes put into the ring; more than the DMA has left there is a fatal error: it stops here. */
int viBufUnput(SfdViBuf *f, int count) {
    WaitSema(f->sema);
    f->readBytes -= count;
    f->totalBytes -= count;
    if (f->readBytes < 0) {
        for (;;) {
        }
    }
    SignalSema(f->sema);
    return count;
}

/* Stops the DMA to and from the IPU and keeps the registers for viBufRestartDMA. The wait is for the IPU's output to be fetched.
 * f->env has them under Sony's names. */
int viBufStopDMA(SfdViBuf *f) {
    WaitSema(f->sema);
    f->isActive = 0;
    setD4_CHCR(D4_CHCR_CHAIN);
    f->env.d4madr = D4_MADR;
    f->env.d4tadr = D4_TADR;
    f->env.d4qwc = D4_QWC;
    f->env.d4chcr = D4_CHCR;
    while (IPU_CTRL & IPU_CTRL_IFC_FP_MASK) {
    }
    sfmpvps2_setD3_CHCR(0);
    f->env.d3madr = D3_MADR;
    f->env.d3qwc = D3_QWC;
    f->env.d3chcr = D3_CHCR;
    f->env.ipubp = IPU_BP;
    f->env.ipuctrl = IPU_CTRL;
    SignalSema(f->sema);
    return 1;
}

/* Stops the DMA to the IPU for good and gives the semaphore back. The memory is the application's. */
int viBufDelete(SfdViBuf *f) {
    setD4_CHCR(D4_CHCR_CHAIN);
    D4_QWC = 0;
    D4_MADR = 0;
    D4_TADR = 0;
    DeleteSema(f->sema);
    return 1;
}

/* The stream has ended. Only whole sectors are queued for the DMA, so the count is rounded up to the end of the sector
 * begun, or of the next one, so that at least four bytes follow the data. */
void viBufFlush(SfdViBuf *f) {
    WaitSema(f->sema);
    f->readBytes = (f->readBytes + VIBUF_SCT_SIZE + 3) / VIBUF_SCT_SIZE * VIBUF_SCT_SIZE;
    SignalSema(f->sema);
}

void SFD_SetSceMpeg(int enable) {
    sfmpvp_scempeg_useflag = enable;
}

int SFMPVP_IsSceMpegUsed(void *sfd) {
    SfdPly *hn = sfd;
    SfdMpv *mpv = hn->trn[SFD_TR_VIDEO].hn.mpv;
    return mpv->ipu.enabled != 0;
}

void SFMPVP_Init(void) {
    if (sfmpvp_scempeg_useflag != 0) {
        sceMpegInit();
        UTY_MemsetByte(&sfmpvp_bkup_buf, 0, sizeof(sceMpeg));
    }
}

/* The state of the IPU's ring in bytes: its size, where the next put writes (*position), where the queued data starts, and how
 * much it holds (*end). */
void SFMPVP_GetViBufInf(SfdPly *hn, int *bytes, int *position, int *start, int *end) {
    SfdMpv *mpv = hn->trn[SFD_TR_VIDEO].hn.mpv;
    SfdViBuf *f = &mpv->ipu.vibuf;
    *bytes = f->buffSize;
    *start = f->dmaStart * VIBUF_SCT_SIZE;
    *position = (((f->dmaStart + f->dmaN) * VIBUF_SCT_SIZE) + f->readBytes) % f->buffSize;
    *end = (f->dmaN * VIBUF_SCT_SIZE) + f->readBytes;
}

/* Makes the IPU decoder of a handle: Sony's libmpeg with its work area, and the video ring (viBuf) in a second area, which holds
 * the 2 KB sectors, their DMA tags and the time stamps, each from a multiple of 64 bytes on. SFD_SetMpvParaTbl has given the two
 * areas; without them both are cut from para.rfb_adr. After a reset libmpeg is not made anew but goes on with its saved state. */
void SFMPVP_Create(void *sfd) {
    SfdPly *hn = sfd;
    SfdMpv *mpv = hn->trn[SFD_TR_VIDEO].hn.mpv;
    SfdMpvPara *para = &mpv->para;
    SfdIpuCtl *ipu = &mpv->ipu;
    sceMpeg *mpeg = &ipu->mpeg;
    sceMpegCbDataError *error = &ipu->error;
    int size;
    int work;
    int vibuf;
    int tag;
    int ts;
    int vibufArea;

    if (sfmpvp_scempeg_useflag == 0) {
        ipu->enabled = 0;
        return;
    }
    size = para->max_width * para->max_height * 9 / 2 + 10240; /* SFMPVP_MPEG_WORK without the 64 bytes for its alignment */
    /* matching construct: the second address through a local, stored in both branches and read again below (natural: without the
     * local, 8 bytes longer; stored once behind the branches, 24 shorter; set as vibuf itself, 16 shorter) */
    if (mpv->rfb.adr[0] == 0) {
        mpv->rfb.adr[0] = ((int)para->rfb_adr + 63) & ~63;
        vibufArea = (mpv->rfb.adr[0] + size + 63) & ~63;
        mpv->rfb.adr[1] = vibufArea;
    } else {
        mpv->rfb.adr[0] = (mpv->rfb.adr[0] + 63) & ~63;
        vibufArea = (mpv->rfb.adr[1] + 63) & ~63;
        mpv->rfb.adr[1] = vibufArea;
    }
    vibuf = mpv->rfb.adr[1];
    work = mpv->rfb.adr[0];
    tag = (vibuf + SFMPVP_VIBUF_NSCT * VIBUF_SCT_SIZE + 63) & ~63;
    ts = (tag + (SFMPVP_VIBUF_NSCT + 1) * sizeof(SfdDmaTag) + 63) & ~63;
    if (SFPLY_GetResetFlg() != 1) {
        sceMpegCreate(mpeg, (unsigned char *)work, size);
        sceMpegAddCallback(mpeg, sceMpegCbError, (sceMpegCallback)mpegError, hn);
        sceMpegAddCallback(mpeg, sceMpegCbNodata, (sceMpegCallback)mpegNodata, hn);
        sceMpegAddCallback(mpeg, sceMpegCbStopDMA, (sceMpegCallback)mpegStopDMA, hn);
        sceMpegAddCallback(mpeg, sceMpegCbRestartDMA, (sceMpegCallback)mpegRestartDMA, hn);
    } else {
        sfmpvp_RestoreMpvp(hn);
    }
    /* the ring starts empty and with its DMA stopped; SFMPVP_DecodeFrmSj starts it for each picture */
    viBufCreate(&ipu->vibuf, (void *)vibuf, (void *)tag, SFMPVP_VIBUF_NSCT, (SfdViBufTs *)ts, SFMPVP_VIBUF_NTS);
    viBufAddDMA(&ipu->vibuf);
    viBufStopDMA(&ipu->vibuf);
    ipu->enabled = 1;
    ipu->tail0 = 0;
    ipu->tail1 = 0;
    ipu->tail2 = 0;
    error->type = (sceMpegCbType)-1;
    error->errMessage = 0;
    ipu->pscNext = 0;
    ipu->pscFound = 0;
    ipu->pscCount = 0;
    ipu->endRequest = 0;
    ipu->endSent = 0;
    ipu->flushed = 0;
    ipu->endcode = 0;
}

char *SFD_GetSceErrMessage(void *sfd) {
    SfdPly *hn = sfd;
    SfdMpv *mpv = hn->trn[SFD_TR_VIDEO].hn.mpv;
    return mpv->ipu.error.errMessage;
}

int mpegError(sceMpeg *mp, sceMpegCbDataError *cbdata, SfdPly *hn) {
    SfdMpv *mpv;
    sfmpvp_cb_error = 1;
    __builtin_memcpy(sfmpvp_dataerror, cbdata, 8);
    mpv = hn->trn[SFD_TR_VIDEO].hn.mpv;
    __builtin_memcpy(&mpv->ipu.error, cbdata, 8);
    SFLIB_SetErr(hn, SFD_ERR_SCEMPEG);
    return 1;
}

int sfmpvp_PutVibuf(SfdViBuf *f, const char *src, int len) {
    char *first;
    int firstSize;
    char *second;
    int secondSize;
    int put;
    viBufBeginPut(f, &first, &firstSize, &second, &secondSize);
    put = copy2area((char *)UNCACHED_TAG((unsigned int)first), firstSize, (char *)UNCACHED_TAG((unsigned int)second), secondSize, src, len, 0, 0);
    viBufEndPut(f, put);
    return put;
}

/* libmpeg's callback for `the IPU has run dry`: queues what was put into the ring since. If there is nothing and a picture is
 * waited for, four end codes are put into the ring and all of it is queued, old data behind them, so that the IPU ends; if it
 * asks again after that, the picture is given up. */
int mpegNodata(sceMpeg *mp, sceMpegCbData *cbdata, SfdPly *hn) {
    SfdMpv *mpv = hn->trn[SFD_TR_VIDEO].hn.mpv;
    SfdIpuCtl *ipu = &mpv->ipu;
    SfdViBuf *f = &mpv->ipu.vibuf;
    if (ipu->endSent == 1) {
        sceMpegGetPictureAbort(&mpv->ipu.mpeg);
        return 1;
    }
    viBufAddDMA(f);
    if (ipu->endRequest != 0 && f->dmaN == 0) {
        ipu->endSent = 1;
        sfmpvp_PutVibuf(f, sfmpv_seqend_codes, sizeof(sfmpv_seqend_codes));
        f->readBytes = f->buffSize;
        viBufAddDMA(f);
    }
    return 1;
}

int mpegStopDMA(sceMpeg *mp, sceMpegCbData *cbdata, SfdPly *hn) {
    SfdMpv *mpv = hn->trn[SFD_TR_VIDEO].hn.mpv;
    viBufStopDMA(&mpv->ipu.vibuf);
    return 1;
}

int mpegRestartDMA(int unused0, int unused1, SfdPly *hn) {
    SfdMpv *mpv = hn->trn[SFD_TR_VIDEO].hn.mpv;
    viBufRestartDMA(&mpv->ipu.vibuf);
    return 1;
}

void SFMPVP_Destroy(void *sfd)
{
    SfdPly *hn = sfd;
    SfdMpv *mpv;
    if (SFMPVP_IsSceMpegUsed(hn)) {
        mpv = hn->trn[SFD_TR_VIDEO].hn.mpv;
        viBufDelete(&mpv->ipu.vibuf);
        if (SFPLY_GetResetFlg() != 1) {
            sceMpegDelete(&mpv->ipu.mpeg);
        } else {
            sceMpegReset(&mpv->ipu.mpeg);
            sfmpvp_SaveMpvp(hn);
        }
    }
}

void sfmpvp_SaveMpvp(SfdPly *hn) {
    SfdMpv *mpv = hn->trn[SFD_TR_VIDEO].hn.mpv;
    UTY_MemcpyByte(&sfmpvp_bkup_buf, &mpv->ipu.mpeg, sizeof(sceMpeg));
}

void sfmpvp_RestoreMpvp(SfdPly *hn) {
    SfdMpv *mpv = hn->trn[SFD_TR_VIDEO].hn.mpv;
    UTY_MemcpyByte(&mpv->ipu.mpeg, &sfmpvp_bkup_buf, sizeof(sceMpeg));
}

int SFMPVP_Put(void *sfd, char *src, int len) {
    SfdPly *hn = sfd;
    SfdMpv *mpv;
    if (SFMPVP_IsSceMpegUsed(hn) == 0) {
        return len;
    }
    mpv = hn->trn[SFD_TR_VIDEO].hn.mpv;
    return sfmpvp_PutVibuf(&mpv->ipu.vibuf, src, len);
}

int SFMPVP_Unput(void *sfd, int count) {
    SfdPly *hn = sfd;
    SfdMpv *mpv;
    if (SFMPVP_IsSceMpegUsed(hn) == 0) {
        return count;
    }
    mpv = hn->trn[SFD_TR_VIDEO].hn.mpv;
    return viBufUnput(&mpv->ipu.vibuf, count);
}

void SFMPVP_Flush(void *sfd, int endcode) {
    SfdPly *hn = sfd;
    SfdMpv *mpv = hn->trn[SFD_TR_VIDEO].hn.mpv;
    SfdIpuCtl *ipu = &mpv->ipu;
    if (ipu->flushed != 1) {
        viBufFlush(&mpv->ipu.vibuf);
        ipu->flushed = 1;
        ipu->endcode = endcode;
    }
}

/* Copies the bytes of src0 and src1 behind one another into dst0, and what does not fit there into dst1. Returns the bytes
 * copied, 0 when both areas together are too small. */
int copy2area(char *dst0, int size0, char *dst1, int size1, const char *src0, int len0, const char *src1, int len1) {
    int total = len0 + len1;
    int copied = 0;
    if (size0 + size1 >= total) {
        if (len0 >= size0) {
            memcpy(dst0, src0, size0);
            memcpy(dst1, src0 + size0, len0 - size0);
            memcpy(dst1 + len0 - size0, src1, len1);
        } else {
            int room = size0 - len0;
            if (len1 >= room) {
                memcpy(dst0, src0, len0);
                memcpy(dst0 + len0, src1, room);
                memcpy(dst1, src1 + size0 - len0, len1 - room);
            } else {
                memcpy(dst0, src0, len0);
                memcpy(dst0 + len0, src1, len1);
            }
        }
        copied = total;
    }
    return copied;
}

/* Decodes the next picture into frm->dst. The stream is there twice: in the handle's ring sj, where MPV reads the headers, and
 * in the ring of the IPU. libmpeg decodes from the latter, with the DMA running only for that time, and MPV steps over the
 * picture in sj. If the ring ran dry on the way, mpegNodata has ended the picture with end codes: then it counts as repaired. */
int SFMPVP_DecodeFrmSj(MpvHn *dec, SjObj *sj, SfdFrmPara *frm, SfdPly *hn) {
    SfdMpv *mpv;
    SfdViBuf *f;
    SfdIpuCtl *ipu;
    SfdMpvPara *para;
    int result;
    int mbs;
    int bufFmt;

    if (SFMPVP_IsSceMpegUsed(hn) == 0) {
        return MPV_DecodeFrmSj(dec, sj, frm);
    }
    mpv = hn->trn[SFD_TR_VIDEO].hn.mpv;
    result = MPV_SkipFrmSj(dec, sj);
    f = &mpv->ipu.vibuf;
    ipu = &mpv->ipu;
    para = &mpv->para;
    viBufRestartDMA(f);
    viBufAddDMA(f);
    bufFmt = hn->cre.bufFmt;
    ipu->endRequest = 1;
    mbs = (para->max_width / 16) * (para->max_height / 16);
    if (bufFmt == SFD_BUFFMT_MB_ARGB8888) {
        sceMpegGetPicture(&mpv->ipu.mpeg, (unsigned int)frm->dst, mbs);
    } else {
        sceMpegGetPictureRAW8(&mpv->ipu.mpeg, (unsigned int)frm->dst, mbs);
    }
    ipu->endRequest = 0;
    viBufStopDMA(&ipu->vibuf);
    sfmpvp_ConsumePsc(hn);
    return ipu->endSent ? MPV_ERR_DATA_RECOVERED : result;
}

int SFMPVP_GetFrameCount(void *sfd) {
    SfdPly *hn = sfd;
    SfdMpv *mpv = hn->trn[SFD_TR_VIDEO].hn.mpv;
    return mpv->ipu.mpeg.frameCount;
}

void SFMPVP_SearchPsc(void *sfd, unsigned char *data, int size) {
    SfdPly *hn = sfd;
    SfdMpv *mpv = hn->trn[SFD_TR_VIDEO].hn.mpv;
    SfdIpuCtl *ipu = &mpv->ipu;
    unsigned char win[6];
    unsigned char *hit;
    int endcode = 0;
    int i = 0;
    int skip;
    ipu->pscCount += ipu->pscNext;
    ipu->pscNext = ipu->pscFound;
    ipu->pscFound = 0;
    win[0] = ipu->tail0;
    win[1] = ipu->tail1;
    win[2] = ipu->tail2;
    win[3] = data[0];
    win[4] = data[1];
    win[5] = data[2];
    while (i < (size < 4 ? size : 3)) {
        if (win[i] == 0 && win[i + 1] == 0 && win[i + 2] == 1) {
            if (win[i + 3] == 0) {
                ipu->pscFound++;
                break;
            }
            if (win[i + 3] == 0xB7) { /* sequence end */
                endcode = 1;
                break;
            }
        }
        i++;
    }
    if (size < 3) {
        ipu->tail0 = win[size];
        ipu->tail1 = win[size + 1];
        ipu->tail2 = win[size + 2];
    } else {
        ipu->tail0 = data[size - 3];
        ipu->tail1 = data[size - 2];
        ipu->tail2 = data[size - 1];
    }
    while (size >= 4) {
        hit = MPV_SearchDelim(data, size, MPV_DLM_PIC | MPV_DLM_END);
        if (hit == 0) {
            break;
        }
        if (MPV_CheckDelim(hit) & MPV_DLM_PIC) {
            ipu->pscFound++;
        } else {
            endcode = 1;
        }
        hit += 4;
        skip = hit - data;
        data = hit;
        size -= skip;
    }
    if (endcode == 1 && SFCON_IsEndcodeSkip(hn) == 0 && SFCON_IsVideoEndcodeSkip(hn) == 0) {
        SFMPVP_Flush(hn, 1);
    }
}

void sfmpvp_ConsumePsc(SfdPly *hn) {
    SfdMpv *mpv = hn->trn[SFD_TR_VIDEO].hn.mpv;
    SfdIpuCtl *ipu = &mpv->ipu;
    ipu->pscCount--;
}

/* Whether the next picture can be decoded: three picture start codes were counted in the ring, so that the picture and the one
 * after it are complete, or nothing more comes after an end code. A guess why it is three and not two: a picture can come as two
 * fields, each with a start code of its own. */
int SFMPVP_IsPscEnough(void *sfd) {
    SfdPly *hn = sfd;
    SfdMpv *mpv;
    SfdIpuCtl *ipu;
    if (SFMPVP_IsSceMpegUsed(hn) == 0) {
        return 1;
    }
    mpv = hn->trn[SFD_TR_VIDEO].hn.mpv;
    ipu = &mpv->ipu;
    if (ipu->endcode == 1) {
        return 1;
    }
    if (ipu->pscCount < 3) return 0; /* picture start codes */
    return 1;
}

sceMpeg *SFMPVP_GetSceMpegHn(SfdPly *hn) {
    SfdMpv *mpv = hn->trn[SFD_TR_VIDEO].hn.mpv;
    return &mpv->ipu.mpeg;
}

int SFMPVP_GetSizeSceMpegHn(void) {
    return sizeof(sceMpeg);
}

/* Makes the ring over n sectors of data, with n + 1 DMA tags and n_ts time stamps. The tags are written past the CPU's cache. */
int viBufCreate(SfdViBuf *f, void *data, void *tag, int n, SfdViBufTs *ts, int n_ts) {
    struct SemaParam param;

    f->data = data;
    f->tag = (SfdDmaTag *)UNCACHED_TAG((unsigned int)tag);
    f->n = n;
    f->buffSize = n * VIBUF_SCT_SIZE;
    f->ts = ts;
    f->n_ts = n_ts;
    param.initCount = 1;
    param.maxCount = 1;
    f->sema = CreateSema(&param);
    viBufReset(f);
    f->totalBytes = 0;
    return 1;
}

int viBufReset(SfdViBuf *f) {
    int i;

    f->dmaStart = 0;
    f->dmaN = 0;
    f->readBytes = 0;
    f->isActive = 1;
    f->count_ts = 0;
    f->wt_ts = 0;
    for (i = 0; i < f->n_ts; i++) {
        f->ts[i].pts = -1;
        f->ts[i].dts = -1;
        f->ts[i].pos = 0;
        f->ts[i].len = 0;
    }
    for (i = 0; i < f->n; i++) {
        scTag2((long long *)(f->tag + i), DMA_ADDR(i * VIBUF_SCT_SIZE + (unsigned int)f->data), DMA_TAG_REF, VIBUF_SCT_QWC);
    }
    scTag2((long long *)(f->tag + i), DMA_ADDR(f->tag), DMA_TAG_NEXT, 0);
    D4_QWC = 0;
    D4_MADR = DMA_ADDR(f->data);
    D4_TADR = DMA_ADDR(f->tag);
    setD4_CHCR(D4_CHCR_CHAIN);
    return 1;
}

void viBufBeginPut(SfdViBuf *f, char **first, int *firstSize, char **second, int *secondSize) {
    int put;
    int room;
    int end;
    int free;

    WaitSema(f->sema);
    end = (f->dmaStart + f->dmaN) * VIBUF_SCT_SIZE;
    free = (f->n - 2 - f->dmaN) * VIBUF_SCT_SIZE;
    put = (end + f->readBytes) % f->buffSize;
    room = free - f->readBytes;
    if (f->buffSize - put >= room) {
        *first = (char *)f->data + put;
        *firstSize = room;
        *second = 0;
        *secondSize = 0;
    } else {
        *first = (char *)f->data + put;
        *firstSize = f->buffSize - put;
        *second = (char *)f->data;
        *secondSize = room - (f->buffSize - put);
    }
    SignalSema(f->sema);
}

int viBufAddDMA(SfdViBuf *f) {
    int i;
    int index;
    int id;
    int last;
    unsigned int d4chcr;
    int isNewData = 0;
    int consume;
    int readStart;
    int readN;

    WaitSema(f->sema);
    if (!f->isActive) {
        SignalSema(f->sema);
        return 0;
    }
    setD4_CHCR(D4_CHCR_CHAIN);
    d4chcr = D4_CHCR;
    index = getFIFOindex(f, D4_MADR);
    consume = (index + f->n - f->dmaStart) % f->n;
    f->dmaStart = (f->dmaStart + consume) % f->n;
    f->dmaN -= consume;
    readStart = (f->dmaStart + f->dmaN) % f->n;
    readN = f->readBytes / VIBUF_SCT_SIZE;
    f->readBytes %= VIBUF_SCT_SIZE;
    if (readN > 0) {
        last = (f->dmaStart + f->dmaN - 1 + f->n) % f->n;
        scTag2((long long *)(f->tag + last), (int)((char *)f->data + VIBUF_SCT_SIZE * last), DMA_TAG_REF, VIBUF_SCT_QWC);
        isNewData = 1;
    }
    index = readStart;
    for (i = 0; i < readN; i++) {
        id = (i == readN - 1) ? DMA_TAG_REFE : DMA_TAG_REF;
        scTag2((long long *)(f->tag + index), (int)((char *)f->data + VIBUF_SCT_SIZE * index), id, VIBUF_SCT_QWC);
        index = (index + 1) % f->n;
    }
    f->dmaN += readN;
    if (f->dmaN) {
        if (isNewData) {
            d4chcr = (d4chcr & 0x0FFFFFFF) | (DMA_TAG_REF << 28);
        }
        setD4_CHCR(d4chcr | D_CHCR_STR);
    }
    SignalSema(f->sema);
    return 1;
}

/* Starts the DMA again after viBufStopDMA. The IPU had fetched data it did not use yet: fp quadwords inside it and ifc in its
 * input FIFO, and of the first of them bp bits are used up. What it held is lost, so the DMA goes back by those quadwords and
 * the IPU is told to skip the bits. That address can lie in the sector before the one the DMA had reached: then the transfer
 * begins with the rest of that sector, goes on with the tag of the next, and the sector counts as queued again. Sector 0's
 * predecessor is the last of the ring. */
int viBufRestartDMA(SfdViBuf *f) {
    int bp;
    int fp;
    int ifc;
    unsigned int madr;
    unsigned int qwc;
    unsigned int tadr;
    unsigned int chcr;
    int index;
    int indexPrev;
    int id;

    WaitSema(f->sema);
    /* the register IPU_BP: BP in bits 0 to 6, IFC in bits 8 to 11, FP in bits 16 and 17 */
    bp = f->env.ipubp & 0x7F;
    fp = (f->env.ipubp >> 16) & 0x3;
    ifc = (f->env.ipubp >> 8) & 0xF;
    /* back by what the IPU still held; a quadword is 16 bytes */
    madr = f->env.d4madr - ((fp + ifc) << 4);
    qwc = f->env.d4qwc + (fp + ifc);
    tadr = f->env.d4tadr;
    chcr = f->env.d4chcr | D_CHCR_STR;
    if (madr < (unsigned int)f->data) { /* in front of the ring: that is the end of its last sector */
        qwc = ((unsigned int)f->data - madr) >> 4;
        madr += (unsigned int)(f->n * VIBUF_SCT_SIZE);
        tadr = DMA_ADDR(f->tag);
        /* what D4_CHCR held of the last tag, with its ID in bits 28 to 30, is made to fit the rest of the sector */
        id = (f->env.d4madr == (unsigned int)f->data
              || f->env.d4madr == (unsigned int)f->data + VIBUF_SCT_SIZE * f->n) ? DMA_TAG_REFE : DMA_TAG_REF;
        chcr = (f->env.d4chcr & 0x0FFFFFFF) | (id << 28) | D_CHCR_STR;
        /* asks whether sector 0 is among the queued ones; the other branch asks for the sector before */
        if (!(0 <= (0 + f->n - f->dmaStart) % f->n
              && (0 + f->n - f->dmaStart) % f->n < f->dmaN)) {
            f->dmaStart = f->n - 1;
            f->dmaN++;
        }
    } else if ((index = getFIFOindex(f, f->env.d4madr)) != (indexPrev = getFIFOindex(f, madr))) { /* in the sector before */
        tadr = DMA_ADDR(index * 16 + (unsigned int)f->tag);
        qwc = ((unsigned int)f->data + VIBUF_SCT_SIZE * index - madr) >> 4;
        id = ((unsigned int)f->data + (f->env.d4madr - (unsigned int)f->data) % (VIBUF_SCT_SIZE * f->n)
              == (unsigned int)f->data + VIBUF_SCT_SIZE * ((f->dmaStart + f->dmaN) % f->n)) ? DMA_TAG_REFE : DMA_TAG_REF;
        chcr = (f->env.d4chcr & 0x0FFFFFFF) | (id << 28) | D_CHCR_STR;
        if (!(0 <= (indexPrev + f->n - f->dmaStart) % f->n
              && (indexPrev + f->n - f->dmaStart) % f->n < f->dmaN)) {
            f->dmaStart = indexPrev;
            f->dmaN++;
        }
    }
    /* the pictures' DMA, out of the IPU, goes on where it was */
    if (f->env.d3madr != 0 && f->env.d3qwc != 0) {
        D3_MADR = f->env.d3madr;
        D3_QWC = f->env.d3qwc;
        sfmpvps2_setD3_CHCR(f->env.d3chcr | D_CHCR_STR);
    }
    while ((int)IPU_CTRL < 0) { /* busy */
    }
    IPU_CMD = bp; /* the command BCLR: empty the input FIFO and skip so many bits of what comes */
    while ((int)IPU_CTRL < 0) { /* busy */
    }
    D4_MADR = madr;
    D4_TADR = tadr;
    D4_QWC = qwc;
    if (f->dmaN != 0) {
        setD4_CHCR(chcr);
    }
    IPU_CTRL = f->env.ipuctrl;
    f->isActive = 1;
    SignalSema(f->sema);
    return 1;
}
