/* CRI MPS: takes MPEG-1 system streams (ISO/IEC 11172-1) apart. Here are its handles, start-up, header queries and errors;
 * mpsdmx.c parses. The SFD module sfmps.c uses it for playback, sfdana.c for looking at a file. */
#include "dw4/cri/mps.h"

void mpslib_InitErr(MpsErr *err);
void MPSLIB_InitErrInf(MpsErr *err);
void mpslib_SetErrSub(MpsErr *err, int code);
void mpslib_SetErrFnSub(MpsErr *err, void (*fn)(void *obj, int code), void *obj);
MpsHn *mpslib_SearchFreeHn(void);
MpsHn *mpslib_InitHn(MpsHn *mps);
void mpslib_InitPack(MpsPackHd *pack);
void mpslib_InitSys(MpsSysHd *sysHd);
void mpslib_InitPket(MpsPesInf *pes);

static const char mps_version[] = "\nCRI MPS/PS2EE Ver.1.924 Build:Oct  6 2004 11:36:19\n\0Append: GCC2096 SCE2810\n";
static MpsWork *MPSLIB_libwork = 0;
static const int mps_endian_mark = 0x01020304;
static const char *volatile mps_version_ptr;
static MpsHn *mpslib_hn_last;

int MPS_GetPackHd(MpsHn *mps, MpsPackHd *out) {
    int result = MPSLIB_CheckHn(mps);

    if (result != 0) {
        return MPSLIB_SetErr(0, MPS_ERR_GET_HN(MPS_FN_GET_PACK_HD));
    }
    *out = mps->pack;
    return result;
}

/* kind: the system header with audio 0, with video but no audio 1, with neither 2 (MPSDEC_DecHdMpeg1). */
int MPS_GetSysHd(MpsHn *mps, MpsSysHd *out, int kind) {
    int result = MPSLIB_CheckHn(mps);

    if (result != 0) {
        return MPSLIB_SetErr(0, MPS_ERR_GET_HN(MPS_FN_GET_SYS_HD));
    }
    *out = mps->sysHdKind[kind];
    return result;
}

int MPS_GetLastSysHd(MpsHn *mps, MpsSysHd *out) {
    int result = MPSLIB_CheckHn(mps);

    if (result != 0) {
        return MPSLIB_SetErr(0, MPS_ERR_GET_HN(MPS_FN_GET_SYS_HD));
    }
    *out = mps->sysHd;
    return result;
}

int MPS_GetPketHd(MpsHn *mps, MpsPesInf *out) {
    int result = MPSLIB_CheckHn(mps);

    if (result != 0) {
        return MPSLIB_SetErr(0, MPS_ERR_GET_HN(MPS_FN_GET_PKET_HD));
    }
    *out = mps->pes;
    return result;
}

const char *MPS_GetVersionStr(void) {
    return mps_version;
}

/* Starts the library with work for nhn handles. Built for the other byte order it ends in a call to address -1, a crash on
 * purpose. */
int MPS_Init(int nhn, MpsWork *work) {
    int result;

    mps_version_ptr = mps_version;
    if (*(unsigned char *)&mps_endian_mark != 4) { /* built for the other byte order: stops here */
        for (;;) {
            ((void (*)(void))-1)();
        }
    }
    result = mpslib_InitLibWork(nhn, work);
    if (result != 0) {
        return result;
    }
    MPSDEC_Init();
    MPSGET_Init();
    return 0;
}

/* Clears the library's work area: what is in front of the handles and the nhn handles, in words; all handles are free. */
int mpslib_InitLibWork(int nhn, MpsWork *work) {
    MpsHn *hn;
    int i;

    MPSLIB_libwork = work;
    UTY_MemsetDword(work, 0, nhn * (sizeof(MpsHn) / 4) + (sizeof(MpsWork) - sizeof(MpsHn)) / 4);
    mpslib_InitErr(&MPSLIB_libwork->err);
    MPSLIB_libwork->nhn = nhn;
    hn = MPSLIB_libwork->hn;
    for (i = 0; i < nhn; i++) {
        hn[i].stat = MPS_HN_FREE;
    }
    return 0;
}

void MPS_Finish(void) {
    MpsWork *work = MPSLIB_libwork;
    MpsHn *hn = work->hn;
    int nhn = work->nhn;
    int i;

    for (i = 0; i < nhn; i++) {
        MpsHn *mps = &hn[i];
        if (mps->stat != MPS_HN_FREE)
            MPS_Destroy(mps);
    }
    MPSDEC_Finish();
    MPSGET_Finish();
}

void mpslib_InitErr(MpsErr *err) {
    MPSLIB_InitErrInf(err);
}

void MPSLIB_InitErrInf(MpsErr *err) {
    err->fn = 0;
    err->obj = 0;
    err->code = 0;
}

int MPSLIB_SetErr(MpsHn *mps, int code) {
    if (mps == 0) {
        mpslib_SetErrSub(&MPSLIB_libwork->err, code);
    } else {
        mpslib_SetErrSub(&mps->err, code);
    }
    return code;
}

/* Records code and, when it is an error, passes it to the error callback. */
void mpslib_SetErrSub(MpsErr *err, int code) {
    err->code = code;
    if (code != 0 && err->fn != 0) {
        err->fn(err->obj, code);
    }
}

/* Sets the error callback of a handle, or the library's for a null handle. */
int MPS_SetErrFn(MpsHn *mps, void (*fn)(void *obj, int code), void *obj) {
    if (mps == 0) {
        mpslib_SetErrFnSub(&MPSLIB_libwork->err, fn, obj);
    } else {
        if (MPSLIB_CheckHn(mps) != 0) {
            return MPSLIB_SetErr(0, MPS_ERR_LIB_HN(MPS_FN_SET_ERR_FN));
        }
        mpslib_SetErrFnSub(&mps->err, fn, obj);
    }
    return 0;
}

void mpslib_SetErrFnSub(MpsErr *err, void (*fn)(void *obj, int code), void *obj) {
    err->fn = fn;
    err->obj = obj;
}

int MPS_GetErrInf(MpsHn *mps, MpsErr *out) {
    if (mps == 0) {
        *out = MPSLIB_libwork->err;
    } else {
        if (MPSLIB_CheckHn(mps) != 0) {
            return MPSLIB_SetErr(0, MPS_ERR_LIB_HN(MPS_FN_GET_ERR_INF));
        }
        *out = mps->err;
    }
    return 0;
}

/* Makes mps the current handle; -1 for a null or free handle. */
int MPSLIB_CheckHn(MpsHn *mps) {
    mpslib_hn_last = mps;
    if (mps == 0) {
        return -1;
    }
    return mps->stat != MPS_HN_FREE ? 0 : -1;
}

MpsHn *MPS_Create(void) {
    MpsHn *mps = mpslib_SearchFreeHn();

    if (mps != 0) {
        return mpslib_InitHn(mps);
    }
    return 0;
}

MpsHn *mpslib_SearchFreeHn(void) {
    int nhn = MPSLIB_libwork->nhn;
    MpsHn *hn = MPSLIB_libwork->hn;
    int i;

    for (i = 0; i < nhn; i++) {
        if (hn[i].stat == MPS_HN_FREE) {
            return &hn[i];
        }
    }
    return 0;
}

MpsHn *mpslib_InitHn(MpsHn *mps) {
    UTY_MemsetDword(mps, 0, sizeof(MpsHn) / 4);
    mps->stat = MPS_HN_USED;
    MPSLIB_InitErrInf(&mps->err);
    mps->pketLenSize = 2;
    mpslib_InitPack(&mps->pack);
    mpslib_InitSys(&mps->sysHd);
    mpslib_InitSys(&mps->sysHdKind[0]);
    mpslib_InitSys(&mps->sysHdKind[1]);
    mpslib_InitSys(&mps->sysHdKind[2]);
    mpslib_InitPket(&mps->pes);
    mps->rsv1 = 0;
    mps->rsv2 = 0;
    mps->rsv3 = 0;
    mps->decode = MPSDEC_DecHdMpeg1;
    mps->rsv4 = 0;
    mps->sysHdFn = 0;
    mps->sysHdObj = 0;
    return mps;
}

void mpslib_InitPack(MpsPackHd *pack) {
    pack->scr = -1;
    pack->isMpeg1 = -1;
    pack->muxRate = -1;
}

void mpslib_InitSys(MpsSysHd *sysHd) {
    sysHd->headerLength = -1;
    sysHd->rateBound = -1;
    sysHd->audioBound = -1;
    sysHd->videoBound = -1;
    sysHd->fixedFlag = -1;
    sysHd->cspsFlag = -1;
    sysHd->audioLockFlag = -1;
    sysHd->videoLockFlag = -1;
}

void mpslib_InitPket(MpsPesInf *pes) {
    pes->pts = -1;
    pes->dts = -1;
    pes->streamId = -1;
    pes->streamKind = -1;
    pes->streamNo = -1;
    pes->packetLength = -1;
    pes->stdBufferSize = -1;
    pes->dataSize = -1;
}

int MPS_Destroy(MpsHn *mps) {
    if (MPSLIB_CheckHn(mps) != 0) {
        return MPSLIB_SetErr(0, MPS_ERR_LIB_HN(MPS_FN_DESTROY));
    }
    mps->stat = MPS_HN_FREE;
    return 0;
}
