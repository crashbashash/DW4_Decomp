/* MWSFCRE: makes and destroys the players of MWSFD: the sizes of all work areas, their allocation, the SFD handle and the parts
 * around it. mwPlyGetHdrInf, for looking at a file before a player is made, is here too. */
#include "dw4/cri/cri_mwsfd.h"
#include "dw4/cri/sj.h"
#include <string.h>
#include "dw4/cri/sfd.h"
#include "dw4/cri/sfdmods.h"
#include "dw4/cri/lsc.h"
#include "dw4/cri/sfmpv.h"
#include "dw4/cri/mpv.h"

#define MWSFD_MALLOC_MAX 32
#define MWSFD_ADDINF_BUF_SIZE 0x20000
#define PICUSR_BUF_SIZE 2048         /* picture user data: the first 64 bytes keep the last picture's */
#define PICUSR_UNIT 64
#define WORK_ALIGN 64
#define SECTOR_SIZE 2048             /* of the disc */
#define SECOND_NSCT(bps) ((bps) / (SECTOR_SIZE * 8))    /* the sectors a stream of so many bits per second has in one */

/* the audio's part of the work: the ring of the packets, ADXT's input ring and ADXT's work */
#define AUDIO_RING_SIZE 24012
#define ADXT_IBUF_SIZE (AUDIO_RING_SIZE + 288 + 32)
#define ADXT_WORK_SIZE 33216

/* the two work areas of the PS2 decoder (sfmpv.h) */
typedef struct MwsfdFrmBufs {
    void *mpeg;
    void *vibuf;
} MwsfdFrmBufs;

static const SfdTrnConfig mwsfd_sfdmps_trncfg = {
    {SFD_tr_in_mem, SFD_tr_sd_mps, SFD_tr_vd_mpv, SFD_tr_ad_adxt, 0, 0, SFD_tr_vo_manu, SFD_tr_ao_auto_p, SFD_tr_uo}
};
static const SfdTrnConfig mwsfd_sfdmpv_trncfg = {
    {SFD_tr_in_mem, 0, SFD_tr_vd_mpv, 0, 0, 0, SFD_tr_vo_manu, 0, 0}
};
static const SfdTrnConfig mwsfd_vonlysfd_trncfg = {
    {SFD_tr_in_mem, SFD_tr_sd_mps, SFD_tr_vd_mpv, 0, 0, 0, SFD_tr_vo_manu, 0, SFD_tr_uo}
};

static MwsfdPlyVtbl mwsfd_if = {
    {0},
    mwSfdVsync,
    mwSfdExecSvrHndl,
    mwSfdDestroy,
    mwSfdStartFname,
    mwSfdStop,
    mwSfdGetStat,
    mwSfdGetTime,
    mwSfdPause,
    mwSfdSetOutVol,
    mwSfdGetOutVol,
    mwSfdSetOutPan,
    mwSfdGetOutPan,
    mwSfdStartSj,
    mwSfdStartMem
};

/* the creation parameters for each kind of file; mwsfcre_CreateSfd replaces all sizes */
static SfdCrePrm mwsfd_sfdmps_crepara = {
    .trnConfig = &mwsfd_sfdmps_trncfg,
    .bufSize = {[SFD_BUF_SYSTEM] = 0x10000, [SFD_BUF_VIDEO] = 0x50800, [SFD_BUF_AUDIO] = 0x12000},
    .unit = SECTOR_SIZE,
    .nfrm = 3,
    .bufFmt = SFD_BUFFMT_MB_ARGB8888
};
static SfdCrePrm mwsfd_sfdmpv_crepara = {
    .trnConfig = &mwsfd_sfdmpv_trncfg,
    .bufSize = {[SFD_BUF_SYSTEM] = 0x10000, [SFD_BUF_VIDEO] = 0x50800, [SFD_BUF_AUDIO] = 0x12000},
    .unit = SECTOR_SIZE,
    .nfrm = 3,
    .bufFmt = SFD_BUFFMT_MB_ARGB8888
};
static SfdCrePrm mwsfd_vonlysfd_crepara = {
    .trnConfig = &mwsfd_vonlysfd_trncfg,
    .bufSize = {[SFD_BUF_SYSTEM] = 0x10000, [SFD_BUF_VIDEO] = 0x50800, [SFD_BUF_AUDIO] = 0x12000},
    .unit = SECTOR_SIZE,
    .nfrm = 3,
    .bufFmt = SFD_BUFFMT_MB_ARGB8888
};
static SfdMpvPara mwsfd_mpvpara = {192, 240, 352, 480, 0, 352, 480, 4, 0};
static SfdAdxCfg mwsfd_adxtpara = {AUDIO_RING_SIZE, 288, 0, 2, 48000, ADXT_WORK_SIZE, 0};
static int mwsfd_packsize = SECTOR_SIZE;
static int mwsfdcre_bufnum = 0;     /* mwPlySetFrmBuf: the application's buffers for all players, 0 for none */
static int mwsfdcre_bufsize = 0;

/* the buffer sizes mwsfcre_CreateSfd works out for the player being made */
static unsigned int mwsfd_sisjadr; /* the input ring's start, aligned to 64 bytes */
static int sjb;                    /* the input ring (the file SJ) */
static int sib;                    /* the system stream input */
static int vib;                    /* the video stream input */
static int aib;                    /* the audio stream input */
static int rfb;                    /* the decoder's two work areas */
static int tab;                    /* the decoded frames */
static int adxwk;                  /* the ADXT work */
static int adxibuf;                /* the ADXT input ring */
static void *mwsfdcre_bufptr[SFMPV_NFRM];

void *mwsfcre_CreateSfd(MwsfdPly *ply, MwsfdCreInf *cprm);
int mwsfcre_IsUseAdxt(unsigned int type);
void mwsfcre_SetupPicUsrDat(MwsfdPly *ply, char *buf, int bufsize, int unit);
int mwsfcre_CheckCprm(MwsfdCreInf *cprm);
int mwsfcre_IsOkUsrMalloc(MwsfdCreInf *cprm);
void mwsfcre_InitMemMng(MwsfdPly *ply, MwsfdCreInf *cprm);
int mwsfcre_MallocCompoWork(MwsfdPly *ply);
int mwsfcre_ConvBufFmtFromMwsfd(int format);

int mwPlyCalcWorkSfd(MwsfdCreInf *cprm);
int mwPlyCalcWorkCompo(MwsfdCreInf *cprm);
void *MWSFD_Malloc(MwsfdPly *ply, int size);
void *mwsfcre_OrgMalloc(MwsfdPly *ply, int size);
void *mwsfcre_UsrMalloc(int size);
int mwsfcre_IncMallocCnt(MwsfdPly *ply);
int mwsfcre_DecMallocCnt(MwsfdPly *ply);
int mwsfcre_GetMallocCnt(MwsfdPly *ply);
void mwsfcre_OrgFree(MwsfdPly *ply, void *ptr);
void mwsfcre_UsrFree(void *ptr);
void mwsfcre_AllFree(MwsfdPly *ply);
int mwsfcre_DecideFtypeByHdrInf(SfdAnaInf *inf);
int mwsfdcre_IsPlayableByHdrInf(MwsfdHdrInf *hdr);

/* The sizes of the input ring, of the system, video and audio rings behind it, and of ADXT's two areas. The rings hold a second
 * of the stream (for each file read at the same time) and half a second of video. SFD reads the system stream
 * from the input ring directly: sib is 0. */
void mwsfcre_CalcWorkStmBuf(MwsfdCreInf *cprm, int *sjb, int *sib, int *vib, int *aib, int *adxibuf, int *adxwk) {
    int nstm = cprm->maxStm;
    int maxBps;

    if (nstm <= 0)
        nstm = 1;
    maxBps = cprm->maxBps;
    if (cprm->type == MWSFD_FTYPE_MPV) {
        *sjb = SECOND_NSCT(maxBps) * nstm * SECTOR_SIZE;
        *sib = 0;
        *vib = 0;
        *aib = 0;
        *adxibuf = 0;
        *adxwk = 0;
    } else if (cprm->type == MWSFD_FTYPE_VONLYSFD) {
        *sjb = SECOND_NSCT(maxBps) * nstm * SECTOR_SIZE;
        *sib = 0;
        *vib = SECOND_NSCT(maxBps) * (SECTOR_SIZE / 2) + SECTOR_SIZE;
        *aib = 0;
        *adxibuf = 0;
        *adxwk = 0;
    } else {
        *sjb = SECOND_NSCT(maxBps) * nstm * SECTOR_SIZE;
        *sib = 0;
        *vib = SECOND_NSCT(maxBps) * (SECTOR_SIZE / 2) + SECTOR_SIZE;
        *aib = AUDIO_RING_SIZE;
        *adxibuf = ADXT_IBUF_SIZE;
        *adxwk = ADXT_WORK_SIZE;
    }
}

/* the picture size, and the chroma plane's: half the width rounded up to 32, half the height */
void mwsfcre_CalcFrmRes(MwsfdCreInf *cprm, int *width, int *height, int *halfWidth, int *halfHeight) {
    int w = cprm->maxWidth;
    int h = cprm->maxHeight;

    *halfWidth = (w / 2 + 31) / 32 * 32;
    *halfHeight = h / 2;
    *width = w;
    *height = h;
}

/* The bytes of the decoder's two work areas (rfb), and of all frames (tab), each with 64 for its alignment; 0 with the
 * application's buffers. */
void mwsfcre_CalcWorkFrmBuf(MwsfdCreInf *cprm, int *rfb, int *tab) {
    int width;
    int height;
    int halfWidth;
    int halfHeight;
    int nfrm;
    int fmt;
    int mbWidth;
    int mbHeight;
    int size;

    if (mwsfdcre_bufnum != 0) {
        *rfb = 0;
        *tab = 0;
        return;
    }
    nfrm = cprm->nfrmPoolWk;
    mwsfcre_CalcFrmRes(cprm, &width, &height, &halfWidth, &halfHeight);
    fmt = mwsfcre_ConvBufFmtFromMwsfd(cprm->bufFmt);
    *rfb = SFMPVP_MPEG_WORK(width, height) + SFMPVP_VIBUF_WORK;
    mbWidth = width / 16;
    mbHeight = height / 16;
    if (fmt == SFD_BUFFMT_MB_ARGB8888) {
        size = nfrm * (mbWidth * mbHeight * SFD_MB_ARGB8888_SIZE + 64);
    } else {
        size = nfrm * (mbWidth * mbHeight * SFD_MB_YCC420_SIZE + 64);
    }
    *tab = size;
}

/* MWSFD_BUFFMT_* as SfdBufFmt. */
int mwsfcre_ConvBufFmtFromMwsfd(int format) {
    int result;

    if (format == MWSFD_BUFFMT_MB_YCC420) {
        result = SFD_BUFFMT_MB_YCC420;
    } else if (format == MWSFD_BUFFMT_DEFAULT) {
        result = SFD_BUFFMT_MB_ARGB8888;
    } else if (format == MWSFD_BUFFMT_MB_ARGB8888) {
        result = SFD_BUFFMT_MB_ARGB8888;
    } else if (format == MWSFD_BUFFMT_PLN_YCC420) {
        result = SFD_BUFFMT_PLN_YCC420;
    } else {
        MWSFSVM_Error("E206011: MwsfdCrePrm: illigal buffmt.");
        result = SFD_BUFFMT_PLN_YCC420;
    }
    return result;
}

/* matching construct: without the loop around it the second constant is loaded before the first store (natural: 3 words differ) */
#define SET_SIZE(p, v) do { *(p) = (v); } while (0)

/* The work of the SFD handle, and an area that is allocated and never used. */
int mwsfcre_CalcWorkHn(MwsfdCreInf *cprm, int *hnsize, int *spare) {
    SET_SIZE(hnsize, 0x4000);
    SET_SIZE(spare, 0x700);
    return *hnsize + *spare;
}

/* the file name kept for a restart */
int mwsfcre_CalcWorkFname(void) {
    return 256;
}

/* The memory a player with these parameters needs, the sum of all that mwsfcre_CreateSfd allocates: the rings of the system
 * stream (sib), the video (vib) and the audio (aib), the ring the file is read into (sjb), ADXT's input ring and work, the
 * decoder's areas (rfb) and frames (tab), the SFD handle, the file's name and the pictures' user data. The rings need WORK_ALIGN
 * bytes more for their alignment, twice. */
int mwPlyCalcWorkSfd(MwsfdCreInf *cprm) {
    int sjb, sib, vib, aib, adxibuf, adxwk;
    int rfb, tab;
    int hnsize, spare;
    int hn, fname;
    int input, frames, size;

    mwsfcre_CalcWorkStmBuf(cprm, &sjb, &sib, &vib, &aib, &adxibuf, &adxwk);
    mwsfcre_CalcWorkFrmBuf(cprm, &rfb, &tab);
    hn = mwsfcre_CalcWorkHn(cprm, &hnsize, &spare);
    fname = mwsfcre_CalcWorkFname();
    /* matching construct: the sizes added in one expression give another order of additions (natural: 22 words differ) */
    input = sjb + adxibuf;
    frames = rfb + WORK_ALIGN;
    frames += tab + adxwk;
    size = sib + vib + aib;
    size += WORK_ALIGN;
    size += hn;
    size += input;
    size += frames;
    size += fname;
    return size + PICUSR_BUF_SIZE;
}

/* The work of SFX and the ring of the additional information. */
int mwPlyCalcWorkCompo(MwsfdCreInf *cprm) {
    int size = MWSFSFX_CalcHnWorkSiz(cprm->maxWidth, cprm->maxHeight);

    if (MWSFTAG_IsUseAinfSj(cprm) == 1) {
        size += MWSFD_ADDINF_BUF_SIZE;
    }
    return size;
}

/* no function reads it */
const char mwsfcre_err_hnctrl_short[] = "E301091: Internal Error: sfd_hnctrl_work is short.";

int mwPlyCalcWorkCprmSfd(MwsfdCreInf *cprm) {
    int size;

    if (cprm == 0) {
        MWSFSVM_Error("E1122613 mwPlyCalcWorkCprmSfd: cprm is NULL.");
        return 0;
    }
    size = mwPlyCalcWorkSfd(cprm);
    return size + mwPlyCalcWorkCompo(cprm);
}

/* Gives buffers of the application to all players made after this: two for the decoder, then one for each frame. */
void mwPlySetFrmBuf(int num, int size, void **bufs) {
    int i;

    mwsfdcre_bufnum = num;
    mwsfdcre_bufsize = size;
    for (i = 0; i < num; i++)
        mwsfdcre_bufptr[i] = bufs[i];
}

/* Tells SFD which stream joint to read from, and where its memory is. */
void MWSFCRE_SetSupplySj(MwsfdPly *ply) {
    SjObj *sj = ply->sj;
    void *sfd = ply->sfd;
    SfdSupplyPrm prm;

    if (sj == 0) {
        return;
    }
    if (sj == ply->memSj) {
        prm.kind = SFD_SUPPLY_MEM;
        prm.sj = sj;
        prm.buf = ply->memBuf;
        prm.size = ply->memSize;
        prm.xsize = 0;
        prm.rsv = 0;
    } else if (sj == ply->defSj) {
        prm.kind = SFD_SUPPLY_INPUT_RING;
        prm.sj = sj;
        prm.buf = ply->inputBuf;
        prm.size = ply->inputBufSize;
        prm.xsize = ply->inputXSize;
        prm.rsv = 0;
    } else {
        prm.kind = ply->srcType;
        prm.sj = sj;
        prm.buf = ply->srcBuf;
        prm.size = ply->srcSize;
        prm.xsize = ply->srcXSize;
        prm.rsv = 0;
    }
    if (SFD_SetSupplySj(sfd, &prm) != 0) {
        MWSFLIB_SetErrCode(MWSFD_ERR_SFD_SUPPLY);
        MWSFSVM_Error("E20010703B MWSFCRE_SetSupplySj: ");
    }
}

/* The decoder's two work areas, libmpeg's and the IPU ring's (size[0] and size[1]); -1 when one is missing. With buffers from
 * the application (mwPlySetFrmBuf) they are its first two, which must be large enough. */
int mwsfcre_MallocRfb(MwsfdPly *ply, MwsfdCreInf *cprm, MwsfdFrmBufs *bufs) {
    int ret = 0;
    int size[2];
    void *mpeg;
    void *vibuf;

    size[1] = SFMPVP_VIBUF_WORK;
    size[0] = SFMPVP_MPEG_WORK(cprm->maxWidth, cprm->maxHeight);
    if (mwsfdcre_bufnum != 0) {
        if (mwsfdcre_bufnum < 2 || mwsfdcre_bufsize < size[0] || mwsfdcre_bufsize < size[1]) {
            bufs->mpeg = 0;
            ret = -1;
            bufs->vibuf = 0;
        } else {
            mpeg = mwsfdcre_bufptr[0];
            vibuf = mwsfdcre_bufptr[1];
            bufs->vibuf = vibuf;
            bufs->mpeg = mpeg;
        }
    } else {
        bufs->mpeg = MWSFD_Malloc(ply, size[0]);
        bufs->vibuf = MWSFD_Malloc(ply, size[1]);
    }
    if (bufs->mpeg == 0 || bufs->vibuf == 0)
        ret = -1;
    return ret;
}

/* The frame buffers; -1 when one is missing. The application's (mwPlySetFrmBuf) are used from the third on: the first two are
 * the decoder's. */
int mwsfcre_MallocTab(MwsfdPly *ply, MwsfdCreInf *cprm, void **frm) {
    int ret = 0;
    int width = cprm->maxWidth;
    int height = cprm->maxHeight;
    int mbWidth;
    int mbHeight;
    int fmt;
    int nfrm;
    int size;
    int i;

    nfrm = cprm->nfrmPoolWk;
    fmt = mwsfcre_ConvBufFmtFromMwsfd(cprm->bufFmt);
    mbWidth = width / 16;
    mbHeight = height / 16;
    size = SFD_FRM_SIZE(fmt, mbWidth, mbHeight);
    if (mwsfdcre_bufnum != 0) {
        if (mwsfdcre_bufnum < nfrm + 2 || mwsfdcre_bufsize < size) {
            ret = -1;
        } else {
            for (i = 0; i < nfrm; i++) {
                frm[i] = mwsfdcre_bufptr[i + 2];
                if (frm[i] == 0) {
                    ret = -1;
                }
            }
        }
    } else {
        for (i = 0; i < nfrm; i++) {
            frm[i] = MWSFD_Malloc(ply, size);
            if (frm[i] == 0) {
                ret = -1;
            }
        }
    }
    return ret;
}

/* Creates the player's SFD handle with all its buffers: works out their sizes, allocates them, fills SFD's creation parameters
 * for the kind of file (movie with sound, MPEG video alone, movie without sound) and calls SFD_Create. 0 when memory is short or
 * SFD refuses. */
void *mwsfcre_CreateSfd(MwsfdPly *ply, MwsfdCreInf *cprm) {
    void *stmbuf_p;
    void *picusr_p;
    int type = cprm->type;
    void *adxibuf_p;
    void *adxwk_p;
    int nfrm = cprm->nfrmPoolWk;
    int width = cprm->maxWidth;
    int height = cprm->maxHeight;
    SfdCrePrm crepara;
    MwsfdFrmBufs rfbbuf;
    void *frmtbl[SFMPV_NFRM];
    int hnwksiz;
    int sparesiz;
    int rfbWidth;
    int rfbHeight;
    int cwidth;
    int cheight;
    void *sjbuf_p;
    int rfbret;
    int frmret;
    void *hnwork_p;
    void *spare_p;
    int fnamesiz;
    void *fname_p;
    int fmt;
    void *sfd;

    /* the sizes: sjb the ring the file is read into, sib, vib and aib SFD's rings for the system stream, the video and the audio */
    mwsfcre_CalcWorkStmBuf(cprm, &sjb, &sib, &vib, &aib, &adxibuf, &adxwk);
    mwsfcre_CalcWorkFrmBuf(cprm, &rfb, &tab);
    mwsfcre_CalcWorkHn(cprm, &hnwksiz, &sparesiz);
    fnamesiz = mwsfcre_CalcWorkFname();
    /* matching construct: the three sizes added in any plain order load their addresses differently (natural: 14 words differ) */
    stmbuf_p = MWSFD_Malloc(ply, sib + (vib + aib + WORK_ALIGN));
    sjbuf_p = MWSFD_Malloc(ply, sjb + WORK_ALIGN);
    rfbret = mwsfcre_MallocRfb(ply, cprm, &rfbbuf);
    frmret = mwsfcre_MallocTab(ply, cprm, frmtbl);
    if (mwsfcre_IsUseAdxt(type) == 1) {
        adxibuf_p = MWSFD_Malloc(ply, adxibuf);
        adxwk_p = MWSFD_Malloc(ply, adxwk);
    } else {
        adxibuf_p = 0;
        adxwk_p = 0;
    }
    picusr_p = MWSFD_Malloc(ply, PICUSR_BUF_SIZE);
    hnwork_p = MWSFD_Malloc(ply, hnwksiz);
    spare_p = MWSFD_Malloc(ply, sparesiz);
    fname_p = MWSFD_Malloc(ply, fnamesiz);
    /* rfbret and frmret are not 0 when one of their buffers is missing */
    if (stmbuf_p == 0 || sjbuf_p == 0 || rfbret != 0 || frmret != 0 || picusr_p == 0 || hnwork_p == 0 || fname_p == 0 ||
        spare_p == 0) {
        MWSFSVM_Error("E2053002: not enough work");
        mwsfcre_AllFree(ply);
        return 0;
    }
    if (mwsfcre_IsUseAdxt(type) == 1) {
        if (adxibuf_p == 0 || adxwk_p == 0) {
            MWSFSVM_Error("E4041301: not enough work");
            mwsfcre_AllFree(ply);
            return 0;
        }
    }
    mwsfd_sisjadr = ((unsigned int)sjbuf_p + 63) & ~63;
    /* what the video and the audio decoder get */
    mwsfcre_CalcFrmRes(cprm, &rfbWidth, &rfbHeight, &cwidth, &cheight);
    mwsfd_mpvpara.rfb_width = cwidth;
    mwsfd_mpvpara.rfb_height = cheight;
    mwsfd_mpvpara.max_width = rfbWidth;
    mwsfd_mpvpara.max_height = rfbHeight;
    mwsfd_mpvpara.rfb_adr = 0;
    mwsfd_mpvpara.frm_width = rfbWidth;
    mwsfd_mpvpara.frm_height = rfbHeight;
    mwsfd_mpvpara.nfrm = nfrm;
    mwsfd_mpvpara.ta_adr = 0;
    mwsfd_adxtpara.buf = (char *)adxibuf_p;
    mwsfd_adxtpara.work = (char *)adxwk_p;
    /* the ring's last sector is the extra behind it, where SJ keeps a copy of its start: so a sector is always in one piece */
    switch (type) {
    case MWSFD_FTYPE_SFD:
        crepara = mwsfd_sfdmps_crepara;
        ply->inputBuf = (char *)mwsfd_sisjadr;
        ply->inputBufSize = sjb - mwsfd_packsize;
        ply->inputXSize = mwsfd_packsize;
        break;
    case MWSFD_FTYPE_MPV:
        crepara = mwsfd_sfdmpv_crepara;
        ply->inputBuf = (char *)mwsfd_sisjadr;
        ply->inputBufSize = sjb - SECTOR_SIZE;
        ply->inputXSize = SECTOR_SIZE;
        break;
    case MWSFD_FTYPE_VONLYSFD:
        crepara = mwsfd_vonlysfd_crepara;
        ply->inputBuf = (char *)mwsfd_sisjadr;
        ply->inputBufSize = sjb - mwsfd_packsize;
        ply->inputXSize = mwsfd_packsize;
        break;
    default:
        break;
    }
    crepara.unit = mwsfd_packsize;
    if (sib != 0) {
        sib = sib - sib % mwsfd_packsize; /* whole packs */
    }
    fmt = mwsfcre_ConvBufFmtFromMwsfd(cprm->bufFmt);
    crepara.bufWork = (char *)stmbuf_p;
    crepara.bufSize[SFD_BUF_SYSTEM] = sib;
    crepara.bufSize[SFD_BUF_VIDEO] = vib;
    crepara.bufSize[SFD_BUF_AUDIO] = aib;
    crepara.nfrm = nfrm;
    crepara.width = width;
    crepara.height = height;
    crepara.bufFmt = (SfdBufFmt)fmt;
    crepara.work = (char *)hnwork_p;
    crepara.workSize = hnwksiz;
    SFD_SetMpvParaTbl(&mwsfd_mpvpara, (int *)&rfbbuf, (int *)frmtbl);
    switch (type) {
    case MWSFD_FTYPE_SFD:
        SFD_SetAdxtPara(&mwsfd_adxtpara);
        break;
    }
    SFD_SetSceMpeg(1);
    sfd = SFD_Create(&crepara, 0);
    if (sfd == 0) {
        MWSFLIB_SetErrCode(MWSFD_ERR_SFD_CREATE);
        MWSFSVM_Error("E20010703C mwPlyCreateSofdec: create error");
        return 0;
    }
    if (SFD_SetErrFn(sfd, MWSFLIB_SfdErrFunc, ply) != 0) {
        MWSFLIB_SetErrCode(MWSFD_ERR_SFD_SETERRFN);
        MWSFSVM_Error("E20010703D mwPlyCreateSofdec: set errcb");
        return 0;
    }
    ply->fname = fname_p;
    ply->fnameMax = fnamesiz;
    mwsfcre_SetupPicUsrDat(ply, picusr_p, PICUSR_BUF_SIZE, PICUSR_UNIT);
    return sfd;
}

/* Whether the kind of file has audio. */
int mwsfcre_IsUseAdxt(unsigned int type) {
    switch (type) {
    case MWSFD_FTYPE_MPV:
    case MWSFD_FTYPE_VONLYSFD:
        return 0;
    case MWSFD_FTYPE_NON:
    case MWSFD_FTYPE_SFD:
    /* matching construct: two numbers no kind has (natural: no jump table, 5 words less) */
    case 4:
    case 5:
    default:
        return 1;
    }
}

/* The player's own picture user buffer: a unit for the last picture's data, the others for SFD. */
void mwsfcre_SetupPicUsrDat(MwsfdPly *ply, char *buf, int bufsize, int unit) {
    MwsfdPicUsrBuf *own;
    int size;
    char *addr;

    size = bufsize - unit;
    addr = buf + unit;
    own = &ply->sysPicUsrBuf;
    ply->udbuf = buf;
    ply->udbufsize = unit;
    ply->udsize = 0;
    ply->ud = 0;
    ply->picUsrBuf = own;
    own->size = size;
    own->unit = unit;
    own->addr = addr;
}

/* Gives SFD the picture user buffer in use, with four units more than frames. */
void mwsfcre_AttachPicUsrBuf(MwsfdPly *ply) {
    MwsfdPicUsrBuf *buf = ply->picUsrBuf;
    char *addr;
    int count;
    int unit;

    if (buf == 0) {
        MWSFSVM_Error("E02120501: Internal Error: mwsfcre_AttachPicUsrBuf().");
        return;
    }
    unit = buf->unit;
    count = ply->cre.nfrmPoolWk + SFD_PICUSR_EXTRA;
    addr = buf->addr;
    if (buf->size < count * unit) {
        MWSFSVM_Error("E02120502: mwsfcre_AttachPicUsrBuf(): usrdatbuf is short.");
        return;
    }
    if (MWSFD_GetUsePicUsr() != 1)
        return;
    SFD_SetPicUsrBuf(ply->sfd, addr, count, unit);
}

/* Uses the application's picture user buffer, or with buf 0 the player's own again. */
void mwPlyAttachPicUsrBuf(MwsfdPly *ply, char *buf, int size, int unit) {
    MwsfdPicUsrBuf *ub = &ply->attPicUsrBuf;
    MwsfdPicUsrBuf *sys = &ply->sysPicUsrBuf;

    if (buf == 0) {
        ub->addr = 0;
        ub->size = 0;
        ub->unit = 0;
        ply->picUsrBuf = sys;
    } else {
        if (size < (ply->cre.nfrmPoolWk + SFD_PICUSR_EXTRA) * unit) {
            MWSFSVM_Error("E02120503: mwPlyAttachPicUsrBuf(): bufsize is short.");
            return;
        }
        ub->addr = buf;
        ub->size = size;
        ub->unit = unit;
        ply->picUsrBuf = ub;
    }
    mwsfcre_AttachPicUsrBuf(ply);
}

void MWSFCRE_DestroySfd(void *sfd) {
    if (SFD_Destroy(sfd) != 0) {
        MWSFLIB_SetErrCode(MWSFD_ERR_SFD_DESTROY);
        MWSFSVM_Error("E20010703E MWSFCRE_DestroySfd: ");
    }
}

/* The settings MWSFD makes SFD work with: the audio's clock leads, a frame is handed out and drawn so many V-syncs before its
 * time as the display needs, and the rest that differs from SFD's defaults (sfd.h says what each condition does). */
void MWSFCRE_SetCondSfd(MwsfdPly *ply, MwsfdCreInf *cprm, int dispCycle, int dispLatency) {
    void *sfd = ply->sfd;
    int lead;
    float exact;
    int rounded;

    SFD_SetCond(sfd, SFD_COND_KEEPSUP, 0);
    SFD_SetCond(sfd, SFD_COND_DEC_COND2, 1);
    SFD_SetCond(sfd, SFD_COND_DEC_RECOVER, 0);
    SFD_SetCond(sfd, SFD_COND_PREP_NFRM, 4);
    /* the lead in V-syncs times 1000, rounded to the nearest */
    exact = (float)(dispCycle * dispLatency * 1000) + 0.5f;
    rounded = (int)exact;
    lead = (exact < (float)rounded) ? rounded - 1 : rounded;
    SFD_SetCond(sfd, SFD_COND_DRAW_LEAD, lead);
    SFD_SetCond(sfd, SFD_COND_GETFRM_LEAD, lead);
    SFD_SetCond(sfd, SFD_COND_DEC_LEAD_TIME, lead);
    SFD_SetCond(sfd, SFD_COND_SYNCMODE, SFD_SYNCMODE_AUDIO);
    SFD_SetCond(sfd, SFD_COND_STAGNANT_SEC, 0);
    SFD_SetCond(sfd, SFD_COND_USR_DRAW_TIME, 0);
    SFD_SetCond(sfd, SFD_COND_ADJUST_Y16, 0);
    SFD_SetMpvCond(sfd, MPV_COND_ADJUST_Y16, 0);
}

/* Readies the SFD handle for the next file. SFD_Stop builds it anew in the same memory, so the error function and the pictures'
 * user data buffer are given again. */
int MWSFCRE_ResetSfdHn(MwsfdPly *ply) {
    void *sfd = ply->sfd;

    if (SFD_Stop(sfd) != 0) {
        MWSFSVM_Error("E0203261: MWSFCRE_ResetSfdHn: SFD_Stop() failed.");
        return -1;
    }
    if (SFD_SetErrFn(sfd, MWSFLIB_SfdErrFunc, ply) != 0) {
        MWSFLIB_SetErrCode(MWSFD_ERR_SFD_SETERRFN);
        MWSFSVM_Error("E0203262: MWSFCRE_ResetSfdHn: SFD_SetErrFn() failed.");
        return -1;
    }
    mwsfcre_AttachPicUsrBuf(ply);
    return 0;
}

SjObj *mwsfcre_CreateSj(MwsfdPly *ply) {
    return SJRBF_Create(ply->inputBuf, ply->inputBufSize, ply->inputXSize);
}

/* Creates a player: the SFD handle, the input ring, the file stream, the link controller for joined files, SFX and the
 * additional information. The server sees it from the last statement on. */
MwsfdPly *mwPlyCreateSofdec(MwsfdCreInf *cprm) {
    MwsfdWork *work;
    MwsfdInitPrm *prm;
    MwsfdPly *ply;
    void *sfd;
    int sjb;
    int sib;
    int vib;
    int aib;
    int adxibuf;
    int adxwk;
    int i;
    struct SfxHn *sfx;

    if (cprm == 0) {
        MWSFSVM_Error("E1122612 mwPlyCreateSofdec : cprm is NULL.");
        return 0;
    }
    if (mwsfcre_CheckCprm(cprm) != 1) {
        return 0;
    }
    work = MWSFLIB_GetLibWorkPtr();
    prm = &work->prm;
    for (i = 0; i < MWSFD_NPLY; i++) {
        ply = &work->ply[i];
        if (ply->used == 0) {
            break;
        }
    }
    if (i == MWSFD_NPLY) {
        MWSFLIB_SetErrCode(MWSFD_ERR_NO_FREE_HN);
        MWSFSVM_Error("E4061801 mwPlyCreateSofdec: Number of MWPLY handles exceeds its maximum number.");
        return 0;
    }
    if (mwsfcre_IsOkUsrMalloc(cprm) == -1) {
        MWSFSVM_Error("E2053006 mwPlyCreateSofdec: Didn't set malloc/free func.");
        return 0;
    }
    if (ply != 0) {
        memset(ply, 0, sizeof(MwsfdPly));
    }
    mwsfcre_InitMemMng(ply, cprm);
    ply->cre = *cprm;
    sfd = mwsfcre_CreateSfd(ply, cprm);
    ply->sfd = sfd;
    if (sfd == 0) {
        MWSFSVM_Error("E2012 mwPlyCreate:can't create SFD");
        mwSfdDestroy(ply);
        return 0;
    }
    MWSFD_ExecSprCbFn(ply);
    mwsfcre_AttachPicUsrBuf(ply);
    mwsfcre_CalcWorkStmBuf(cprm, &sjb, &sib, &vib, &aib, &adxibuf, &adxwk);
    MWSFCRE_SetCondSfd(ply, cprm, prm->dispCycle, prm->dispLatency);
    ply->defSj = mwsfcre_CreateSj(ply);
    if (ply->defSj == 0) {
        MWSFSVM_Error("E2013 mwPlyCreate:can't create SJ");
        mwSfdDestroy(ply);
        return 0;
    }
    ply->memSj = SJMEM_Create(0, 0);
    if (ply->memSj == 0) {
        MWSFSVM_Error("E2020 mwPlyCreate:can't create SJ");
        mwSfdDestroy(ply);
        return 0;
    }
    ply->sjbSize = sjb;
    ply->vtbl = &mwsfd_if;
    ply->rsvMade = 1;
    ply->execFlg = 0;
    ply->stat = MWSFD_STAT_STOP;
    ply->compoSet = cprm->compoMode;
    ply->compoMode = cprm->compoMode;
    if (SFD_GetTrHn(sfd, SFD_TR_AUDIO, (int *)&ply->adxt) != 0) {
        ply->adxt = 0;
    }
    ply->rsvMade2 = 1;
    ply->linkReq = 0;
    ply->linkPrev = 0;
    ply->pause = 0;
    ply->pad119 = 0;
    ply->waitingSvr = 0;
    MWSFSVR_SetHnMwplySvrFlg(ply, 0);
    MWSFSVR_SetHnSfdSvrFlg(ply, 0);
    ply->frmSync = MWSFD_FRMSYNC_NONE;
    ply->numSkipDisp = 0;
    ply->stm = MWSTM_Create(ply->defSj);
    if (ply->stm == 0) {
        mwSfdDestroy(ply);
        return 0;
    }
    MWSFPLY_SetFlowLimit(ply);
    ply->lsc = LSC_Create(ply->defSj);
    ply->nEntry = 0;
    LSC_SetStmHndl(ply->lsc, ply->stm);
    if (mwsfcre_MallocCompoWork(ply) == -1) {
        mwSfdDestroy(ply);
        return 0;
    }
    sfx = MWSFSFX_Create(ply->sfxWork, ply->sfxWorkSize, cprm->maxWidth, cprm->maxHeight);
    if (sfx == 0) {
        MWSFSVM_Error("E201185: can't create SfxHn");
        mwSfdDestroy(ply);
        return 0;
    }
    ply->sfx = sfx;
    MWSFSFX_SetCompoMode(ply, ply->cre.compoMode);
    ply->addInfSj = MWSFTAG_CreateAinfSj(ply);
    if (MWSFTAG_SetAinfSj(ply) != 0) {
        MWSFSVM_Error("E201212 mwPlyCreate: can't set AddInfSJ");
        mwSfdDestroy(ply);
        return 0;
    }
    MWSFTAG_InitTagInf(ply);
    MWSFFRM_InitSfhInfTable(ply);
    MWSFFRM_SetShfCbFn(ply);
    ply->used = 1;
    return ply;
}

/* -1 when no work area is given and the malloc/free functions are not both set */
int mwsfcre_IsOkUsrMalloc(MwsfdCreInf *cprm) {
    MwsfdWork *work = MWSFLIB_GetLibWorkPtr();
    int result = 0;

    if (cprm->work == 0) {
        result = (work->mallocFn != 0) ? 0 : -1;
        if (work->freeFn == 0) {
            result = -1;
        }
    }
    return result;
}

/* the player allocates from the creation parameter's work area */
/* Without a work area in the parameters (base 0) the application's malloc function is used. */
void mwsfcre_InitMemMng(MwsfdPly *ply, MwsfdCreInf *cprm) {
    MwsfdMemPool *pool = &ply->pool;
    int i;

    pool->base = cprm->work;
    pool->size = cprm->workSize;
    pool->cur = cprm->work;
    pool->used = 0;
    ply->mallocCnt = 0;
    for (i = 0; i < MWSFD_MALLOC_MAX; i++) {
        ply->mallocBlk[i] = 0;
    }
}

int mwsfcre_CheckCprm(MwsfdCreInf *cprm) {
    int ok = 1;

    if (cprm->type == MWSFD_FTYPE_MPV) {
        MWSFSVM_Error("E3012100: M1V Decode is not support yet.");
        ok = 0;
    }
    if ((unsigned int)cprm->bufFmt >= MWSFD_BUFFMT_PLN_YCC420) {
        MWSFSVM_Error("E3012101: Buffer format is invalid.");
        ok = 0;
    }
    return ok;
}

int mwsfcre_MallocCompoWork(MwsfdPly *ply) {
    MwsfdCreInf *cre = &ply->cre;
    int size = MWSFSFX_CalcHnWorkSiz(cre->maxWidth, cre->maxHeight);
    char *work = MWSFD_Malloc(ply, size);
    char *addInf;

    if (work == 0) {
        MWSFSVM_Error("E2053003: not enough work: sfx_wk");
        mwsfcre_AllFree(ply);
        return -1;
    }
    ply->sfxWork = work;
    ply->sfxWorkSize = size;
    if (MWSFTAG_IsUseAinfSj(cre) == 1) {
        addInf = MWSFD_Malloc(ply, MWSFD_ADDINF_BUF_SIZE);
        if (addInf == 0) {
            MWSFSVM_Error("E2053004: not enough work: ainfsj_buf");
            mwsfcre_AllFree(ply);
            return -1;
        }
        ply->addInfBase = addInf;
        ply->addInfSize = MWSFD_ADDINF_BUF_SIZE;
    } else {
        ply->addInfBase = 0;
        ply->addInfSize = 0;
    }
    return 0;
}

void mwSfdDestroy(MwsfdPly *ply) {
    if (ply != 0) {
        mwSfdStopDec(ply);
        ply->used = 0;
        MWSFTAG_DestroyAinfSj(ply);
        if (ply->sfx != 0) {
            MWSFSFX_Destroy(ply->sfx);
        }
        if (ply->lsc != 0) {
            LSC_Destroy(ply->lsc);
        }
        if (ply->stm != 0) {
            MWSTM_Destroy(ply->stm);
        }
        if (ply->defSj != 0) {
            SJ_Destroy(ply->defSj);
        }
        if (ply->memSj != 0) {
            SJ_Destroy(ply->memSj);
        }
        if (ply->sfd != 0) {
            MWSFCRE_DestroySfd(ply->sfd);
        }
        MWSST_Destroy(&ply->sst);
        mwsfcre_AllFree(ply);
        if (mwsfcre_GetMallocCnt(ply) != 0) {
            MWSFSVM_Error("E2053005: forgot free.");
        }
        memset(ply, 0, sizeof(MwsfdPly));
        ply->used = 0;
        ply->vtbl = &mwsfd_if;
    }
}

void mwsfd_SetPackSize(int value) {
    mwsfd_packsize = value;
}

void mwPlyGetHdrInf(char *buf, int size, MwsfdHdrInf *out) {
    MwsfdHdrInf hdr;
    SfdAnaInf inf;

    if (buf == 0 || out == 0) {
        MWSFSVM_Error("E204161: mwPlyGetHdrInf(): NULL pointer");
        return;
    }
    if (size <= 0) {
        MWSFSVM_Error("E204162: mwPlyGetHdrInf(): bufsize error");
        return;
    }
    memset(&hdr, 0, sizeof(hdr));
    SFD_AnalyCreInf(buf, size, &inf);
    if (inf.found == 0 || inf.isAv == 0) {
        *out = hdr;
        out->valid = 0;
        return;
    }
    hdr.type = mwsfcre_DecideFtypeByHdrInf(&inf);
    hdr.width = inf.width;
    hdr.height = inf.height;
    hdr.rate = inf.frameRate;
    hdr.audioFreq = inf.sfreq;
    hdr.audioNch = inf.nch;
    MWSFFRM_AnalyTotalFrmNum(buf, size, &hdr);
    hdr.valid = mwsfdcre_IsPlayableByHdrInf(&hdr);
    *out = hdr;
}

int mwsfcre_DecideFtypeByHdrInf(SfdAnaInf *inf) {
    int type = MWSFD_FTYPE_NON;

    if (inf->system == 0) {
        if (inf->video != 0) {
            if (inf->audio == 0) {
                type = MWSFD_FTYPE_MPV;
            }
        }
    } else {
        type = (inf->audio == 0) ? MWSFD_FTYPE_VONLYSFD : MWSFD_FTYPE_SFD;
    }
    return type;
}

/* A system stream with video; its audio must have 48000 Hz or a half, a quarter or an eighth of it. */
int mwsfdcre_IsPlayableByHdrInf(MwsfdHdrInf *hdr) {
    if (hdr->type == MWSFD_FTYPE_NON) return 0;
    if (hdr->type == MWSFD_FTYPE_MPV) return 0;
    if (hdr->type == MWSFD_FTYPE_SFD) {
        switch (hdr->audioFreq) {
        case 0: case 6000: case 12000: case 24000: case 48000: break;
        default: return 0;
        }
    }
    return 1;
}

void mwPlySetMallocFn(void *(*mallocFn)(void *obj, int size), void (*freeFn)(void *obj, void *ptr),
                         void *obj) {
    MwsfdWork *work = MWSFLIB_GetLibWorkPtr();

    work->mallocFn = mallocFn;
    work->freeFn = freeFn;
    work->mallocObj = obj;
}

/* From the player's work area, or the application's malloc function; the blocks are remembered for mwsfcre_AllFree. */
void *MWSFD_Malloc(MwsfdPly *ply, int size) {
    void *block;

    if (ply->mallocCnt >= MWSFD_MALLOC_MAX) {
        MWSFSVM_Error("E2053001 MWSFD_Malloc: cnt over.");
        return 0;
    }
    if (size < 0) {
        return 0;
    }
    if (ply->pool.base != 0) {
        block = mwsfcre_OrgMalloc(ply, size);
    } else {
        block = mwsfcre_UsrMalloc(size);
    }
    if (block != 0) {
        ply->mallocBlk[ply->mallocCnt] = block;
        mwsfcre_IncMallocCnt(ply);
    }
    return block;
}

void *mwsfcre_OrgMalloc(MwsfdPly *ply, int size) {
    MwsfdMemPool *pool = &ply->pool;
    unsigned int used = pool->used + size;
    char *block = 0;

    if ((unsigned int)pool->size >= used) {
        block = pool->cur;
        pool->used = used;
        pool->cur = block + size;
    }
    return block;
}

void *mwsfcre_UsrMalloc(int size) {
    MwsfdWork *work = MWSFLIB_GetLibWorkPtr();

    return work->mallocFn(work->mallocObj, size);
}

void MWSFD_Free(MwsfdPly *ply, void *ptr) {
    if (ply->pool.base != 0) {
        mwsfcre_OrgFree(ply, ptr);
    } else {
        mwsfcre_UsrFree(ptr);
    }
    mwsfcre_DecMallocCnt(ply);
}

/* the pool is released as a whole */
void mwsfcre_OrgFree(MwsfdPly *ply, void *ptr) {
}

void mwsfcre_UsrFree(void *ptr) {
    MwsfdWork *work = MWSFLIB_GetLibWorkPtr();

    work->freeFn(work->mallocObj, ptr);
}

void mwsfcre_AllFree(MwsfdPly *ply) {
    int i;

    for (i = MWSFD_MALLOC_MAX - 1; i >= 0; i--) {
        if (ply->mallocBlk[i] != 0) {
            MWSFD_Free(ply, ply->mallocBlk[i]);
            ply->mallocBlk[i] = 0;
        }
    }
}

int mwsfcre_IncMallocCnt(MwsfdPly *ply) {
    return ++ply->mallocCnt;
}

int mwsfcre_DecMallocCnt(MwsfdPly *ply) {
    return --ply->mallocCnt;
}

int mwsfcre_GetMallocCnt(MwsfdPly *ply) {
    return ply->mallocCnt;
}
