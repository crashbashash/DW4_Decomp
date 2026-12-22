/* SFLIB: start and end of the SFD library, its errors and its lock. MWSFD calls SFD_Init and SFD_Finish. */
#include "dw4/cri/mcp.h"
#include "dw4/cri/mps.h"
#include "dw4/cri/sfd.h"
#include "dw4/cri/sfdply.h"
#include "dw4/cri/sj.h"
#include "dw4/cri/svm.h"

#define SFD_VERSION "\nCRI SFD/PS2EE Ver.1.946 Build:Oct  6 2004 11:36:10\n\0Append: GCC2096 SCE2810\n"

static SfdPly *sfd_hn_last = 0;
SfdLibInf SFLIB_libwork = {0};
static int sflib_sizeof_sfdhn = 0;
/* the build string's address, which nothing reads */
static char *volatile sfd_build_str;

int sflib_InitLibWork(SfdInitPrm *prm);
void sflib_InitResetPara(SfdLibInf *lib);
void sflib_InitErr(SfdErrInf *err);
void sflib_SetErrSub(SfdErrInf *err, int code);
void sflib_SetErrFnSub(SfdErrInf *err, SfdErrFn func, void *obj);
void sflib_InitBaseLib(int size);
void sflib_FinishBaseLib(void);
void sflib_InitSub(void);
void sflib_FinishSub(void);
void sflib_InitCs(void);
void sflib_FinishCs(void);

char *SFD_GetVersionStr(void) {
    return SFD_VERSION;
}

/* Whether the caller was built with the handle this library has. */
int SFD_IsVersionCompatible(void *work, int size) {
    return size == sizeof(SfdPly);
}

/* Starts the library with the application's parameters: the libraries under it, its own work and the stream modules. */
int SFD_Init(SfdInitPrm *prm) {
    int ret;

    sfd_build_str = SFD_VERSION;
    sflib_sizeof_sfdhn = sizeof(SfdPly);
    /* matching construct: without the empty statement the size is loaded into another register (natural: 18 words differ) */
    do { } while (0);
    sflib_InitBaseLib(sflib_sizeof_sfdhn);
    ret = sflib_InitLibWork(prm);
    if (ret != 0) {
        return ret;
    }
    sflib_InitSub();
    sflib_InitCs();
    return 0;
}

int sflib_InitLibWork(SfdInitPrm *prm) {
    SfdLibInf *lib = &SFLIB_libwork;
    int result;
    int i;

    UTY_MemsetDword(lib, 0, sizeof(SfdLibInf) / 4);
    MEM_Copy(lib->cond, SFPLY_cond_dfl, sizeof(lib->cond));
    lib->prm = *prm;
    lib->sysStat = 0;
    sflib_InitErr(&lib->err);
    SFTIM_Init(&lib->tim, prm->vrate);
    SFBUF_Init(&lib->buf);
    sflib_InitResetPara(lib);
    for (i = 0; i < SFD_NHN; i++) {
        lib->hn[i] = 0;
    }
    result = SFTRN_Init(&SFLIB_libwork.trn, prm->modules);
    if (result != 0) {
        return result;
    }
    return 0;
}

void sflib_InitResetPara(SfdLibInf *lib) {
    SfdResetInf *reset = &lib->reset;

    reset->active = 0;
    reset->adxt = 0;
}

/* Destroys the handles still open and shuts the library down; returns the first module error,
 * else the last destroy's result. */
int SFD_Finish(void) {
    int i;
    SfdPly **slot = SFLIB_libwork.hn;
    int ret = 0;
    int trnErr;

    for (i = 0; i < SFD_NHN; i++) {
        if (*slot != 0) {
            ret = SFD_Destroy(*slot);
        }
        slot++;
    }
    SFTIM_Finish(&SFLIB_libwork.tim);
    SFBUF_Finish(&SFLIB_libwork.buf);
    trnErr = SFTRN_Finish(&SFLIB_libwork.trn);
    sflib_FinishCs();
    sflib_FinishSub();
    sflib_FinishBaseLib();
    if (trnErr != 0) {
        return trnErr;
    }
    return ret;
}

void sflib_InitErr(SfdErrInf *err) {
    SFLIB_InitErrInf(err);
}

void SFLIB_InitErrInf(SfdErrInf *err) {
    err->func = 0;
    err->obj = 0;
    err->code = 0;
    err->errcnt = 0;
    err->rcvcnt = 0;
}

/* Records an error on the handle, whose state becomes negative, or without a handle on the library. Returns the code. */
int SFLIB_SetErr(void *sfd, int code) {
    SfdPly *hn = sfd;
    int ret = 0;

    if (code != 0) {
        if (hn == 0) {
            sflib_SetErrSub(&SFLIB_libwork.err, code);
        } else {
            sflib_SetErrSub(&hn->err, code);
            if (hn->stat > SFD_STAT_FREE) {
                hn->stat = -hn->stat;
            }
        }
        ret = code;
    }
    return ret;
}

void sflib_SetErrSub(SfdErrInf *err, int code) {
    if (err->code == 0) {
        err->code = code;
    }
    if (code != 0 && err->func != 0) {
        err->func(err->obj, code);
    }
}

int SFD_SetErrFn(void *sfd, SfdErrFn func, void *obj) {
    SfdPly *hn = sfd;

    if (hn == 0) {
        sflib_SetErrFnSub(&SFLIB_libwork.err, func, obj);
    } else {
        if (SFLIB_CheckHn(hn) != 0) {
            return SFLIB_SetErr(0, SFD_ERR_HN(SFD_FN_SET_ERR_FN));
        }
        sflib_SetErrFnSub(&hn->err, func, obj);
    }
    return 0;
}

void sflib_SetErrFnSub(SfdErrInf *err, SfdErrFn func, void *obj) {
    err->func = func;
    err->obj = obj;
}

int SFD_GetErrInf(SfdPly *hn, SfdErrInf *out) {
    if (hn == 0) {
        *out = SFLIB_libwork.err;
    } else {
        if (SFLIB_CheckHn(hn) != 0) {
            return SFLIB_SetErr(0, SFD_ERR_HN(SFD_FN_GET_ERR_INF));
        }
        *out = hn->err;
    }
    return 0;
}

/* 0 when the handle is in use, else -1. */
int SFLIB_CheckHn(void *sfd) {
    SfdPly *hn = sfd;
    sfd_hn_last = hn;
    if (hn == 0) {
        return -1;
    }
    return hn->stat != SFD_STAT_FREE ? 0 : -1;
}

/* Start and end of the library under this one, the stream joints over a ring. The size of a handle is passed in, but not
 * used. */
void sflib_InitBaseLib(int size) {
    SJRBF_Init();
}

void sflib_FinishBaseLib(void) {
    SJRBF_Finish();
}

void sflib_InitSub(void) {
    SFPLY_Init();
    SFHDS_Init();
}

void sflib_FinishSub(void) {
    SFHDS_Finish();
}

/* The lock against the server (SFLIB_LockCs) is that of SVM, so there is nothing to set up or to take down. */
void sflib_InitCs(void) {
}

void sflib_FinishCs(void) {
}

void SFLIB_LockCs(void *guard) {
    SVM_Lock();
}

void SFLIB_UnlockCs(void *guard) {
    SVM_Unlock();
}
