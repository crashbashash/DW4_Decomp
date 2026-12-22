/* CRI HTCI: the cvFs device for files of the host PC of a development kit, read through SRD. Its file cache keeps the
 * listed files open. The game reads from the disc only. */
#include "dw4/cri/cri_cvfs.h"
#include <string.h>
#include "dw4/cri/svm.h"
#include "dw4/cri/cri_srd.h"
#include "dw4/cri/htci.h"
#include "dw4/cri/adxmsg.h"
#include "dw4/sony/sifdev.h"

#define HTCI_MAX_OBJ 13
#define HTCI_SCT_SHIFT 11               /* log2(CVFS_SCT_LEN) */
#define HTCI_ROOT_DIR_SIZE 264
#define HTCI_LIST_SIZE 4096             /* the longest file list */
#define HTCI_PATH_SIZE 256
#define HTCI_DEV_NAME_LEN 16            /* how far a path is searched for the colon of a device name */
#define HTCI_WAIT_COUNT 0x2000          /* what htci_wait counts down, 32 a turn */
#define HTCI_MAX_STOP_WAIT 0x63fff6     /* turns before htCiStopTr gives up */
#define HTCI_OPEN_NOWAIT 0x8001         /* SCE_NOWAIT | SCE_RDONLY: a read returns at once */
/* What sceOpen returns besides a descriptor and an error. */
#define HTCI_ERR_IOP_VERSION 0x10004
#define HTCI_ERR_MAX_FD 19

/* The marks this file gives to SRD_SetHistory, by what it is about to do. */
enum {
    HTCI_MARK_READ_STATUS = 0x4000,
    HTCI_MARK_EXIST_OPEN = 0x4200,
    HTCI_MARK_EXIST_CLOSE = 0x4300,
    HTCI_MARK_SIZE_OPEN = 0x4400,
    HTCI_MARK_SIZE_CLOSE_FAILED = 0x4500,
    HTCI_MARK_SIZE_SEEK = 0x4600,
    HTCI_MARK_OPENED_SIZE_SEEK_SET = 0x4700,
    HTCI_MARK_OPENED_SIZE_SEEK_END = 0x4800,
    HTCI_MARK_OPEN = 0x4900,
    HTCI_MARK_CLOSE = 0x5000,
    HTCI_MARK_LIST_OPEN = 0x6000,
    HTCI_MARK_LIST_SEEK_END = 0x6100,
    HTCI_MARK_LIST_SEEK_SET = 0x6200,
    HTCI_MARK_LIST_READ = 0x6300,
    HTCI_MARK_LIST_CLOSE = 0x6400,
    HTCI_MARK_LIST_CLOSE_FAILED = 0x6500,
    HTCI_MARK_CACHE_SIZE_OPEN = 0x6600,
    HTCI_MARK_CACHE_OPEN = 0x6700,
    HTCI_MARK_CACHE_SIZE_CLOSE = 0x6800,
    HTCI_MARK_CACHE_CLOSE = 0x6900
};

typedef struct HtCiFile {
    signed char used;       /* 0x00 */
    signed char cached;     /* 0x01: found in the file cache, whose descriptor it uses */
    signed char stat;       /* 0x02: CvFsStat */
    signed char rsv;        /* 0x03 */
    long long size;         /* 0x08: bytes */
    int nsct;               /* 0x10 */
    int end_fg;             /* 0x14 */
    int fd;                 /* 0x18: Sony's descriptor */
    int pos;                /* 0x1c: in sectors */
    char *buf;              /* 0x20 */
    int reqsct;             /* 0x24: sectors the last read asked for, and those it gave */
    int rdsct;              /* 0x28 */
    SrdObj *srd;            /* 0x2c: the read in flight */
} HtCiFile;

typedef struct HtCiFileLoc {
    int fd;
    int size;
} HtCiFileLoc;

/* The file cache in the application's buffer: nent open files, then nent names of fnamelen + 1 bytes. */
typedef struct HtCiTable {
    int files;              /* HtCiFileLoc *; an int, as in DVCI */
    unsigned int nfile;
    int nent;
    int fnamelen;
} HtCiTable;

/* The entries that fit in size bytes, and the name of one. */
#define HTCI_FCACHE_NENT(size, fnamelen) ((size) / (sizeof(HtCiFileLoc) + (fnamelen) + 1))
#define HTCI_FCACHE_FNAME(files, no) \
    ((char *)(files) + (htci_dir_table.nent * sizeof(HtCiFileLoc) + (htci_dir_table.fnamelen + 1) * (no)))

void htCiExecServer(void);
void htCiEntryErrFunc(CvFsErrFn func, void *obj);
int htCiGetFileSize(const char *fname);
HtCiFile *htCiOpen(const char *fname, void *atr, int rw);
void htCiClose(HtCiFile *fh);
int htCiSeek(HtCiFile *fh, int offset, int origin);
int htCiTell(HtCiFile *fh);
int htCiReqRd(HtCiFile *fh, int nsct, char *buf);
void htCiStopTr(HtCiFile *fh);
int htCiGetStat(HtCiFile *fh);
int htCiGetSctLen(void);
int htCiGetNumTr(HtCiFile *fh);
int htCiIsExistFileOnHost(const char *name);
int htCiOptFn1(void *obj, int code);

static char *volatile htci_build = "\nHTCI/PS2EE Ver.2.69 Build:Oct  6 2004 11:47:42\n";
static CvFsErrFn htci_err_func = 0;
static void *htci_err_obj = 0;
static int htci_lock = 0;
static CvFsVtbl htci_vtbl = {
    htCiExecServer, htCiEntryErrFunc, htCiGetFileSize, 0,
    (CvFsOpenFn)htCiOpen, (CvFsFdFn)htCiClose, (CvFsSeekFn)htCiSeek, (CvFsFdIntFn)htCiTell,
    (CvFsXferFn)htCiReqRd, 0, (CvFsFdFn)htCiStopTr, (CvFsFdIntFn)htCiGetStat,
    (CvFsFdIntFn)htCiGetSctLen, 0, (CvFsFdIntFn)htCiGetNumTr, 0,
    htCiIsExistFileOnHost, 0, 0, 0, 0, 0, 0, 0, htCiOptFn1, 0
};
static HtCiFile htci_files[HTCI_MAX_OBJ] = {0};
static char htci_path[CVFS_PATH_SIZE] = {0};
static HtCiTable htci_dir_table = {0};
static int htci_open_mode = HTCI_OPEN_NOWAIT;
static int htci_debug_level = 0;
static char htci_root_dir[HTCI_ROOT_DIR_SIZE];
static char htci_prefix[40];
static char htci_list_buf[HTCI_LIST_SIZE];

long htCiGetFileSize64(const char *fname);
void htci_conv_fname(const char *name, char *out);
int htci_analysis_flist(char *buf, char *list, int nent, int fnamelen);
int open_file_all(HtCiFileLoc *files, int nfile);
int close_file_all(void);
void htci_init_flist(void);
void htci_get_finf(const char *name, HtCiFileLoc *loc);

void htCiSetFileSystem64(int sw)
{
    SRD_SetFilesystem64(sw);
}

int htCiGetFileSystem64(void)
{
    return SRD_GetFilesystem64();
}

void htCiSetLockHost(int sw)
{
    SRD_SetLockHost(sw);
}

int htCiGetLockHost(void)
{
    return SRD_GetLockHost();
}

CvFsVtbl *htCiGetInterface(void)
{
    htci_build;
    htCiSetRootDir(0);
    htCiSetAccessName(0);
    return &htci_vtbl;
}

/* A short pause, 256 turns of an empty loop, between two looks at a transfer. */
void htci_wait(void)
{
    int count;

    /* matching construct: > -1; natural (>= 0): 6 words differ */
    for (count = HTCI_WAIT_COUNT - 1; count > -1; count -= 32) {
    }
}

void htci_call_errfn(void *fh, const char *msg)
{
    if (htci_err_func != 0) {
        htci_err_func(htci_err_obj, msg, fh);
    }
}

int htci_is_exec_hn(void)
{
    int i;

    for (i = 0; i < HTCI_MAX_OBJ; i++) {
        if (htci_files[i].used == 1 && htci_files[i].stat == CVFS_STAT_TRANSFER) {
            return 1;
        }
    }
    return 0;
}

/* Whether a read of the file is still running, by asking Sony's driver; no when the driver reports an error.
 * A bug of the original: the driver gives 1 while it runs (srd_wait_hst), so the answer is the wrong way round. Nothing calls
 * this. The two history values are marks for SRD's debug print. */
int htci_is_exec_hn_one(HtCiFile *fh)
{
    int result;
    int busy;

    SRD_SetHistory(HTCI_MARK_READ_STATUS);
    result = SRD_SceIoctl(fh->fd, SRD_IOCTL_EXECUTING, &fh->end_fg);
    SRD_SetHistory(SRD_AFTER(HTCI_MARK_READ_STATUS));
    busy = 0;
    if (result >= 0) {
        busy = fh->end_fg != 1;
    }
    return busy;
}

/* Clears what the last sector of a read has past the end of the file. */
void htci_zero_padding(HtCiFile *fh, int nsct)
{
    unsigned long long end = ((unsigned long long)fh->pos + fh->reqsct) * CVFS_SCT_LEN;
    int npad;

    if (fh->size < end) {
        npad = end - fh->size;
        memset(fh->buf + (fh->reqsct * CVFS_SCT_LEN) - npad, 0, npad);
    }
}

void htCiExecHndl(HtCiFile *fh)
{
    if (fh->srd == 0) {
        return;
    }
    SVM_LockVar();
    switch (SRD_GetStat(fh->srd)) {
    case SRD_STAT_ERROR:
        fh->stat = CVFS_STAT_ERROR;
        SRD_Destroy(fh->srd);
        fh->srd = 0;
        break;
    case SRD_STAT_COMPLETE:
        fh->rdsct = fh->reqsct;
        fh->pos += fh->reqsct;
        fh->stat = CVFS_STAT_COMPLETE;
        SRD_Destroy(fh->srd);
        fh->srd = 0;
        break;
    case SRD_STAT_STOP:
        fh->stat = CVFS_STAT_STOP;
        SRD_Destroy(fh->srd);
        fh->srd = 0;
        break;
    case SRD_STAT_REQ: case SRD_STAT_READ:
        break;
    }
    SVM_UnlockVar();
}

void htCiExecServer(void)
{
    int i;

    if (SVM_TestAndSet(&htci_lock) != 0) {
        for (i = 0; i < HTCI_MAX_OBJ; i++) {
            if (htci_files[i].used == 1) {
                htCiExecHndl(&htci_files[i]);
            }
        }
        htci_lock = 0;
    }
}

void htCiEntryErrFunc(CvFsErrFn func, void *obj)
{
    htci_err_func = func;

    htci_err_obj = obj;
}

int htCiIsExistFileOnHost(const char *name)
{
    HtCiFileLoc loc;
    int fd;

    if (name == 0) {
        return 0;
    }
    htci_get_finf(name, &loc);
    if (loc.size == 0) {
        htci_conv_fname(name, htci_path);
        SRD_SetHistory(HTCI_MARK_EXIST_OPEN);
        fd = SRD_SceOpen(htci_path, SCE_RDONLY);
        SRD_SetHistory(SRD_AFTER(HTCI_MARK_EXIST_OPEN));
        if (fd < 0) {
            return 0;
        }
        SRD_SetHistory(HTCI_MARK_EXIST_CLOSE);
        SRD_SceClose(fd);
        SRD_SetHistory(SRD_AFTER(HTCI_MARK_EXIST_CLOSE));
    }
    return 1;
}

int htCiGetFileSize(const char *fname)
{
    return htCiGetFileSize64(fname);
}

/* The size of a file on the host in bytes, 0 when it cannot be opened: from the cache, or by a seek to its end. */
long htCiGetFileSize64(const char *fname)
{
    HtCiFileLoc loc;

    long size;
    int fd;

    if (fname == 0) {
        htci_call_errfn(0, "E0092704:fname is null.(htCiGetFileSize)");
        return 0;
    }
    htci_get_finf(fname, &loc);
    if (loc.size == 0) {
        htci_conv_fname(fname, htci_path);
        SRD_SetHistory(HTCI_MARK_SIZE_OPEN);
        fd = SRD_SceOpen(htci_path, SCE_RDONLY);
        SRD_SetHistory(SRD_AFTER(HTCI_MARK_SIZE_OPEN));
        if (fd < 0) {
            ADXMSG_PrintErr("HTCI: sceOpen failed. \"%s\"\n", htci_path);
            htci_call_errfn(0, "E0092705:sceOpen fail.(htCiGetFileSize)");
            return 0;
        }
        if (fd == HTCI_ERR_IOP_VERSION) {
            ADXMSG_PrintErr("HTCI: sceOpen failed. IOP Module version is invalid.\n");
            htci_call_errfn(0, "E0082101:sceOpen fail.(htCiGetFileSize)");
            return 0;
        }
        if (fd == HTCI_ERR_MAX_FD) {
            ADXMSG_PrintErr("HTCI: sceOpen failed. file desc is insufficient.\n");
            htci_call_errfn(0, "E0082101:sceOpen fail.(htCiGetFileSize)");
            return 0;
        }
        SRD_SetHistory(HTCI_MARK_SIZE_SEEK);
        SRD_SceLseek(fd, 0, SCE_SEEK_SET);
        SRD_SetHistory(SRD_AFTER(HTCI_MARK_SIZE_SEEK));
        SRD_SetHistory(HTCI_MARK_SIZE_SEEK);
        size = SRD_SceLseek(fd, 0, SCE_SEEK_END);
        SRD_SetHistory(SRD_AFTER(HTCI_MARK_SIZE_SEEK));
        if (size < 0) {
            htci_call_errfn(0, "E0092706:sceLseek fail.(htCiGetFileSize)");
            SRD_SetHistory(HTCI_MARK_SIZE_CLOSE_FAILED);
            SRD_SceClose(fd);
            SRD_SetHistory(SRD_AFTER(HTCI_MARK_SIZE_CLOSE_FAILED));
            return 0;
        }
        SRD_SetHistory(HTCI_MARK_CLOSE);
        fd = SRD_SceClose(fd);
        SRD_SetHistory(SRD_AFTER(HTCI_MARK_CLOSE));
        if (fd < 0) {
            htci_call_errfn(0, "E0092707:sceClose fail.(htCiGetFileSize)");
            return 0;
        }
    } else {
        size = loc.size;
    }
    return size;
}

/* The size of an open file by a seek to its end; 0 when that fails. The next read seeks for itself. */
long htci_get_fsize_opened(int fd)
{
    long result;

    SRD_SetHistory(HTCI_MARK_OPENED_SIZE_SEEK_SET);
    result = SRD_SceLseek(fd, 0, SCE_SEEK_SET);
    SRD_SetHistory(SRD_AFTER(HTCI_MARK_OPENED_SIZE_SEEK_SET));
    if (result < 0) {
        return 0;
    }
    SRD_SetHistory(HTCI_MARK_OPENED_SIZE_SEEK_END);
    result = SRD_SceLseek(fd, 0, SCE_SEEK_END);
    SRD_SetHistory(SRD_AFTER(HTCI_MARK_OPENED_SIZE_SEEK_END));
    if (result < 0) {
        return 0;
    }
    return result;
}

HtCiFile *htci_alloc(void)
{
    HtCiFile *found = 0;
    int i;

    for (i = 0; i < HTCI_MAX_OBJ; i++) {
        if (htci_files[i].used == 0) {
            found = &htci_files[i];
        }
    }
    return found;
}

void htci_free(HtCiFile *fh)
{
    memset(fh, 0, sizeof(HtCiFile));
}

HtCiFile *htCiOpen(const char *fname, void *atr, int rw)
{
    HtCiFileLoc loc;

    HtCiFile *fh;

    memset(&loc, 0, sizeof(loc));
    if (fname == 0) {
        htci_call_errfn(0, "E0092708:fname is null.(htCiOpen)");
        return 0;
    }
    if (rw != CVFS_OPEN_RD) {
        htci_call_errfn(0, "E0092709:rw is illigal.(htCiOpen)");
        return 0;
    }
    fh = htci_alloc();
    if (fh == 0) {
        htci_call_errfn(0, "E0092710:not enough handle resource.(htCiOpen)");
        return 0;
    }
    htci_get_finf(fname, &loc);
    if (loc.size == 0) {
        htci_conv_fname(fname, htci_path);
        ADXPS2_PrintfWarn("HTCI: File cache was not hit. \"%s\"\n", fname);
        fh->size = htCiGetFileSize64(fname);
        if (fh->size == 0) {
            return 0;
        }
        SRD_SetHistory(HTCI_MARK_OPEN);
        fh->fd = SRD_SceOpen(htci_path, htci_open_mode);
        SRD_SetHistory(SRD_AFTER(HTCI_MARK_OPEN));
        if (fh->fd < 0) {
            htci_call_errfn(0, "E0092711:sceOpen fail.(htCiOpen)");
            htci_free(fh);
            return 0;
        }
        fh->cached = 0;
    } else {
        fh->cached = 1;
        fh->fd = loc.fd;
        fh->size = loc.size;
    }
    fh->pos = 0;
    fh->buf = 0;
    fh->reqsct = 0;
    fh->nsct = (fh->size + CVFS_SCT_LEN - 1) >> HTCI_SCT_SHIFT;
    fh->end_fg = 0;
    fh->stat = CVFS_STAT_STOP;
    fh->used = 1;
    return fh;
}

void htCiClose(HtCiFile *fh)
{
    int result;

    if (fh != 0) {
        if ((unsigned char)fh->stat >= CVFS_STAT_TRANSFER) {
            htCiStopTr(fh);
        }
        if (fh->cached == 0) {
            SRD_SetHistory(HTCI_MARK_CLOSE);
            result = SRD_SceClose(fh->fd);
            SRD_SetHistory(SRD_AFTER(HTCI_MARK_CLOSE));
            if (result < 0) {
                ADXPS2_PrintfWarn("HTCI: Failed sceClose\n");
            }
        }
        fh->used = 0;
        htci_free(fh);
    }
}

int htCiSeek(HtCiFile *fh, int offset, int origin)
{
    int pos;

    if (fh == 0) {
        htci_call_errfn(fh, "E0092712:handl is null.");
        return 0;
    }
    if (origin == CVFS_SEEK_SET) {
        fh->pos = offset;
    } else if (origin == CVFS_SEEK_END) {
        fh->pos = fh->nsct + offset;
    } else if (origin == CVFS_SEEK_CUR) {
        fh->pos += offset;
    }
    pos = fh->pos;
    fh->rdsct = 0;
    if (pos >= fh->nsct) {
        pos = fh->nsct;
    }
    if (pos < 0) {
        pos = 0;
    }
    fh->pos = pos;
    return pos;
}

int htCiTell(HtCiFile *fh)
{
    if (fh == 0) {
        htci_call_errfn(0, "E0092712:handl is null.");
        return 0;
    }
    return fh->pos;
}

int htCiReqRd(HtCiFile *fh, int nsct, char *buf)
{
    unsigned long nbyte;

    if (fh == 0) {
        htci_call_errfn(fh, "E0092712:handl is null.");
        return 0;
    }
    if (nsct < 0) {
        htci_call_errfn(fh, "E0092713:nsct < 0.(htCiReqRd)");
        return 0;
    }
    if (buf == 0) {
        htci_call_errfn(fh, "E0092714:buf is null.(htCiReqRd)");
        return 0;
    }
    if (htci_is_exec_hn() == 1) {
        return 0;
    }
    if (fh->stat == CVFS_STAT_TRANSFER) {
        return 0;
    }
    if (nsct == 0) {
        fh->stat = CVFS_STAT_COMPLETE;
        return 0;
    }
    fh->srd = SRD_Create();
    if (fh->srd == 0) {
        return 0;
    }
    fh->buf = buf;
    fh->reqsct = (nsct < fh->nsct - fh->pos) ? nsct : fh->nsct - fh->pos;
    nbyte = nsct * CVFS_SCT_LEN;
    if (fh->size < nbyte) {
        nbyte = fh->size;
    }
    htci_zero_padding(fh, fh->reqsct);
    if (SRD_ReqRdHst(fh->srd, fh->fd, fh->pos, nbyte, buf) == 0) {
        return 0;
    }
    if (htci_open_mode == SCE_RDONLY) {
        SRD_WaitForExecServer();
        SRD_ExecServer();
        fh->pos += fh->reqsct;
        SRD_Destroy(fh->srd);
        fh->srd = 0;
        fh->stat = CVFS_STAT_COMPLETE;
        fh->rdsct = fh->reqsct;
    } else {
        fh->stat = CVFS_STAT_TRANSFER;
        fh->rdsct = 0;
    }
    fh->end_fg = 0;
    return fh->reqsct;
}

void htCiStopTr(HtCiFile *fh)
{
    int ntry = 0;

    if (fh == 0) {
        htci_call_errfn(0, "E0082401:handl is null.");
        return;
    }
    if ((unsigned char)fh->stat < CVFS_STAT_TRANSFER) {
        return;
    }
    if (fh->srd != 0) {
        SRD_Break(fh->srd);
    }
    while (1) {
        SRD_ExecServer();
        htCiExecServer();
        htCiGetStat(fh);
        if (fh->stat != CVFS_STAT_TRANSFER) {
            break;
        }
        if (++ntry > HTCI_MAX_STOP_WAIT) {
            ADXMSG_PrintErr("HTCI: htCiStopTr timeout.\r\n");
            break;
        }
        htci_wait();
    }
    fh->stat = CVFS_STAT_STOP;
    fh->rdsct = 0;
}

int htCiGetStat(HtCiFile *fh)
{
    if (fh == 0) {
        htci_call_errfn(0, "E0092712:handl is null.");
        return 0;
    }
    return fh->stat;
}

int htCiGetSctLen(void)
{
    return CVFS_SCT_LEN;
}

int htCiGetNumTr(HtCiFile *fh)
{
    if (fh == 0) {
        htci_call_errfn(0, "E0092712:handl is null.");
        return 0;
    }
    if (fh->stat == CVFS_STAT_COMPLETE) {
        return fh->rdsct * CVFS_SCT_LEN;
    }
    return 0;
}

long htci_get_filesize64(const char *fname)
{
    return htCiGetFileSize64(fname);
}

int htci_getnumtr_upper(HtCiFile *fh)
{
    unsigned long long size = (long long)fh->rdsct << HTCI_SCT_SHIFT;

    return (long long)(fh->size < size ? fh->size : size) >> 32;
}

int htci_getnumtr_lower(HtCiFile *fh)
{
    unsigned long long size = (long long)fh->rdsct << HTCI_SCT_SHIFT;

    return (int)((fh->size < size ? fh->size : size) & 0xFFFFFFFF);
}

int htci_filesize_upper(const char *fname)
{
    return htci_get_filesize64(fname) >> 32;
}

int htci_filesize_lower(const char *fname)
{
    return (int)(htci_get_filesize64(fname) & 0xFFFFFFFF);
}

int htCiOptFn1(void *obj, int code)
{
    int result = 0;

    if (obj == 0) {
        return 0;
    }
    switch (code) {
    case CVFS_OPT_NUM_TR64_HIGH:
        result = htci_getnumtr_upper(obj);
        break;
    case CVFS_OPT_NUM_TR64_LOW:
        result = htci_getnumtr_lower(obj);
        break;
    case CVFS_OPT_FILE_SIZE64_HIGH:
        result = htci_filesize_upper(obj);
        break;
    case CVFS_OPT_FILE_SIZE64_LOW:
        result = htci_filesize_lower(obj);
        break;
    case CVFS_OPT_FILE_SIZE_EX64_HIGH:
        result = htci_filesize_upper(obj);
        break;
    case CVFS_OPT_FILE_SIZE_EX64_LOW:
        result = htci_filesize_lower(obj);
        break;
    case CVFS_OPT_FSYS64_INFO:
        result = 1;
        break;
    }
    return result;
}

/* Whether the path names a device, as "HST:" does: is there a colon near its beginning? */
int htci_is_inc_colon(const char *path)
{
    unsigned int len = strlen(path);
    unsigned int i;

    if (len > HTCI_DEV_NAME_LEN) {
        len = HTCI_DEV_NAME_LEN;
    }
    for (i = 0; i < len; i++) {
        if (path[i] == ':') {
            return 1;
        }
    }
    return 0;
}

int htci_is_bgn_host(const char *tag)
{
    char buf[6];

    memset(buf, 0, 6);
    memcpy(buf, tag, 4);
    buf[5] = 0;
    return strcmp(buf, "host") == 0;
}

void htci_conv_fname(const char *name, char *out)
{
    char c;
    int len;
    int i;

    out[0] = 0;
    if (htci_is_inc_colon(name) == 0) {
        strcpy(out, htci_prefix);
    }
    if (htci_is_bgn_host(out) == 1) {
        strcat(out, htci_root_dir);
        c = htci_root_dir[strlen(htci_root_dir) - 1];
        if (c != '\\' && c != '/' && c != 0 && name[0] != '\\' && name[0] != '/') {
            strcat(out, "/");
        }
    }
    strcat(out, name);
    len = strlen(out);
    for (i = 0; i < len; i++) {
        if (out[i] == '\\') {
            out[i] = '/';
        }
    }
}

char htci_conv_cmp(char c)
{
    return ((c ^ '\\') != 0) ? c : '/';
}

int htci_charicmp(char a, char b)
{
    int ca = htci_conv_cmp(a);

    return ((ca ^ htci_conv_cmp(b)) != 0) ? -1 : 0;
}

int htci_stricmp(const char *a, const char *b)
{
    int len = strlen(a);
    int i;

    if (len != strlen(b)) {
        return -1;
    }
    for (i = 0; i < len; i++) {
        if (htci_charicmp(a[i], b[i]) != 0) {
            return -1;
        }
    }
    return 0;
}

/* Enters the names of a file list, one per line, into the cache in buf; returns how many. The list is changed. */
int htci_analysis_flist(char *buf, char *list, int nent, int fnamelen)
{
    int pos = 0;
    int start = 0;
    int count = 0;
    int len;
    char *fname;

    while (list[pos] != 0) {
        if (list[pos] == '\\') {
            list[pos] = '/';
        }
        if (list[pos] == '\n' || list[pos] == '\r' || list[pos] == 0) {
            if (list[pos + 1] == '\n' || list[pos + 1] == '\r' || list[pos + 1] == 0) {
                pos++;
            }
            len = pos - start;
            if (list[pos - 1] == '\n' || list[pos - 1] == '\r') {
                list[pos - 1] = 0;
            }
            fname = buf + (nent * sizeof(HtCiFileLoc) + count * (fnamelen + 1));
            memcpy(fname, list + start, len);
            if (fname[len - 1] != 0) {
                fname[len] = 0;
            }
            start = pos + 1;
            count++;
            if (count == nent) {
                break;
            }
        }
        pos++;
    }
    if (htci_dir_table.files == 0) {
        htci_dir_table.files = (int)buf;
        htci_dir_table.nfile = count;
        htci_dir_table.nent = nent;
        htci_dir_table.fnamelen = fnamelen;
    }
    return count;
}

int htci_load_flist(const char *name, void *buf)
{
    char path[HTCI_PATH_SIZE];
    int fd;

    long size;
    int result;

    memset(path, 0, HTCI_PATH_SIZE);
    htci_conv_fname(name, path);
    SRD_SetHistory(HTCI_MARK_LIST_OPEN);
    fd = SRD_SceOpen(path, SCE_RDONLY);
    SRD_SetHistory(SRD_AFTER(HTCI_MARK_LIST_OPEN));
    if (fd < 0) {
        return 0;
    }
    SRD_SetHistory(HTCI_MARK_LIST_SEEK_END);
    size = SRD_SceLseek(fd, 0, SCE_SEEK_END);
    SRD_SetHistory(SRD_AFTER(HTCI_MARK_LIST_SEEK_END));
    if (size < 0) {
        return 0;
    }
    SRD_SetHistory(HTCI_MARK_LIST_SEEK_SET);
    result = SRD_SceLseek(fd, 0, SCE_SEEK_SET);
    SRD_SetHistory(SRD_AFTER(HTCI_MARK_LIST_SEEK_SET));
    if (result < 0) {
        return 0;
    }
    if (size > HTCI_LIST_SIZE) {
        size = HTCI_LIST_SIZE;
    }
    SRD_SetHistory(HTCI_MARK_LIST_READ);
    result = SRD_SceRead(fd, buf, size);
    SRD_SetHistory(SRD_AFTER(HTCI_MARK_LIST_READ));
    if (result < 0) {
        SRD_SetHistory(HTCI_MARK_LIST_CLOSE_FAILED);
        SRD_SceClose(fd);
        SRD_SetHistory(SRD_AFTER(HTCI_MARK_LIST_CLOSE_FAILED));
        return 0;
    }
    SRD_SetHistory(HTCI_MARK_LIST_CLOSE);
    SRD_SceClose(fd);
    SRD_SetHistory(SRD_AFTER(HTCI_MARK_LIST_CLOSE));
    return 1;
}

/* Opens the files of the cache, HTCI_MAX_OBJ at the most; returns how many could be opened. */
int open_file_all(HtCiFileLoc *files, int nfile)
{
    char path[HTCI_PATH_SIZE];
    char *name;
    int i;
    int fd;
    int opened = 0;
    int failed = 0;

    memset(path, 0, HTCI_PATH_SIZE);
    if (nfile > HTCI_MAX_OBJ) {
        nfile = HTCI_MAX_OBJ;
    }
    for (i = 0; i < nfile; i++) {
        name = HTCI_FCACHE_FNAME(files, i);
        htci_conv_fname(name, path);
        if (name[0] == 0) {
            continue;
        }
        SRD_SetHistory(HTCI_MARK_CACHE_SIZE_OPEN);
        fd = SRD_SceOpen(path, SCE_RDONLY);
        SRD_SetHistory(SRD_AFTER(HTCI_MARK_CACHE_SIZE_OPEN));
        if (fd < 0) {
            failed++;
            ADXPS2_PrintfWarn("HTCI: \"%s\" can't Open.(sceOpen)\n", path);
            continue;
        }
        files[i].fd = fd;
        opened++;
        files[i].size = htci_get_fsize_opened(fd);
        ADXPS2_PrintfWarn("HTCI: \"%s\" Opened.(sceOpen)\n", name);
        SRD_SetHistory(HTCI_MARK_CACHE_SIZE_CLOSE);
        SRD_SceClose(fd);
        SRD_SetHistory(SRD_AFTER(HTCI_MARK_CACHE_SIZE_CLOSE));
        SRD_SetHistory(HTCI_MARK_CACHE_OPEN);
        SRD_SceOpen(path, htci_open_mode);  /* taken to give the same descriptor again */
        SRD_SetHistory(SRD_AFTER(HTCI_MARK_CACHE_OPEN));
    }
    ADXPS2_PrintfWarn("HTCI: Total %d files.\n", opened);
    if (failed > 0) {
        ADXMSG_PrintErr("HTCI: Error, Can't load all cache file.%c", '\n');
    }
    return opened;
}

int close_file_all(void)
{
    char path[HTCI_PATH_SIZE];

    HtCiFileLoc *files;
    char *name;
    unsigned int i;
    unsigned int nfile;
    int closed;
    int result;

    closed = 0;
    files = (HtCiFileLoc *)htci_dir_table.files;
    if (files == 0) {
        return 0;
    }
    nfile = htci_dir_table.nfile;
    for (i = 0; i < nfile; i++) {
        name = HTCI_FCACHE_FNAME(files, i);
        htci_conv_fname(name, path);
        if (name[0] == 0) {
            continue;
        }
        SRD_SetHistory(HTCI_MARK_CACHE_CLOSE);
        result = SRD_SceClose(files[i].fd);
        SRD_SetHistory(SRD_AFTER(HTCI_MARK_CACHE_CLOSE));
        if (result < 0) {
            ADXMSG_PrintErr("HTCI: \"%s\" can't Close.(sceClose)\n", path);
        } else {
            ADXMSG_PrintErr("HTCI: \"%s\" Closed.(sceClose)\n", path);
            closed++;
        }
    }
    ADXMSG_PrintErr("HTCI: Total %d files\n", closed);
    htci_init_flist();
    return 1;
}

void get_fstate(HtCiFileLoc *out, const char *name, HtCiFileLoc *files, int nfile)
{
    int i;

    for (i = 0; i < nfile; i++) {
        const char *fname = HTCI_FCACHE_FNAME(files, i);
        if (htci_stricmp(name, fname) == 0) {
            out->fd = files[i].fd;
            out->size = files[i].size;
            return;
        }
    }
    out->fd = 0;
    out->size = 0;
}

void htci_init_flist(void)
{
    memset(&htci_dir_table, 0, sizeof(HtCiTable));
}

void htci_get_finf(const char *name, HtCiFileLoc *loc)
{
    loc->fd = 0;
    loc->size = 0;
    if (htci_dir_table.files != 0) {
        get_fstate(loc, name, (HtCiFileLoc *)htci_dir_table.files, htci_dir_table.nfile);
    }
}

int htCiLoadFcache(const char *path, void *buf, unsigned int size, int fnamelen)
{
    int nfile;
    int found;
    int stride;

    memset(htci_list_buf, 0, HTCI_LIST_SIZE);
    if (htci_dir_table.files == 0) {
        htci_init_flist();
    }
    close_file_all();
    if (path == 0) {
        return 0;
    }
    if (buf == 0) {
        ADXPS2_PrintfWarn("HTCI: Invalidate filelist buffer pointer.\r\n", 0);
        return 0;
    }
    if (size == 0) {
        ADXPS2_PrintfWarn("HTCI: Invalidate filelist buffer size.\r\n", 0);
        return 0;
    }
    memset(buf, 0, size);
    if (htci_load_flist(path, htci_list_buf) == 0) {
        ADXPS2_PrintfWarn("HTCI: Can't read filelist file.(%s)\n", path);
        htci_call_errfn(0, "E0111501:can't read filelist.(htCiLoadDirInfo)");
        return 0;
    }
    nfile = htci_analysis_flist(buf, htci_list_buf, HTCI_FCACHE_NENT(size, fnamelen), fnamelen);
    stride = fnamelen + 1;
    found = open_file_all(buf, nfile);
    return HTCI_FCACHE_NENT(size, fnamelen) * sizeof(HtCiFileLoc) + found * stride;
}

int htCiIsExistFcache(const char *name)
{
    HtCiFileLoc loc;

    htci_get_finf(name, &loc);
    return loc.size != 0;
}

void htCiSetOpenMode(int mode)
{
    if (mode == 0) {
        htci_open_mode = HTCI_OPEN_NOWAIT;
    } else if (mode == 1) {
        htci_open_mode = SCE_RDONLY;
    } else {
        htci_open_mode = HTCI_OPEN_NOWAIT;
    }
}

void htCiSetRootDir(const char *path)
{
    if (path == 0) {
        htci_root_dir[0] = 0;
        return;
    }
    if (path[0] != '/' && path[0] != '\\') {
        strcpy(htci_root_dir, "/");
    } else {
        htci_root_dir[0] = 0;
    }
    strcpy(htci_root_dir, path);
}

char *htCiGetRootDir(void)
{
    return htci_root_dir;
}

void htCiSetAccessName(const char *prefix)
{
    if (prefix == 0) {
        strcpy(htci_prefix, "host:");
    } else {
        strcpy(htci_prefix, prefix);
    }
}

char *htCiGetAccessName(void)
{
    return htci_prefix;
}

int htci_get_opmode(void)
{
    return htci_open_mode;
}

void htCiSetOutputDebugLevel(int level)
{
    htci_debug_level = level;
}

int htCiGetOutputDebugLevel(void)
{
    return htci_debug_level;
}

static char htci_root_dir[HTCI_ROOT_DIR_SIZE] = {0};
static char htci_prefix[40] = {0};
