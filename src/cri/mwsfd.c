/* MWSFD: the Sofdec player library. The game calls mwPlyInitSfdFx once, makes a player for a movie (mwsfcre.c), starts it
 * (mwsfply.c, mwsflsc.c for loops) and takes its frames (mwsffrm.c); the work is done by the servers (mwsfsvr.c) on top of SFD. Here are
 * the start and end of the library, its settings and the messages for SFD's errors. */
#include "dw4/cri/cri_mwsfd.h"
#include <stdio.h>
#include <string.h>
#include "dw4/cri/sfd.h"
#include "dw4/cri/sfdply.h"
#include "dw4/cri/mpv.h"
#include "dw4/cri/sfdmods.h"
#include "dw4/cri/cri_adxt.h"
#include "dw4/cri/lsc.h"
#include "dw4/cri/sj.h"

#define MWSFD_VERSION "\nMWSFD/PS2EE Ver.3.33s281 Build:Oct  6 2004 11:36:36\n\0Append: GCC2096 SCE2810\n"

#define ERR_HIST_NUM 16

static int mwsfd_init_cnt = 0;           /* init reference count */
int mwsfd_init_flag = 0;
static MwsfdWork mwsfd_libwork = {0};
static int mwsfd_err_mwsfdhn = 0;
static int mwsfd_err_sfdhn = 0;
static char *volatile mwsfd_version_ptr; /* set to the version string when the library is initialised */
static int mwsfd_err_hist[ERR_HIST_NUM];           /* the error codes SFD reported, in order; the last slot is overwritten */
static int mwsfd_err_hist_cnt;
static char mwsfd_err_text[272];         /* the formatted SFD error report */
extern volatile int mwg_vcnt; /* bumped by the vsync server */

void LSC_EntryErrFunc(void (*fn)(void *obj, const char *msg), void *obj);
int mwPlySfdInit(int vrate);

void mwsflib_LscErrFunc(void *obj, const char *msg);
void mwsflib_SetSvrFunc(MwsfdInitPrm *iprm);
void mwsflib_InitLibWork(MwsfdInitPrm *iprm);
void mwsflib_SetDefCond(MwsfdInitPrm *prm);
int mwPlySfdFinish(void);

char *MWSFD_GetVersionStr(void)
{
    return MWSFD_VERSION;
}

/* all stream modules of the library, and the V-sync rate until mwPlySfdInit sets it */
static const SfdTrnModules mwsfd_sfd_modules = {
    {SFD_tr_in_mem, SFD_tr_sd_mps, SFD_tr_vd_mpv, SFD_tr_vo_manu, SFD_tr_ad_adxt, SFD_tr_ao_auto_p, SFD_tr_uo}
};
static const SfdInitPrm mwsfd_sfd_iprm = {&mwsfd_sfd_modules, 59940};
const int mwsfd_sfd_reserved = 0x2B8;     /* no function reads it */

MwsfdWork *MWSFLIB_GetLibWorkPtr(void)
{
    return &mwsfd_libwork;
}

void mwsflib_LscErrFunc(void *obj, const char *msg)
{
    MWSFSVM_Error(msg);
}

/* Starts all libraries on the first call; a later one only runs MWSFSVM_Init and MWSFD_InitRsc again and is counted. Two V-syncs
 * of the display latency are taken off, which the library itself has. */
void mwPlyInitSfdFx(MwsfdInitPrm *iprm)
{
    MwsfdInitPrm prm;

    if (iprm == 0) {
        MWSFSVM_Error("E1122611 mwPlyInitSfdFx: iprm is NULL.");
        return;
    }
    memset(&prm, 0, sizeof(MwsfdInitPrm));
    prm.vhz = iprm->vhz;
    prm.dispCycle = iprm->dispCycle;
    prm.dispLatency = iprm->dispLatency;
    prm.decSvr = iprm->decSvr;
    prm.reserved16[0] = iprm->reserved16[0];
    prm.reserved16[1] = iprm->reserved16[1];
    prm.reserved16[2] = iprm->reserved16[2];
    prm.reserved16[3] = iprm->reserved16[3];
    mwsfd_version_ptr = MWSFD_VERSION;
    MWSFSVM_Init();
    MWSFD_InitRsc();
    prm.dispLatency -= 2;
    if (prm.dispLatency < 0) {
        prm.dispLatency = 0;
    }
    if (mwsfd_init_cnt == 0) {
        ADXT_Init();
        SJRBF_Init();
        SJMEM_Init();
        SJUNI_Init();
        if (MWSTM_InitStatic() != 0) {
            MWSFLIB_SetErrCode(MWSFD_ERR_STM_INIT);
            MWSFSVM_Error("E2005 mwPlyInitSfdFx: can't init GSC");
        }
        mwsflib_InitLibWork(&prm);
        mwg_vcnt = 0;
        if (mwPlySfdInit((int)(prm.vhz * 1000.0f + 0.5f)) != 0) {
            MWSFSVM_Error("ERR20010421A : mwPlyInitSfdFx");
        }
        mwsfd_init_flag = 1;
        mwsflib_SetDefCond(&prm);
        LSC_Init();
        LSC_EntryErrFunc(mwsflib_LscErrFunc, 0);
        MWSFSFX_Init();
        mwsflib_SetSvrFunc(&prm);
    }
    mwsfd_init_cnt++;
}

void mwsflib_SetSvrFunc(MwsfdInitPrm *iprm)
{
    MWSFSVM_EntryIdVfunc(2, MWSFSVR_VsyncThrdProc, 0);
    MWSFSVM_EntryMainFunc(MWSFSVR_MainThrdProc, 0);
    MWSFSVM_EntryIdleFunc(MWSFSVR_IdleThrdProc, 0);
    mwsfsvr_SetVsyncHooks();
}

void mwsflib_InitLibWork(MwsfdInitPrm *iprm)
{
    MwsfdWork *work = MWSFLIB_GetLibWorkPtr();
    MwsfdInitPrm *prm;

    memset(work, 0, sizeof(MwsfdWork));
    MWSFSVR_SetMwsfdSvrFlg(0);
    work->execLock = 0;
    prm = &work->prm;
    if (iprm != 0) {
        prm->vhz = iprm->vhz;
        prm->dispCycle = iprm->dispCycle;
        prm->dispLatency = iprm->dispLatency;
        prm->decSvr = iprm->decSvr;
    } else {
        prm->vhz = 59.94f;
        prm->dispCycle = 1;
        prm->dispLatency = 1;
        prm->decSvr = 0;
    }
    work->picUsrEnable = 1;
    work->pauseBdr = 1;
}

void MWSFD_SetUsePicUsr(int enable)
{
    MWSFLIB_GetLibWorkPtr()->picUsrEnable = enable;
}

int MWSFD_GetUsePicUsr(void)
{
    return MWSFLIB_GetLibWorkPtr()->picUsrEnable;
}

/* Whether mwSfdPause waits until the server is out of the player before it pauses it. It does unless somebody sets 0 here, which
 * nothing in the game does. */
void MWSFD_SetPauseBdr(int wait)
{
    MWSFLIB_GetLibWorkPtr()->pauseBdr = wait;
}

int MWSFD_GetPauseBdr(void)
{
    return MWSFLIB_GetLibWorkPtr()->pauseBdr;
}

void mwsflib_SetDefCond(MwsfdInitPrm *prm)
{
    MWSFD_SetCond(0, SFD_COND_ADXT_SVR_FREQ, (int)prm->vhz);
    MWSFD_SetCond(0, SFD_COND_DEC_EMPTY_PIC, 1);
}

void mwPlyResetSfdFx(MwsfdInitPrm *iprm)
{
    if (mwsfd_init_cnt != 0) {
        mwsfd_init_cnt = 0;
        mwPlyInitSfdFx(iprm);
    }
}

/* drops the init count; at zero, finishes every player in use and shuts the libraries down */
void mwPlyFinishSfdFx(void)
{
    MwsfdWork *work = MWSFLIB_GetLibWorkPtr();
    MwsfdPly *ply;
    int i;

    if (--mwsfd_init_cnt != 0) {
        return;
    }
    ply = work->ply;
    for (i = 0; i < MWSFD_NPLY; i++) {
        if (ply->used == 1) {
            mwSfdDestroy(ply);
        }
        ply++;
    }
    mwsfsvr_DelVsyncHooks();
    MWSFSVM_DeleteVfunc();
    MWSFSVM_DeleteMainFunc();
    MWSFSVM_DeleteIdleFunc();
    MWSFSFX_Finish();
    LSC_Finish();
    mwPlySfdFinish();
    ADXT_Finish();
    MWSTM_FinishStatic();
    SJUNI_Finish();
    SJMEM_Finish();
    SJRBF_Finish();
    MWSFD_FinishRsc();
    MWSFSVM_Finish();
}

int MWSFLIB_SetErrCode(int code)
{
    MWSFLIB_GetLibWorkPtr()->errCode = code;
    return code;
}

int MWSFD_GetErrCode(void)
{
    return MWSFLIB_GetLibWorkPtr()->errCode;
}

int mwPlySfdInit(int vrate)
{
    SfdInitPrm prm = mwsfd_sfd_iprm;
    int result;

    prm.vrate = vrate;
    if (SFD_IsVersionCompatible("1.946", sizeof(SfdPly)) != 1) {
        MWSFSVM_Error("E011081 mwPlySfdInit: Not compatible SFD Version.");
        return -1;
    }
    if (SFD_Init(&prm) != 0) {
        return MWSFLIB_SetErrCode(MWSFD_ERR_SFD_INIT);
    }
    result = SFD_SetErrFn(0, MWSFLIB_SfdErrFunc, 0);
    if (result != 0) {
        result = MWSFLIB_SetErrCode(MWSFD_ERR_SFD_SETERRFN);
    }
    return result;
}

int mwPlySfdFinish(void)
{
    SFD_Finish();
    return 0;
}

/* no function reads it */
const char mwsfd_err_codec_size[] = "E4041601 mwPlySfdInit: MwsfdFrmCodec size is wrong.";

/* SFD's error callback: keeps the last handles and the codes (mwsfd_err_hist), and hands a text for the code to the
 * application's error function. */
void MWSFLIB_SfdErrFunc(void *obj, int code)
{
    MwsfdPly *ply;
    void *sfd;
    char *msg = 0;

    if (obj != 0) {
        ply = obj;
        sfd = mwPlyGetSfdHn(ply);
        mwsfd_err_mwsfdhn = (int)ply;
        mwsfd_err_sfdhn = (int)sfd;
    } else {
        ply = 0;
        sfd = 0;
        mwsfd_err_mwsfdhn = (int)ply;
        mwsfd_err_sfdhn = (int)sfd;
    }
    if (code != 0) {
        mwsfd_err_hist[mwsfd_err_hist_cnt] = code;
        if (mwsfd_err_hist_cnt < ERR_HIST_NUM - 1) {
            mwsfd_err_hist_cnt++;
        }
    }
    /* the codes the application can do something about have a text, the others are given as a number */
    switch (code) {
    case MPV_ERR_DATA_RECOVERED:
    case MPV_ERR_DATA:
        sprintf(mwsfd_err_text, "DATA ERROR(%08X)", code);
        break;
    case SFD_ERR_SCEMPEG:
        sprintf(mwsfd_err_text, "DEC ERROR(%08X): ", SFD_ERR_SCEMPEG);
        if (sfd != 0) {
            msg = SFD_GetSceErrMessage(sfd);
        }
        if (msg != 0) {
            strncat(mwsfd_err_text, msg, 233); /* what surely fits into mwsfd_err_text */
        }
        break;
    case SFD_ERR_PIC_SIZE:
    case SFD_ERR_FRM_SIZE:
        sprintf(mwsfd_err_text, "SFD ERROR(%08X): 'max_width, max_height' of creation parameter is small. Increase this value.", code);
        break;
    case SFD_ERR_SUPPLY_PRM:
    case SFD_ERR_RING_SIZE:
    case SFD_ERR_VIDEO_BUF_SMALL:
        sprintf(mwsfd_err_text, "SFD ERROR(%08X): Read buffer is small. Increase 'max_bps' of creation parameter.", code);
        break;
    case SFD_ERR_MPV_PARA:
        sprintf(mwsfd_err_text, "SFD ERROR(%08X): Frame pool size is incorrect. Set positive integer to 'nfrm_pool_wk' of creation parameter.", SFD_ERR_MPV_PARA);
        break;
    case SFD_ERR_ADXT_CREATE:
        sprintf(mwsfd_err_text, "SFD ERROR(%08X): Number of ADXT handles exceeds its maximum number. MWPLY handle uses one ADXT handle(stereo) for MWSFD_FTYPE_SFD.", SFD_ERR_ADXT_CREATE);
        break;
    default:
        sprintf(mwsfd_err_text, "SFD ERROR(%08X)", code);
        break;
    }
    MWSFSVM_Error(mwsfd_err_text);
}

int MWSFD_GetErrMwplyHn(void)
{
    return mwsfd_err_mwsfdhn;
}

void MWSFLIB_SetSeekFlg(int flag)
{
    MWSFLIB_GetLibWorkPtr()->seekFlg = flag;
}

int MWSFLIB_GetSeekFlg(void)
{
    return MWSFLIB_GetLibWorkPtr()->seekFlg;
}

void mwply_SetTimeFn(MwsfdPly *ply, SfdExtClockFn get, int wrap, int ctx)
{
    SFD_SetExtClockFn(mwPlyGetSfdHn(ply), get, wrap, ctx);
}

void mwply_ExecTime(MwsfdPly *ply)
{
    if (ply != 0) {
        SFD_UpdateTime(mwPlyGetSfdHn(ply));
        return;
    }
    SFD_UpdateTime(0);
}
