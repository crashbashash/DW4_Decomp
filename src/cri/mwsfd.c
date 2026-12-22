/* MWSFD: the Sofdec player library's core (MWSFD/PS2EE Ver.3.33s281). The version string, the work
 * area and its settings, the library init and finish over SFD and the SFD time hooks. */
#include "dw4/cri/cri_mwsfd.h"
#include <stdio.h>
#include <string.h>
#include "dw4/cri/sfd.h"
#include "dw4/cri/sfdmods.h"
#include "dw4/cri/cri_adxt.h"
#include "dw4/cri/lsc.h"
#include "dw4/cri/sj.h"

#define SFD_VERSION_WORK 14072

#define MWSFD_VERSION "\nMWSFD/PS2EE Ver.3.33s281 Build:Oct  6 2004 11:36:36\n\0Append: GCC2096 SCE2810\n"

static int mwsfd_init_cnt = 0;           /* init reference count */
int mwsfd_init_flag = 0;
static MwsfdWork mwsfd_work = {0};
static int mwsfd_err_mwsfdhn = 0;
static int mwsfd_err_sfdhn = 0;
static char *volatile mwsfd_version_ptr; /* set to the version string when the library is initialised */
static int mwsfd_err_hist[16];           /* the error codes SFD reported, in order (the last slot stays free) */
static int mwsfd_err_hist_cnt;
static char mwsfd_err_text[272];         /* the formatted SFD error report */
extern volatile int mwsfsvr_vsync_cnt2; /* bumped by the vsync server */

void LSC_EntryErrFunc(void (*fn)(void *obj, const char *msg), void *obj);
int mwPlySfdInit(int arg);

void mwsflib_LscErrFunc(void *obj, const char *msg);
void mwsflib_SetSvrFunc(MwsfdInitPrm *iprm);
void mwsflib_InitLibWork(MwsfdInitPrm *iprm);
void mwsflib_SetDefCond(MwsfdInitPrm *prm);
int mwPlySfdFinish(void);

char *MWSFD_GetVersionStr(void)
{
    return MWSFD_VERSION;
}

/* the default SFD init parameters: supply, system, video, video output, ADX audio, audio output and user
 * output modules */
static const SfdTrnModules mwsfd_sfd_modules = {
    {sfsup_handler, sfmps_handler, sfmpv_handler, sfvom_handler, sfadx_handler, sfaoap_handler, sfuo_handler}
};
static const SfdInitPrm mwsfd_sfd_iprm = {&mwsfd_sfd_modules, 59940};
const int mwsfd_sfd_reserved = 0x2B8;     /* no function reads it */

MwsfdWork *MWSFLIB_GetLibWorkPtr(void)
{
    return &mwsfd_work;
}

/* the SFD error callback: reports the message, ignoring the context */
void mwsflib_LscErrFunc(void *obj, const char *msg)
{
    MWSFSVM_Error(msg);
}

/* starts the library on the first call: the server, the resource and SFD layers and the error
 * hooks, with the display latency lowered by two frames; later calls only count */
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
            MWSFLIB_SetErrCode(-101);
            MWSFSVM_Error("E2005 mwPlyInitSfdFx: can't init GSC");
        }
        mwsflib_InitLibWork(&prm);
        mwsfsvr_vsync_cnt2 = 0;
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
    MWSFSVM_EntryIdVfunc(2, mwsfsvr_VsyncSvr, 0);
    MWSFSVM_EntryMainFunc(mwsfsvr_MainSvr, 0);
    MWSFSVM_EntryIdleFunc(mwsfsvr_IdleSvr, 0);
    mwsfsvr_SetVsyncHooks();
}

/* clears the work area and takes the init parameters, or the defaults (59.94 Hz, display cycle 1,
 * latency 1, no decode server) without them */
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
    work->waitSvrOnStart = 1;
}

void MWSFD_SetUsePicUsr(int enable)
{
    MWSFLIB_GetLibWorkPtr()->picUsrEnable = enable;
}

int MWSFD_GetUsePicUsr(void)
{
    return MWSFLIB_GetLibWorkPtr()->picUsrEnable;
}

void MWSFD_SetPauseBdr(int wait)
{
    MWSFLIB_GetLibWorkPtr()->waitSvrOnStart = wait;
}

int MWSFD_GetPauseBdr(void)
{
    return MWSFLIB_GetLibWorkPtr()->waitSvrOnStart;
}

void mwsflib_SetDefCond(MwsfdInitPrm *prm)
{
    MWSFD_SetCond(0, 27, (int)prm->vhz);
    MWSFD_SetCond(0, 7, 1);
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

/* checks the SFD library version, initialises it and installs the error callback */
int mwPlySfdInit(int arg)
{
    SfdInitPrm prm = mwsfd_sfd_iprm;
    int result;

    prm.vrate = arg;
    if (SFD_IsHnSize("1.946", SFD_VERSION_WORK) != 1) {
        MWSFSVM_Error("E011081 mwPlySfdInit: Not compatible SFD Version.");
        return -1;
    }
    if (SFD_Init(&prm) != 0) {
        return MWSFLIB_SetErrCode(-301);
    }
    result = SFD_SetErrFn(0, MWSFLIB_SfdErrFunc, 0);
    if (result != 0) {
        result = MWSFLIB_SetErrCode(-303);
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

/* the SFD error callback: keeps the player and SFD handles it was raised for and the code in the history,
 * then reports the code with the text for it. `ply` is set in each arm, as in the original: the copy in the
 * player arm stays a pseudo of its own, which local-alloc places in s0 across the call, so `code` takes s1 */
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
        if (mwsfd_err_hist_cnt < 15) {
            mwsfd_err_hist_cnt++;
        }
    }
    switch (code) {
    case -3:
    case -2:
        sprintf(mwsfd_err_text, "DATA ERROR(%08X)", code);
        break;
    case 0xff000f40:
        sprintf(mwsfd_err_text, "DEC ERROR(%08X): ", 0xff000f40);
        if (sfd != 0) {
            msg = SFD_GetSceErrMessage(sfd);
        }
        if (msg != 0) {
            strncat(mwsfd_err_text, msg, 233);
        }
        break;
    case 0xff000f17:
    case 0xff000f18:
        sprintf(mwsfd_err_text, "SFD ERROR(%08X): 'max_width, max_height' of creation parameter is small. Increase this value.", code);
        break;
    case 0xff000408:
    case 0xff00040c:
    case 0xff000f1c:
        sprintf(mwsfd_err_text, "SFD ERROR(%08X): Read buffer is small. Increase 'max_bps' of creation parameter.", code);
        break;
    case 0xff000f15:
        sprintf(mwsfd_err_text, "SFD ERROR(%08X): Frame pool size is incorrect. Set positive integer to 'nfrm_pool_wk' of creation parameter.", 0xff000f15);
        break;
    case 0xff000c04:
        sprintf(mwsfd_err_text, "SFD ERROR(%08X): Number of ADXT handles exceeds its maximum number. MWPLY handle uses one ADXT handle(stereo) for MWSFD_FTYPE_SFD.", 0xff000c04);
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
    MWSFLIB_GetLibWorkPtr()->workFlag = flag;
}

int MWSFLIB_GetSeekFlg(void)
{
    return MWSFLIB_GetLibWorkPtr()->workFlag;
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
