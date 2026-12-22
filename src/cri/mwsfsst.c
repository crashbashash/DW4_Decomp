/* MWSST: another audio player in place of ADXT. The application gives a table of functions (mwsfd_SetInputCbTbl); MWSST_Create makes
 * the player and a ring, into which SFD puts one audio stream of the movie. No table is given in this game. */
#include "dw4/cri/mwply.h"
#include "dw4/cri/sj.h"
#include "dw4/cri/cri_mwsfd.h"
#include "dw4/cri/mps.h"
#include "dw4/cri/sfd.h"

/* the functions of the audio player; create returns its handle, start gives it the ring it plays */
typedef struct MwsfdInputCbTbl {
    void (*init)(void);                                        /* 0 */
    void (*finish)(void);                                      /* 4 */
    int (*calcWork)(int *hnSize, int *ringSize, int *ringXSize);       /* 8 */
    int (*create)(char *work, int size);                       /* 12 */
    void (*destroy)(int hn);                                   /* 16 */
    void (*start)(int hn, SjObj *sj);                          /* 20 */
    void (*stop)(int hn);                                      /* 24 */
    int (*getStat)(int hn);                                    /* 28 */
    void (*getTime)(int hn, int *ncount, int *tscale);                      /* 32 */
    void (*pause)(int hn, int sw);                             /* 36 */
    void (*setOutVol)(int hn, int vol);                           /* 40 */
    int (*getOutVol)(int hn);                                     /* 44 */
} MwsfdInputCbTbl;

/* the installed table and how many times its init ran */
typedef struct MwsfdInputCb {
    MwsfdInputCbTbl *tbl;
    int nInit;
} MwsfdInputCb;

static MwsfdInputCb mwsstmng = {0};

MwsfdInputCb *mwsst_GetCb(void);
MwsfdInputCbTbl *mwsst_GetCbTbl(void);
int mwsst_IsActive(MwsfdSst *sst);
void mwsst_ChangeStm(MwsfdPly *ply, int stmNo);
int mwsst_GetWorkSizes(int *hnSize, int *ringSize, int *ringXSize);
int mwsst_GetWorkSizesLarge(int *hnSize, int *ringSize, int *ringXSize);

/* Three sums of memory for an audio player, in two sizes, without asking the player itself; what tells the first from the second is
 * not known. Nothing calls them: the memory that is really needed comes from the player's own calcWork (mwsst_CalcWork). */
int MWSST_CalcWork(void)
{
    int hnSize, ringSize, ringXSize;

    return mwsst_GetWorkSizes(&hnSize, &ringSize, &ringXSize);
}

int MWSST_CalcWorkAlt(void)
{
    int hnSize, ringSize, ringXSize;

    return mwsst_GetWorkSizes(&hnSize, &ringSize, &ringXSize);
}

int MWSST_CalcWorkLarge(void)
{
    int hnSize, ringSize, ringXSize;

    return mwsst_GetWorkSizesLarge(&hnSize, &ringSize, &ringXSize);
}

/* The parts of the two sums: the player's own work, the ring, and the bytes behind the ring's end. */
int mwsst_GetWorkSizes(int *hnSize, int *ringSize, int *ringXSize)
{
    *hnSize = 149988;
    *ringSize = 40000;
    *ringXSize = 2048;
    return *hnSize + *ringSize + *ringXSize;
}

int mwsst_GetWorkSizesLarge(int *hnSize, int *ringSize, int *ringXSize)
{
    *hnSize = 431404;
    *ringSize = 81000;
    *ringXSize = 8192;
    return *hnSize + *ringSize + *ringXSize;
}

void MWSST_SetStmNo(MwsfdPly *ply, int stmNo)
{
    mwsst_ChangeStm(ply, stmNo);
}

/* Another audio stream goes into the ring. */
void mwsst_ChangeStm(MwsfdPly *ply, int stmNo)
{
    MwsfdSst *sst = &ply->sst;
    void *sfd = ply->sfd;
    SjObj *sj = sst->sj;

    SFD_SetElementOutSj(sfd, sst->stmNo + MPS_STMID_AUDIO, 0, 0, 0);
    SFD_SetElementOutSj(sfd, stmNo + MPS_STMID_AUDIO, sj, 0, 0);
    sst->stmNo = stmNo;
}

SjObj *mwply_GetInputSj(MwsfdPly *ply)
{
    return ply->sst.sj;
}

int mwply_GetInputExtHn(MwsfdPly *ply)
{
    return ply->sst.extHn;
}

void mwsst_Init(void)
{
    MwsfdInputCb *cb = mwsst_GetCb();
    MwsfdInputCbTbl *tbl = mwsst_GetCbTbl();

    if (tbl != 0 && cb->nInit == 0) {
        if (tbl->init != 0) {
            tbl->init();
        }
        cb->nInit++;
    }
}

void mwsst_Finish(void)
{
    MwsfdInputCb *cb = mwsst_GetCb();
    MwsfdInputCbTbl *tbl = mwsst_GetCbTbl();

    if (tbl != 0 && cb->nInit != 0 && --cb->nInit == 0 && tbl->finish != 0) {
        tbl->finish();
    }
}

int mwsst_CalcWork(int *hnSize, int *ringSize, int *ringXSize)
{
    MwsfdInputCbTbl *tbl = mwsst_GetCbTbl();
    int total = 0;

    if (tbl != 0 && tbl->calcWork != 0) {
        total = tbl->calcWork(hnSize, ringSize, ringXSize);
    }
    return total;
}

int mwsst_CreateExt(char *work, int size)
{
    MwsfdInputCbTbl *tbl = mwsst_GetCbTbl();
    int hn = 0;

    if (tbl != 0 && tbl->create != 0) {
        hn = tbl->create(work, size);
    }
    return hn;
}

void mwsst_DestroyExt(int hn)
{
    MwsfdInputCbTbl *tbl = mwsst_GetCbTbl();

    if (hn != 0 && tbl != 0 && tbl->destroy != 0) {
        tbl->destroy(hn);
    }
}

/* Starts the application's audio player, if there is one, on the ring its stream is put into. */
void MWSST_StartSj(MwsfdSst *sst)
{
    MwsfdInputCbTbl *tbl;

    if (mwsst_IsActive(sst) == 1) {
        int hn;
        SjObj *sj;

        tbl = mwsst_GetCbTbl();
        hn = sst->extHn;
        sj = sst->sj;
        if (tbl != 0 && tbl->start != 0) {
            tbl->start(hn, sj);
        }
    }
}

void MWSST_Stop(MwsfdSst *sst)
{
    MwsfdInputCbTbl *tbl;

    if (mwsst_IsActive(sst) == 1) {
        int hn;

        tbl = mwsst_GetCbTbl();
        hn = sst->extHn;
        if (tbl != 0 && tbl->stop != 0) {
            tbl->stop(hn);
        }
    }
}

int MWSST_GetStat(MwsfdSst *sst)
{
    MwsfdInputCbTbl *tbl;
    int hn;
    int stat = 0;

    if (mwsst_IsActive(sst) != 1) {
        return 0;
    }
    tbl = mwsst_GetCbTbl();
    hn = sst->extHn;
    if (tbl != 0 && tbl->getStat != 0) {
        stat = tbl->getStat(hn);
    }
    return stat;
}

void MWSST_GetTime(MwsfdSst *sst, int *ncount, int *tscale)
{
    MwsfdInputCbTbl *tbl;
    int hn;

    if (mwsst_IsActive(sst) == 1) {
        tbl = mwsst_GetCbTbl();
        hn = sst->extHn;
        if (tbl != 0 && tbl->getTime != 0) {
            tbl->getTime(hn, ncount, tscale);
        }
    }
}

void MWSST_Pause(MwsfdSst *sst, int sw)
{
    MwsfdInputCbTbl *tbl;

    if (mwsst_IsActive(sst) == 1) {
        int hn;

        tbl = mwsst_GetCbTbl();
        hn = sst->extHn;
        if (tbl != 0 && tbl->pause != 0) {
            tbl->pause(hn, sw);
        }
    }
}

void MWSST_SetOutVol(MwsfdSst *sst, int vol)
{
    MwsfdInputCbTbl *tbl;

    if (mwsst_IsActive(sst) == 1) {
        int hn;

        tbl = mwsst_GetCbTbl();
        hn = sst->extHn;
        if (tbl != 0 && tbl->setOutVol != 0) {
            tbl->setOutVol(hn, vol);
        }
    }
}

int MWSST_GetOutVol(MwsfdSst *sst)
{
    MwsfdInputCbTbl *tbl;
    int hn;
    int vol = 0;

    if (mwsst_IsActive(sst) != 1) {
        return 0;
    }
    tbl = mwsst_GetCbTbl();
    hn = sst->extHn;
    if (tbl != 0 && tbl->getOutVol != 0) {
        vol = tbl->getOutVol(hn);
    }
    return vol;
}

/* The work is for the player, the ring's part after it. Returns the player's handle, 0 for a failure. */
int MWSST_Create(MwsfdPly *ply, char *work, int size, int stmNo)
{
    MwsfdSst *sst = &ply->sst;
    void *sfd;
    int hnSize;
    int ringSize;
    int ringXSize;
    int hn;
    SjObj *sj;

    if (mwsst_GetCbTbl() == 0) {
        return 0;
    }
    mwsst_Init();
    sfd = ply->sfd;
    sst->workSize = size;
    sst->work = work;
    sst->stmNo = stmNo;
    if (size < mwsst_CalcWork(&hnSize, &ringSize, &ringXSize)) {
        MWSFSVM_Error("E303111: MWSST_Create: worksize is short.");
        return 0;
    }
    sj = SJRBF_Create(work + hnSize, ringSize, ringXSize);
    if (sj == 0) {
        MWSFSVM_Error("E303112: MWSST_Create: can't create SJ.");
        return 0;
    }
    sst->sj = sj;
    hn = mwsst_CreateExt(work, hnSize);
    if (hn == 0) {
        MWSFSVM_Error("E303112: MWSST_Create: can't create corehn.");
        return 0;
    }
    sst->extHn = hn;
    sst->created = 1;
    SFD_SetElementOutSj(sfd, stmNo + MPS_STMID_AUDIO, sj, 0, 0);
    return hn;
}

/* For the next file: stops the audio player, empties its ring and has SFD fill it again. A bug of the original: here and in
 * MWSST_Destroy MWSST_Stop is given the player's own handle, not the MwsfdSst. */
void MWSST_Reset(MwsfdPly *ply)
{
    MwsfdSst *sst = &ply->sst;
    void *sfd = ply->sfd;
    int hn;
    SjObj *sj;
    int stmNo;

    mwsst_GetCbTbl();
    hn = sst->extHn;
    sj = sst->sj;
    stmNo = sst->stmNo;
    if (mwsst_IsActive(sst) != 1) {
        return;
    }
    if (hn != 0) {
        MWSST_Stop((MwsfdSst *)hn);
    }
    SJ_Reset(sj);
    SFD_SetElementOutSj(sfd, stmNo + MPS_STMID_AUDIO, sj, 0, 0);
}

/* Takes down the audio player that stands in for ADXT (its functions are the application's, in the callback table), and the ring its
 * audio goes through. Does nothing when the movie player has none, which in this game is always so. */
void MWSST_Destroy(MwsfdSst *sst)
{
    int hn;
    SjObj *sj;

    if (mwsst_IsActive(sst) == 1) {
        mwsst_GetCbTbl();
        hn = sst->extHn;
        sj = sst->sj;
        if (hn != 0) {
            MWSFSVM_GotoIdleBorder(); /* from here on no server is at work on it */
            /* A bug of the original, as in MWSST_Reset: MWSST_Stop wants `sst`, and takes the memory of the player's handle for one. */
            MWSST_Stop((MwsfdSst *)hn);
            sst->created = 0;
            mwsst_DestroyExt(hn);
            SJ_Destroy(sj);
            sst->extHn = 0;
            mwsst_Finish();
        }
    }
}

MwsfdInputCb *mwsst_GetCb(void)
{
    return &mwsstmng;
}

MwsfdInputCbTbl *mwsst_GetCbTbl(void)
{
    return mwsstmng.tbl;
}

void mwsfd_SetInputCbTbl(MwsfdInputCbTbl *tbl)
{
    mwsstmng.tbl = tbl;
}

int mwsst_IsActive(MwsfdSst *sst)
{
    if (mwsst_GetCbTbl() == 0) {
        return 0;
    }
    if (sst->created != 1) {
        return 0;
    }
    return sst->extHn != 0;
}
