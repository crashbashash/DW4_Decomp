#include "dw4/cri/mcp.h"
#include "dw4/cri/mps.h"
#include "dw4/cri/sfd.h"
#include "dw4/cri/sfdply.h"
#include "dw4/cri/sj.h"
#include "dw4/cri/svm.h"

#define SFD_HN_SIZE 14072

#define SFD_VERSION "\nCRI SFD/PS2EE Ver.1.946 Build:Oct  6 2004 11:36:10\n\0Append: GCC2096 SCE2810\n"

static SfdPly *sfd_cur_hn = 0;
SfdLibInf sfd_lib = {0};
static int sfd_hn_size = 0;
/* the build string's address, which nothing reads */
static char *volatile sfd_build_str;

int sfd_InitLib(SfdInitPrm *prm);
void sfd_InitResetInf(SfdLibInf *lib);
void sfd_InitErr(SfdErrInf *err);
void sfd_RecordError(SfdErrInf *err, int code);
void sfd_SetErrFn(SfdErrInf *err, SfdErrFn func, void *obj);
void sfd_InitSj(int size);
void sfd_FinishSj(void);
void sfd_InitModules(void);
void sfd_FinishModules(void);
void sfd_InitOther(void);
void sfd_FinishOther(void);

char *SFD_GetVersionStr(void) {
    return SFD_VERSION;
}

int SFD_IsHnSize(void *work, int size) {
    return size == SFD_HN_SIZE;
}

int SFD_Init(SfdInitPrm *prm) {
    int ret;

    sfd_build_str = SFD_VERSION;
    sfd_hn_size = SFD_HN_SIZE;
    /* matching construct: without the empty statement the size is loaded into another register */
    do { } while (0);
    sfd_InitSj(sfd_hn_size);
    ret = sfd_InitLib(prm);
    if (ret != 0) {
        return ret;
    }
    sfd_InitModules();
    sfd_InitOther();
    return 0;
}

int sfd_InitLib(SfdInitPrm *prm) {
    SfdLibInf *lib = &sfd_lib;
    int result;
    int i;

    UTY_MemsetDword(lib, 0, sizeof(SfdLibInf) / 4);
    MEM_Copy((char *)lib->cond, (const char *)SFPLY_cond_dfl, sizeof(lib->cond));
    lib->prm = *prm;
    lib->sysStat = 0;
    sfd_InitErr(&lib->err);
    SFTIM_Init(&lib->tim, prm->vrate);
    sfbuf_Init(&lib->buf);
    sfd_InitResetInf(lib);
    for (i = 7; i >= 0; i--) {
        lib->hn[i] = 0;
    }
    result = SFTRN_Init(&sfd_lib.trn, prm->modules);
    if (result != 0) {
        return result;
    }
    return 0;
}

void sfd_InitResetInf(SfdLibInf *lib) {
    SfdResetInf *reset = &lib->reset;

    reset->active = 0;
    reset->adxt = 0;
}

/* Destroys the handles still open and shuts the library down; returns the first module error,
 * else the last destroy's result. */
int SFD_Finish(void) {
    int i;
    SfdPly **hn = sfd_lib.hn;
    int ret = 0;
    int err;

    for (i = 7; i >= 0; i--) {
        if (*hn != 0) {
            ret = SFD_Destroy(*hn);
        }
        hn++;
    }
    SFTIM_Finish(&sfd_lib.tim);
    SFBUF_Finish(&sfd_lib.buf);
    err = SFTRN_Finish(&sfd_lib.trn);
    sfd_FinishOther();
    sfd_FinishModules();
    sfd_FinishSj();
    if (err != 0) {
        return err;
    }
    return ret;
}

void sfd_InitErr(SfdErrInf *err) {
    sfd_ClearErr(err);
}

void sfd_ClearErr(SfdErrInf *err) {
    err->func = 0;
    err->obj = 0;
    err->code = 0;
    err->errcnt = 0;
    err->rcvcnt = 0;
}

/* Records an error code on the handle (and makes its state non-positive) or, without a handle, on
 * the library; returns the code. */
int sfd_ReportError(void *sfd, int code) {
    SfdPly *hn = sfd;
    int ret = 0;

    if (code != 0) {
        if (hn == 0) {
            sfd_RecordError(&sfd_lib.err, code);
        } else {
            sfd_RecordError(&hn->err, code);
            if (hn->stat > 0) {
                hn->stat = -hn->stat;
            }
        }
        ret = code;
    }
    return ret;
}

void sfd_RecordError(SfdErrInf *err, int code) {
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
        sfd_SetErrFn(&sfd_lib.err, func, obj);
    } else {
        if (SFLIB_CheckHn(hn) != 0) {
            return sfd_ReportError(0, 0xFF000101);
        }
        sfd_SetErrFn(&hn->err, func, obj);
    }
    return 0;
}

void sfd_SetErrFn(SfdErrInf *err, SfdErrFn func, void *obj) {
    err->func = func;
    err->obj = obj;
}

int SFD_GetErrInf(SfdPly *hn, SfdErrInf *out) {
    if (hn == 0) {
        *out = sfd_lib.err;
    } else {
        if (SFLIB_CheckHn(hn) != 0) {
            return sfd_ReportError(0, 0xFF000102);
        }
        *out = hn->err;
    }
    return 0;
}

/* Remembers the handle as the current one; 0 when it is live, else -1. */
int SFLIB_CheckHn(void *sfd) {
    SfdPly *hn = sfd;
    sfd_cur_hn = hn;
    if (hn == 0) {
        return -1;
    }
    return hn->stat != 0 ? 0 : -1;
}

void sfd_InitSj(int size) {
    SJRBF_Init();
}

void sfd_FinishSj(void) {
    SJRBF_Finish();
}

void sfd_InitModules(void) {
    sfmpvps2_Init();
    SFHDS_Init();
}

void sfd_FinishModules(void) {
    SFHDS_Finish();
}

void sfd_InitOther(void) {
}

void sfd_FinishOther(void) {
}

void sfd_Lock(void *guard) {
    SVM_Lock();
}

void sfd_Unlock(void *guard) {
    SVM_Unlock();
}
