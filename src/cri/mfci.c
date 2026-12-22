/* CRI MFCI: the cvFs device for files that are in memory already. A file is named by the hexadecimal address and size
 * of its data, "xxxxxxxx.xxxxxxxx" (ADXT_StartMfs makes such names), and a read is a copy, done before mfCiReqRd
 * returns. */
#include "dw4/cri/cri_cvfs.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "dw4/cri/svm.h"
#include "dw4/cri/mfci.h"

#define MFCI_MAX_OBJ 40
#define MFCI_FNAME_LEN 17   /* address, dot, size */
#define MFCI_FNAME_DOT 8

typedef struct MfCiFile {
    signed char used;       /* 0x00 */
    signed char stat;       /* 0x01: CvFsStat */
    char rsv[2];            /* 0x02 */
    int sctsize;            /* 0x04 */
    int size;               /* 0x08: the data, in bytes and in sectors */
    int nsct;               /* 0x0c */
    int pos;                /* 0x10: in sectors */
    int nbyte;              /* 0x14: bytes the last read gave */
    int reqsct;             /* 0x18: sectors it asked for */
    char fname[20];         /* 0x1c */
    int ofst;               /* 0x30: where it started and its length, in bytes */
    int len;                /* 0x34 */
} MfCiFile;


void mfCiExecServer(void);
void mfCiEntryErrFunc(CvFsErrFn func, void *obj);
int mfCiGetFileSize(char *fname);
MfCiFile *mfCiOpen(const char *fname, void *atr, int rw);
void mfCiClose(MfCiFile *fh);
int mfCiSeek(MfCiFile *fh, int offset, int origin);
int mfCiTell(MfCiFile *fh);
int mfCiReqRd(MfCiFile *fh, int nsct, char *buf);
void mfCiStopTr(MfCiFile *fh);
char mfCiGetStat(MfCiFile *fh);
int mfCiGetSctLen(MfCiFile *fh);
void mfCiSetSctLen(MfCiFile *fh, int sctsize);
int mfCiGetNumTr(MfCiFile *fh);

static char *volatile mfci_build = "\nMFCI/PS2EE Ver.1.09 Build:Oct  6 2004 11:47:43\n";
static CvFsErrFn mfci_err_func = 0;
static void *mfci_err_obj = 0;
static CvFsVtbl mfci_vtbl = {
    mfCiExecServer, mfCiEntryErrFunc, (CvFsPathFn)mfCiGetFileSize, 0,
    (CvFsOpenFn)mfCiOpen, (CvFsFdFn)mfCiClose, (CvFsSeekFn)mfCiSeek, (CvFsFdIntFn)mfCiTell,
    (CvFsXferFn)mfCiReqRd, 0, (CvFsFdFn)mfCiStopTr, (CvFsFdIntFn)mfCiGetStat,
    (CvFsFdIntFn)mfCiGetSctLen, (CvFsSetSctLenFn)mfCiSetSctLen, (CvFsFdIntFn)mfCiGetNumTr, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0
};
static MfCiFile mfci_files[MFCI_MAX_OBJ] = {0};
static char mfci_msg[CVFS_PATH_SIZE] = {0};

void mfCrsLock(void)
{
    SVM_Lock();
}

void mfCrsUnlock(void)
{
    SVM_Unlock();
}

CvFsVtbl *mfCiGetInterface(void)
{
    mfci_build;
    return &mfci_vtbl;
}

void mfci_call_errfn(void *fh, const char *msg)
{
    if (mfci_err_func != 0) {
        mfci_err_func(mfci_err_obj, msg, fh);
    }
}

unsigned long mfci_strtoul(const char *str, char **end, int base)
{
    return strtoul(str, end, base);
}

/* A wrong name is reported and read all the same. */
char *mfci_get_adr_size(char *fname, int *size)
{
    char *cur;
    char *data;

    if (strlen(fname) != MFCI_FNAME_LEN) {
        sprintf(mfci_msg, "E01100308:length of '%s' is not 17 bytes.(mfci_get_adr_size)", fname);
        mfci_call_errfn(0, mfci_msg);
    }
    if (fname[MFCI_FNAME_DOT] != '.') {
        sprintf(mfci_msg, "E01100309:illegal file name format '%s'(mfci_get_adr_size)", fname);
        mfci_call_errfn(0, mfci_msg);
    }
    cur = fname;
    data = (char *)mfci_strtoul(cur, &cur, 16);
    if (*cur != 0) {
        cur++;
    }
    if (size != 0) {
        *size = mfci_strtoul(cur, &cur, 16);
    }
    return data;
}

/* Where a server would move a transfer on. Nothing to do: mfCiReqRd has copied everything before it returns. */
void mfCiExecHndl(MfCiFile *fh)
{
}

void mfCiExecServer(void)
{
    MfCiFile *fh = mfci_files;
    int i;

    for (i = 0; i < MFCI_MAX_OBJ; i++, fh++) {
        if (fh->used != 0) {
            mfCiExecHndl(fh);
        }
    }
}

void mfCiEntryErrFunc(CvFsErrFn func, void *obj)
{
    mfci_err_func = func;

    mfci_err_obj = obj;
}

int mfCiGetFileSize(char *fname)
{
    int size;

    mfci_get_adr_size(fname, &size);
    return size;
}

MfCiFile *mfci_alloc(void)
{
    MfCiFile *found = 0;
    int i;

    for (i = 0; i < MFCI_MAX_OBJ; i++) {
        if (mfci_files[i].used == 0) {
            found = &mfci_files[i];
            break;
        }
    }
    return found;
}

void mfci_free(MfCiFile *fh)
{
    memset(fh, 0, sizeof(MfCiFile));
}

void mfci_reset_hn(MfCiFile *fh)
{
    int size;

    fh->sctsize = CVFS_SCT_LEN;
    size = mfCiGetFileSize(fh->fname);
    fh->size = size;
    fh->nsct = (size + fh->sctsize - 1) / fh->sctsize;
    fh->used = 1;
    fh->reqsct = 0;
    fh->nbyte = 0;
    fh->stat = CVFS_STAT_STOP;
    fh->pos = 0;
}

MfCiFile *mfCiOpen(const char *fname, void *atr, int rw)
{
    MfCiFile *fh;

    if (fname == 0) {
        mfci_call_errfn(0, "E01100301:fname is null.(mfCiOpen)");
        return 0;
    }
    if (rw != CVFS_OPEN_RD) {
        mfci_call_errfn(0, "E01100302:rw is illigal.(mfCiOpen)");
        return 0;
    }
    fh = mfci_alloc();
    if (fh == 0) {
        mfci_call_errfn(0, "E01100303:not enough handle resource.(mfCiOpen)");
        return 0;
    }
    strcpy(fh->fname, fname);
    mfci_reset_hn(fh);
    return fh;
}

void mfCiClose(MfCiFile *fh)
{
    if (fh == 0) {
        return;
    }
    mfCiStopTr(fh);
    if (fh->used == 1) {
        fh->used = 0;
        mfci_free(fh);
    }
}

int mfCiSeek(MfCiFile *fh, int offset, int origin)
{
    int pos;

    if (fh == 0) {
        mfci_call_errfn(fh, "E01100305:handl is null.");
        return 0;
    }
    mfCrsLock();
    if (origin == CVFS_SEEK_SET) {
        fh->pos = offset;
    } else if (origin == CVFS_SEEK_END) {
        fh->pos = fh->nsct + offset;
    } else if (origin == CVFS_SEEK_CUR) {
        fh->pos += offset;
    }
    pos = fh->pos;
    if (pos >= fh->nsct) {
        pos = fh->nsct;
    }
    if (pos < 0) {
        pos = 0;
    }
    fh->pos = pos;
    mfCrsUnlock();
    return fh->pos;
}

int mfCiTell(MfCiFile *fh)
{
    if (fh == 0) {
        mfci_call_errfn(0, "E01100306:handl is null.");
        return 0;
    }
    return fh->pos;
}

int mfCiReqRd(MfCiFile *fh, int nsct, char *buf)
{
    char *data;
    int size;
    int rqsct;
    int ofst;
    int len;
    int valid;  /* what of it lies inside the data; the rest is cleared */

    if (fh == 0) {
        mfci_call_errfn(fh, "E01100307:handl is null.");
        return 0;
    }
    if (nsct < 0) {
        mfci_call_errfn(fh, "E01100308:nsct < 0.(mfCiReqRd)");
        return 0;
    }
    if (buf == 0) {
        mfci_call_errfn(fh, "E01100309:buf is null.(mfCiReqRd)");
        return 0;
    }
    if (nsct == 0) {
        fh->stat = CVFS_STAT_COMPLETE;
        return 0;
    }
    if (fh->stat == CVFS_STAT_TRANSFER) {
        return 0;
    }
    mfCrsLock();
    fh->nbyte = 0;
    rqsct = fh->nsct - fh->pos;
    if (nsct < rqsct) {
        rqsct = nsct;
    }
    fh->reqsct = rqsct;
    ofst = fh->pos * fh->sctsize;
    len = rqsct * fh->sctsize;
    if (len == 0) {
        fh->stat = CVFS_STAT_COMPLETE;
        mfCrsUnlock();
        return 0;
    }
    fh->ofst = ofst;
    fh->len = len;
    fh->stat = CVFS_STAT_TRANSFER;
    data = mfci_get_adr_size(fh->fname, &size);
    valid = (size - fh->ofst < fh->len) ? size - fh->ofst : fh->len;
    mfCrsUnlock();
    memcpy(buf, data + fh->ofst, fh->len);
    memset(buf + valid, 0, fh->len - valid);
    mfCrsLock();
    fh->stat = CVFS_STAT_COMPLETE;
    fh->pos += fh->reqsct;
    fh->nbyte = fh->reqsct * fh->sctsize;
    mfCrsUnlock();
    return fh->reqsct;
}

void mfCiStopTr(MfCiFile *fh)
{
    if (fh == 0) {
        mfci_call_errfn(0, "E0092912:handl is null.");
        return;
    }
    mfCrsLock();
    fh->stat = CVFS_STAT_STOP;
    mfCrsUnlock();
}

char mfCiGetStat(MfCiFile *fh)
{
    if (fh == 0) {
        mfci_call_errfn(fh, "E0092912:handl is null.");
        return 0;
    }
    return fh->stat;
}

int mfCiGetSctLen(MfCiFile *fh)
{
    if (fh == 0) {
        mfci_call_errfn(0, "E0040301:handl is null.");
        return 0;
    }
    return fh->sctsize;
}

void mfCiSetSctLen(MfCiFile *fh, int sctsize)
{
    int old;
    int pos;

    if (fh == 0) {
        mfci_call_errfn(fh, "E0040302:handl is null.");
        return;
    }
    pos = fh->pos;
    old = fh->sctsize;
    fh->sctsize = sctsize;
    fh->nsct = (fh->size + sctsize - 1) / sctsize;
    fh->pos = pos * old / sctsize;
    fh->nbyte = fh->reqsct * sctsize;
}

int mfCiGetNumTr(MfCiFile *fh)
{
    if (fh == 0) {
        mfci_call_errfn(0, "E0092912:handl is null.");
        return 0;
    }
    return fh->nbyte;
}

/* Opens a file without a name; nothing calls it. */
MfCiFile *mfCiOpenEntry(int entry, void *atr, int rw)
{
    MfCiFile *fh;

    if (entry <= 0) {
        mfci_call_errfn(0, "E1041001:invalid entry number.(mfCiOpenEntry)");
        return 0;
    }
    if (rw != CVFS_OPEN_RD) {
        mfci_call_errfn(0, "E1041002:rw is illigal.(mfCiOpenEntry)");
        return 0;
    }
    fh = mfci_alloc();
    if (fh == 0) {
        mfci_call_errfn(0, "E1041002:not enough handle resource.(mfCiOpenEntry)");
        return 0;
    }
    mfci_reset_hn(fh);
    return fh;
}
