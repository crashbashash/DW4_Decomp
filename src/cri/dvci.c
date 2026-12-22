/* CRI DVCI: the cvFs device for the files of the disc, read through SRD. Finding a file on the disc takes long, so an
 * application can load a file list in advance (dvCiLoadFcache): the cache holds the place and size of every file in it,
 * and an open that hits it needs no search. */
#include "dw4/cri/cri_cvfs.h"
#include <stdlib.h>
#include <string.h>
#include "dw4/cri/svm.h"
#include "dw4/cri/cri_srd.h"
#include "dw4/cri/dvci.h"
#include "dw4/cri/htci.h"
#include "dw4/cri/adxmsg.h"
#include "dw4/sony/libkernl.h"

#define DVCI_MAX_OBJ 40
#define DVCI_ROOT_DIR_SIZE 264
#define DVCI_DIR_PATH_SIZE 128
#define DVCI_HOST_DEV "HST:"            /* a file list on the host PC begins with this */
#define DVCI_HOST_DEV_LEN 4
#define DVCI_LIST_SIZE 4096             /* the longest file list, two sectors */
#define DVCI_MAX_STOP_WAIT 0x9ffff      /* turns before dvCiStopTr gives up, about ten seconds */
#define DVCI_FNAME_LEN 17               /* a file named by place: "xxxxxxxx.xxxxxxxx", sector and sector count */
#define DVCI_FNAME_DOT 8
#define DVCI_NSCT_IMAGE 0x7fffffff      /* the length of the whole disc, opened as "DVD-ROM" */

/* The marks this file gives to SRD_SetHistory, by what it is about to do. */
enum {
    DVCI_MARK_SEARCH = 0x8000,
    DVCI_MARK_EXIST_SYNC = 0x8100,
    DVCI_MARK_SIZE_SYNC = 0x8200,
    DVCI_MARK_OPEN_SYNC = 0x8300,
    DVCI_MARK_SIZE32_SYNC = 0x8400,
    DVCI_MARK_LIST_SYNC = 0x9000,
    DVCI_MARK_LIST_SEARCH = 0x9100,
    DVCI_MARK_LIST_READ = 0x9200,
    DVCI_MARK_LIST_READ_SYNC = 0x9300,
    DVCI_MARK_CACHE_SYNC = 0x9400,
    DVCI_MARK_CACHE_SEARCH = 0x9500
};

typedef struct DvCiFile {
    signed char used;       /* 0x00 */
    signed char cached;     /* 0x01: found in the file cache */
    signed char stat;       /* 0x02: CvFsStat */
    char rsv;               /* 0x03 */
    unsigned int size;      /* 0x04: bytes */
    int nsct;               /* 0x08 */
    int pos;                /* 0x0c: in sectors */
    int reqsct;             /* 0x10: sectors the last read asked for, and those it gave */
    int rdsct;              /* 0x14 */
    char *buf;              /* 0x18 */
    SrdObj *srd;            /* 0x1c: the read in flight */
    sceCdlFILE fp;          /* 0x20 */
    sceCdRMode rmode;       /* 0x44 */
} DvCiFile;

typedef struct DvCiFileLoc {
    unsigned int lsn;
    unsigned int size;
} DvCiFileLoc;

/* The file cache in the application's buffer: nent places, then nent names of fnamelen + 1 bytes. */
typedef struct DvCiTable {
    int files;              /* DvCiFileLoc *. matching construct: an int; natural: 17 words differ */
    int nfile;
    int nent;
    int fnamelen;
} DvCiTable;

/* The entries that fit in size bytes, and the name of one. */
#define DVCI_FCACHE_NENT(size, fnamelen) ((size) / (sizeof(DvCiFileLoc) + (fnamelen) + 1))
#define DVCI_FCACHE_FNAME(files, no) \
    ((char *)(files) + (dvci_dir_table.nent * sizeof(DvCiFileLoc) + (dvci_dir_table.fnamelen + 1) * (no)))

void dvCiExecServer(void);
void dvCiEntryErrFunc(CvFsErrFn func, void *obj);
int dvCiGetFileSize(const char *fname);
DvCiFile *dvCiOpen(const char *fname, void *atr, int rw);
void dvCiClose(DvCiFile *fh);
int dvCiSeek(DvCiFile *fh, int offset, int origin);
int dvCiTell(DvCiFile *fh);
int dvCiReqRd(DvCiFile *fh, int nsct, char *buf);
void dvCiStopTr(DvCiFile *fh);
int dvCiGetStat(DvCiFile *fh);
int dvCiGetSctLen(void);
int dvCiGetNumTr(DvCiFile *fh);
int dvCiIsExistFileOnDisc(const char *name);
int dvCiOptFn1(void *obj, int code);

static char *volatile dvci_build = "\nDVCI/PS2EE Ver.2.71 Build:Oct  6 2004 11:47:41\n";
static CvFsErrFn dvci_err_func = 0;
static void *dvci_err_obj = 0;
static int dvci_layer = 0;
static int dvci_lock = 0;
static CvFsVtbl dvci_vtbl = {
    dvCiExecServer, dvCiEntryErrFunc, dvCiGetFileSize, 0,
    (CvFsOpenFn)dvCiOpen, (CvFsFdFn)dvCiClose, (CvFsSeekFn)dvCiSeek, (CvFsFdIntFn)dvCiTell,
    (CvFsXferFn)dvCiReqRd, 0, (CvFsFdFn)dvCiStopTr, (CvFsFdIntFn)dvCiGetStat,
    (CvFsFdIntFn)dvCiGetSctLen, 0, (CvFsFdIntFn)dvCiGetNumTr, 0,
    dvCiIsExistFileOnDisc, 0, 0, 0, 0, 0, 0, 0, dvCiOptFn1, 0
};
static DvCiFile dvci_files[DVCI_MAX_OBJ] = {0};
static char dvci_path[CVFS_PATH_SIZE] = {0};
static DvCiTable dvci_dir_table = {0};
static sceCdRMode dvci_rdmode = {0};
static int dvci_rd_sync = 0;
static int dvci_debug_level = 0;
static char dvci_root_dir[DVCI_ROOT_DIR_SIZE];
static char dvci_dir_path[DVCI_DIR_PATH_SIZE];
static char dvci_list_buf[DVCI_LIST_SIZE];

void dvci_to_large_to_yen(char *path);
void dvci_conv_fname(const char *name, char *path);
void get_fp_from_fname(sceCdlFILE *out, const char *name, DvCiFileLoc *files, int nfile);
int dvci_get_fstate(const char *name, sceCdlFILE *fp);

CvFsVtbl *dvCiGetInterface(void)
{
    dvci_build;
    dvCiSetRootDir(0);
    return &dvci_vtbl;
}

void dvci_call_errfn(void *fh, const char *msg)
{
    if (dvci_err_func != 0) {
        dvci_err_func(dvci_err_obj, msg, fh);
    }
}

int dvCiCdSearchFile(sceCdlFILE *fp, const char *name)
{
    int result;

    SRD_SetHistory(DVCI_MARK_SEARCH);
    result = sceCdLayerSearchFile(fp, name, dvci_layer);
    SRD_SetHistory(SRD_AFTER(DVCI_MARK_SEARCH));
    return result;
}

int dvci_is_exec_hn(void)
{
    int i;

    for (i = 0; i < DVCI_MAX_OBJ; i++) {
        if (dvci_files[i].used == 1 && dvci_files[i].stat == CVFS_STAT_TRANSFER) {
            return 1;
        }
    }
    return 0;
}

/* Takes over how the read of a file stands in SRD; once it has ended, well or not, the request is given back. */
void dvCiExecHndl(DvCiFile *fh)
{
    if (fh->srd == 0)
        return;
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

void dvCiExecServer(void)
{
    int i;

    if (SVM_TestAndSet(&dvci_lock) != 0) {
        for (i = 0; i < DVCI_MAX_OBJ; i++) {
            if (dvci_files[i].used == 1) {
                dvCiExecHndl(&dvci_files[i]);
            }
        }
        dvci_lock = 0;
    }
}

void dvCiEntryErrFunc(CvFsErrFn func, void *obj)
{
    dvci_err_func = func;

    dvci_err_obj = obj;
}

/* Capitals and backslashes, as the names on the disc are written. */
void dvci_to_large_to_yen(char *path)
{
    unsigned int len = strlen(path);
    unsigned int i;

    for (i = 0; i < len; i++) {
        if (path[i] == '/') {
            path[i] = '\\';
        }
        if ((unsigned char)path[i] >= 'a' && (unsigned char)path[i] <= 'z') {
            path[i] -= 'a' - 'A';
        }
    }
}

int dvCiIsExistFileOnDisc(const char *name)
{
    sceCdlFILE fp;

    if (name == 0) {
        return 0;
    }
    dvci_get_fstate(name, &fp);
    if (fp.size == 0) {
        dvci_conv_fname(name, dvci_path);
        SRD_SetHistory(DVCI_MARK_EXIST_SYNC);
        sceCdSync(SRD_CD_WAIT);
        SRD_SetHistory(SRD_AFTER(DVCI_MARK_EXIST_SYNC));
        if (dvCiCdSearchFile(&fp, dvci_path) == 0) {
            return 0;
        }
    }
    return 1;
}

int dvCiGetFileSize(const char *fname)
{
    sceCdlFILE fp;

    if (fname == 0) {
        dvci_call_errfn(0, "E0092901:fname is null.(dvCiGetFileSize)");
        return 0;
    }
    dvci_get_fstate(fname, &fp);
    if (fp.size == 0) {
        dvci_conv_fname(fname, dvci_path);
        SRD_SetHistory(DVCI_MARK_SIZE_SYNC);
        sceCdSync(SRD_CD_WAIT);
        SRD_SetHistory(SRD_AFTER(DVCI_MARK_SIZE_SYNC));
        if (dvCiCdSearchFile(&fp, dvci_path) == 0) {
            ADXMSG_PrintErr("DVCI: sceCdSearchFile failed. \"%s\"\n", dvci_path);
            dvci_call_errfn(0, "E0092902:can't find file.(dvCiGetFileSize)");
            return 0;
        }
    }
    return fp.size;
}

DvCiFile *dvci_alloc(void)
{
    DvCiFile *found = 0;
    int i;

    for (i = 0; i < DVCI_MAX_OBJ; i++) {
        if (dvci_files[i].used == 0) {
            found = &dvci_files[i];
        }
    }
    return found;
}

void dvci_free(DvCiFile *fh)
{
    memset(fh, 0, sizeof(DvCiFile));
}

DvCiFile *dvCiOpen(const char *fname, void *atr, int rw)
{
    DvCiFile *fh;
    int is_image;

    if (fname == 0) {
        dvci_call_errfn(0, "E0092908:fname is null.(dvCiOpen)");
        return 0;
    }
    if (rw != CVFS_OPEN_RD) {
        dvci_call_errfn(0, "E0092909:rw is illigal.(dvCiOpen)");
        return 0;
    }
    fh = dvci_alloc();
    if (fh == 0) {
        dvci_call_errfn(0, "E0092910:not enough handle resource.(dvCiOpen)");
        return 0;
    }
    is_image = dvci_get_fstate(fname, &fh->fp);
    if (fh->fp.size == 0) {
        dvci_conv_fname(fname, dvci_path);
        ADXMSG_PrintErr("DVCI: File cache was not hit. \"%s\"\n", dvci_path);
        SRD_SetHistory(DVCI_MARK_OPEN_SYNC);
        sceCdSync(SRD_CD_WAIT);
        SRD_SetHistory(SRD_AFTER(DVCI_MARK_OPEN_SYNC));
        if (dvCiCdSearchFile(&fh->fp, dvci_path) == 0) {
            dvci_call_errfn(0, "E0092911:sceCdSearchFile fail.(dvCiOpen)");
            dvci_free(fh);
            return 0;
        }
        fh->cached = 0;
    } else {
        fh->cached = 1;
    }
    fh->nsct = (fh->fp.size + CVFS_SCT_LEN - 1) / CVFS_SCT_LEN;
    fh->used = 1;
    fh->size = fh->fp.size;
    fh->pos = 0;
    fh->buf = 0;
    fh->reqsct = 0;
    fh->rdsct = 0;
    fh->stat = CVFS_STAT_STOP;
    fh->srd = 0;
    if (is_image == 1) {
        fh->nsct = DVCI_NSCT_IMAGE;
    }
    return fh;
}

void dvCiClose(DvCiFile *fh)
{
    if (fh != 0) {
        if ((unsigned char)fh->stat >= CVFS_STAT_TRANSFER) {
            dvCiStopTr(fh);
        }
        fh->used = 0;
        dvci_free(fh);
    }
}

int dvCiSeek(DvCiFile *fh, int offset, int origin)
{
    int pos;

    if (fh == 0) {
        dvci_call_errfn(fh, "E0092912:handl is null.");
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

int dvCiTell(DvCiFile *fh)
{
    if (fh == 0) {
        dvci_call_errfn(0, "E0092912:handl is null.");
        return 0;
    }
    return fh->pos;
}

int dvCiReqRd(DvCiFile *fh, int nsct, char *buf)
{
    int rqsct;
    int rest;
    int sync;

    if (fh == 0) {
        dvci_call_errfn(fh, "E0092912:handl is null.");
        return 0;
    }
    if (nsct < 0) {
        dvci_call_errfn(fh, "E0092913:nsct < 0.(dvCiReqRd)");
        return 0;
    }
    if (buf == 0) {
        dvci_call_errfn(fh, "E0092914:buf is null.(dvCiReqRd)");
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
    rest = fh->nsct - fh->pos;
    rqsct = nsct < rest ? nsct : rest;
    fh->rmode.trycount = dvci_rdmode.trycount;
    fh->rmode.spindlctrl = dvci_rdmode.spindlctrl;
    fh->rmode.datapattern = dvci_rdmode.datapattern;
    fh->buf = buf;
    fh->reqsct = rqsct;
    InvalidDCache(buf, buf + rqsct * CVFS_SCT_LEN - 1);
    if (SRD_ReqRdDvd(fh->srd, fh->fp.lsn + fh->pos, fh->reqsct, fh->buf, &fh->rmode) == 0) {
        SRD_Destroy(fh->srd);  /* A bug of the original: fh->srd stays set */
        return 0;
    }
    sync = dvci_rd_sync;
    if (sync == 1) {
        sceCdSync(SRD_CD_WAIT);
        SRD_WaitForExecServer();
        SRD_ExecServer();
        SRD_WaitComplete(fh->srd);
        SRD_Destroy(fh->srd);
        fh->srd = 0;
        fh->rdsct = nsct;
        fh->stat = sync;
        fh->pos += fh->reqsct;
    } else {
        fh->stat = CVFS_STAT_TRANSFER;
    }
    return fh->reqsct;
}

void dvCiStopTr(DvCiFile *fh)
{
    int ntry = 0;

    if (fh == 0) {
        dvci_call_errfn(0, "E0092912:handl is null.");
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
        dvCiExecServer();
        dvCiGetStat(fh);
        if (fh->stat != CVFS_STAT_TRANSFER) {
            break;
        }
        if (++ntry > DVCI_MAX_STOP_WAIT) {
            ADXMSG_PrintErr("DVCI: dvCiStopTr timeout. (10sec)\r\n");
            break;
        }
    }
    fh->stat = CVFS_STAT_STOP;
    fh->rdsct = 0;
}

int dvCiGetStat(DvCiFile *fh)
{
    if (fh == 0) {
        dvci_call_errfn(0, "E0092912:handl is null.");
        return 0;
    }
    return fh->stat;
}

int dvCiGetSctLen(void)
{
    return CVFS_SCT_LEN;
}

int dvCiGetNumTr(DvCiFile *fh)
{
    if (fh == 0) {
        dvci_call_errfn(0, "E0092912:handl is null.");
        return 0;
    }
    if (fh->stat == CVFS_STAT_COMPLETE) {
        return fh->rdsct * CVFS_SCT_LEN;
    }
    return 0;
}

void dvCiSetOutputDebugLevel(int level)
{
    dvci_debug_level = level;
}

int dvCiGetOutputDebugLevel(void)
{
    return dvci_debug_level;
}

void dvCiSetDvdLayer(unsigned int layer)
{
    dvci_layer = layer;

    if (layer >= 2) {
        dvci_layer = 0;
    }
}

int dvCiGetDvdLayer(void)
{
    return dvci_layer;
}

int dvci_getfilesize32(const char *fname)
{
    sceCdlFILE fp;

    dvci_get_fstate(fname, &fp);
    if (fp.size == 0) {
        dvci_conv_fname(fname, dvci_path);
        SRD_SetHistory(DVCI_MARK_SIZE32_SYNC);
        sceCdSync(SRD_CD_WAIT);
        SRD_SetHistory(SRD_AFTER(DVCI_MARK_SIZE32_SYNC));
        if (dvCiCdSearchFile(&fp, dvci_path) == 0) {
            ADXMSG_PrintErr("DVCI: sceCdSearchFile failed. \"%s\"\n", dvci_path);
            return 0;
        }
    }
    return fp.size;
}

/* The bytes read so far and the size of a file as CVFS wants them, in two halves of 32 bits. A file on the disc is never so large that
 * its size needs the upper one. */
int dvci_getnumtr_upper(DvCiFile *fh)
{
    return (long)fh->rdsct * CVFS_SCT_LEN >> 32;
}

int dvci_getnumtr_lower(DvCiFile *fh)
{
    return ((long long)fh->rdsct * CVFS_SCT_LEN) & 0xFFFFFFFF;
}

int dvci_filesize_upper(const char *fname)
{
    return 0;
}

int dvci_filesize_lower(const char *fname)
{
    return dvci_getfilesize32(fname);
}

/* obj is a handle for the transfer counts and a file name for the sizes. */
int dvCiOptFn1(void *obj, int code)
{
    int result = 0;

    if (obj == 0) {
        return 0;
    }
    switch (code) {
    case CVFS_OPT_NUM_TR64_HIGH:
        result = dvci_getnumtr_upper(obj);
        break;
    case CVFS_OPT_NUM_TR64_LOW:
        result = dvci_getnumtr_lower(obj);
        break;
    case CVFS_OPT_FILE_SIZE64_HIGH:
        result = dvci_filesize_upper(obj);
        break;
    case CVFS_OPT_FILE_SIZE64_LOW:
        result = dvci_filesize_lower(obj);
        break;
    case CVFS_OPT_FILE_SIZE_EX64_HIGH:
        result = dvci_filesize_upper(obj);
        break;
    case CVFS_OPT_FILE_SIZE_EX64_LOW:
        result = dvci_filesize_lower(obj);
        break;
    case CVFS_OPT_FSYS64_INFO:
        result = 1;
        break;
    }
    return result;
}

void dvci_conv_fname(const char *name, char *path)
{
    char c;

    strcpy(path, dvci_root_dir);
    c = *name;
    if (c != '/' && c != '\\') {
        strcat(path, "\\");
    }
    strcat(path, name);
    if (strcmp(path + strlen(path) - 2, ";1") != 0) {
        strcat(path, ";1");
    }
    dvci_to_large_to_yen(path);
}

char dvci_conv_cmp(char c)
{
    char upper = c;

    if ((unsigned int)(upper - 'a') < 26) {
        upper -= 'a' - 'A';
    }
    return ((c ^ '\\') != 0) ? upper : '/';
}

int dvci_charicmp(char a, char b)
{
    int ca = dvci_conv_cmp(a);

    return ((ca ^ dvci_conv_cmp(b)) != 0) ? -1 : 0;
}

int dvci_stricmp(const char *a, const char *b)
{
    int len = strlen(a);
    int i;

    if (len != strlen(b)) {
        return -1;
    }
    for (i = 0; i < len; i++) {
        if (dvci_charicmp(a[i], b[i]) != 0) {
            return -1;
        }
    }
    return 0;
}

/* Enters the names of a file list, one per line, into the cache in buf; returns how many. The list is changed. */
int dvci_analysis_flist(char *buf, char *list, int listlen, int nent, int fnamelen)
{
    int pos = 0;
    int start = 0;
    int count = 0;
    int len;
    char *fname;

    while (list[pos] != 0) {
        if (list[pos] == '\n' || list[pos] == 0) {
            if (list[pos + 1] == '\n' || list[pos + 1] == 0) {
                pos++;
            }
            len = pos - start;
            if (list[pos - 1] == '\n' || list[pos - 1] == '\r') {
                list[pos - 1] = 0;
            }
            if (list[pos - 2] == '\n' || list[pos - 2] == '\r') {
                list[pos - 2] = 0;
            }
            fname = buf + (nent * sizeof(DvCiFileLoc) + count * (fnamelen + 1));
            memcpy(fname, list + start, len);
            dvci_to_large_to_yen(fname);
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
        if (pos > listlen) {
            break;
        }
    }
    if (dvci_dir_table.files == 0) {
        dvci_dir_table.files = (int)buf;
        dvci_dir_table.nfile = count;
        dvci_dir_table.nent = nent;
        dvci_dir_table.fnamelen = fnamelen;
    }
    return count;
}

/* Reads the file list, from the host when its name begins with "HST:", else from the disc. */
int load_flist(const char *path, void *buf)
{
    sceCdlFILE fp;
    sceCdRMode mode;
    char dev[DVCI_HOST_DEV_LEN + 1];

    memcpy(dev, path, DVCI_HOST_DEV_LEN + 1);
    dev[DVCI_HOST_DEV_LEN] = 0;
    if (strcasecmp(dev, DVCI_HOST_DEV) == 0) {
        return htci_load_flist(path + DVCI_HOST_DEV_LEN, buf);
    }
    memset(dvci_dir_path, 0, DVCI_DIR_PATH_SIZE);
    dvci_conv_fname(path, dvci_dir_path);
    SRD_SetHistory(DVCI_MARK_LIST_SYNC);
    while (sceCdSync(SRD_CD_POLL) == 1) {
    }
    SRD_SetHistory(SRD_AFTER(DVCI_MARK_LIST_SYNC));
    SRD_SetHistory(DVCI_MARK_LIST_SEARCH);
    if (dvCiCdSearchFile(&fp, dvci_dir_path) == 0) {
        SRD_SetHistory(SRD_AFTER(DVCI_MARK_LIST_SEARCH));
        return 0;
    }
    SRD_SetHistory(SRD_AFTER_ELSE(DVCI_MARK_LIST_SEARCH));
    mode.trycount = 0;
    mode.spindlctrl = SRD_CD_SPIN_NOM;
    mode.datapattern = 0;
    mode.pad = 0;
    SRD_SetHistory(DVCI_MARK_LIST_READ);
    if (sceCdRead(fp.lsn, DVCI_LIST_SIZE / CVFS_SCT_LEN, buf, &mode) == 0) {
        SRD_SetHistory(SRD_AFTER(DVCI_MARK_LIST_READ));
        return 0;
    }
    SRD_SetHistory(SRD_AFTER_ELSE(DVCI_MARK_LIST_READ));
    SRD_SetHistory(DVCI_MARK_LIST_READ_SYNC);
    while (sceCdSync(SRD_CD_POLL) == 1) {
    }
    SRD_SetHistory(SRD_AFTER(DVCI_MARK_LIST_READ_SYNC));
    return 1;
}

/* Looks every cached name up on the disc; returns how many were there. */
int search_fstate(DvCiFileLoc *files, int nfile)
{
    sceCdlFILE fp;
    int missing = 0;
    int found = 0;
    int i;
    char *name;

    for (i = 0; i < nfile; i++) {
        name = DVCI_FCACHE_FNAME(files, i);
        if (*name == 0) {
            continue;
        }
        dvci_conv_fname(name, dvci_dir_path);
        SRD_SetHistory(DVCI_MARK_CACHE_SYNC);
        while (sceCdSync(SRD_CD_POLL) == 1) {
        }
        SRD_SetHistory(SRD_AFTER(DVCI_MARK_CACHE_SYNC));
        SRD_SetHistory(DVCI_MARK_CACHE_SEARCH);
        if (dvCiCdSearchFile(&fp, dvci_dir_path) == 1) {
            SRD_SetHistory(SRD_AFTER(DVCI_MARK_CACHE_SEARCH));
            found++;
            files[i].lsn = fp.lsn;
            files[i].size = fp.size;
            ADXPS2_PrintfWarn("DVCI: \"%s\" found.\n", name);
        } else {
            SRD_SetHistory(SRD_AFTER_ELSE(DVCI_MARK_CACHE_SEARCH));
            missing++;
            ADXPS2_PrintfWarn("DVCI: \"%s\" Not found.\n", name);
        }
    }
    ADXPS2_PrintfWarn("DVCI: Total %d files.\n", found);
    if (missing > 0) {
        ADXMSG_PrintErr("DVCI: Warning, Can't load all cache file.%c", '\n');
    }
    return found;
}

void get_fp_from_fname(sceCdlFILE *out, const char *name, DvCiFileLoc *files, int nfile)
{
    int i;

    for (i = 0; i < nfile; i++) {
        if (dvci_stricmp(name, DVCI_FCACHE_FNAME(files, i)) == 0) {
            out->lsn = files[i].lsn;
            out->size = files[i].size;
            return;
        }
    }
    out->lsn = 0;
    out->size = 0;
}

void dvci_init_flist(void)
{
    memset(&dvci_dir_table, 0, sizeof(DvCiTable));
}

int dvci_is_lsn_fname(const char *name)
{
    if (strlen(name) != DVCI_FNAME_LEN) {
        return 0;
    }
    return name[DVCI_FNAME_DOT] == '.';
}

int dvci_get_lsn_fname(const char *name, int *lsn, int *nsct)
{
    char *cur = (char *)name;

    *lsn = strtoul(cur, &cur, 16);
    if (*cur != 0) {
        cur++;
    }
    if (nsct != 0) {
        *nsct = strtoul(cur, &cur, 16);
    }
    ADXPS2_PrintfWarn("DVCI: \"%s\" opened. ", name);
    ADXPS2_PrintfWarn("LSN=%d, ", *lsn);
    ADXPS2_PrintfWarn("Size=%d[sector]\n", *nsct);
    return 1;
}

/* Finds a file without the disc: the whole disc, a file named by place, or one in the cache; else fp->size stays 0.
 * Returns 1 for the whole disc. */
int dvci_get_fstate(const char *name, sceCdlFILE *fp)
{
    int lsn;
    int nsct;

    if (strcmp("DVD-ROM", name) == 0) {
        fp->size = -1;
        fp->lsn = 0;
        ADXMSG_PrintErr("DVCI: CD/DVD-ROM Image opened%c\n", '.');
        return 1;
    }
    if (dvci_is_lsn_fname(name) == 1) {
        dvci_get_lsn_fname(name, &lsn, &nsct);
        fp->lsn = lsn;
        fp->size = nsct * CVFS_SCT_LEN;
        return 0;
    }
    fp->lsn = 0;
    fp->size = 0;
    if (dvci_dir_table.files != 0) {
        get_fp_from_fname(fp, name, (DvCiFileLoc *)dvci_dir_table.files, dvci_dir_table.nfile);
    }
    return 0;
}

/* Fills the file cache from a list on the disc; returns the bytes of buf it took. */
int dvCiLoadFcache(const char *path, char *buf, unsigned int size, int fnamelen)
{
    int nfile;
    int found;

    memset(dvci_list_buf, 0, DVCI_LIST_SIZE);
    if (dvci_dir_table.files != 0) {
        dvci_init_flist();
    }
    if (path == 0 || buf == 0 || size == 0) {
        dvci_init_flist();
    }
    if (path == 0) {
        return 0;
    }
    if (buf == 0) {
        ADXPS2_PrintfWarn("DVCI: Invalidate filelist buffer pointer.\r\n", 0);
        return 0;
    }
    if (size == 0) {
        ADXPS2_PrintfWarn("DVCI: Invalidate filelist buffer size.\r\n", 0);
        return 0;
    }
    memset(buf, 0, size);
    if (load_flist(path, dvci_list_buf) == 0) {
        ADXPS2_PrintfWarn("DVCI: Can't read filelist file.(%s)\n", path);
        dvci_call_errfn(0, "E0111501:can't read filelist.(dvCiLoadDirInfo)");
        return 0;
    }
    nfile = dvci_analysis_flist(buf, dvci_list_buf, DVCI_LIST_SIZE, DVCI_FCACHE_NENT(size, fnamelen), fnamelen);
    found = search_fstate((DvCiFileLoc *)buf, nfile);
    return DVCI_FCACHE_NENT(size, fnamelen) * sizeof(DvCiFileLoc) + found * (fnamelen + 1);
}

/* Fills the file cache from a list in memory; returns the bytes of buf it took. The names are looked up on the disc now, so that
 * opening one of them later needs no search. Without a list or a buffer the cache is emptied. */
int dvCiSetFcache(char *list, int listlen, char *buf, unsigned int size, int fnamelen)
{
    int nfile;
    int found;

    memset(dvci_list_buf, 0, DVCI_LIST_SIZE);
    if (dvci_dir_table.files != 0) {
        dvci_init_flist();
    }
    if (list == 0 || buf == 0 || listlen == 0 || size == 0) {
        dvci_init_flist();
    }
    if (list == 0) {
        return 0;
    }
    if (buf == 0) {
        ADXPS2_PrintfWarn("DVCI: Invalidate filelist buffer pointer.\r\n", 0);
        return 0;
    }
    if (listlen == 0 || size == 0) {
        ADXPS2_PrintfWarn("DVCI: Invalidate filelist buffer size.\r\n", 0);
        return 0;
    }
    nfile = dvci_analysis_flist(buf, list, listlen, DVCI_FCACHE_NENT(size, fnamelen), fnamelen);
    found = search_fstate((DvCiFileLoc *)buf, nfile);
    return DVCI_FCACHE_NENT(size, fnamelen) * sizeof(DvCiFileLoc) + found * (fnamelen + 1);
}

int dvCiIsExistFcache(const char *name)
{
    sceCdlFILE fp;

    dvci_get_fstate(name, &fp);
    return fp.lsn != 0;
}

void dvCiSetRdMode(int trycount, int spindlctrl, int datapattern, int mode)
{
    dvci_rdmode.trycount = trycount;
    dvci_rdmode.spindlctrl = spindlctrl;
    dvci_rdmode.datapattern = datapattern;
    dvci_rd_sync = mode;
}

void dvCiSetRootDir(const char *path)
{
    char c;

    if (path == 0) {
        dvci_root_dir[0] = 0;
        return;
    }
    if (path[0] != '/' && path[0] != '\\') {
        strcpy(dvci_root_dir, "\\");
    } else {
        dvci_root_dir[0] = 0;
    }
    strcat(dvci_root_dir, path);
    c = path[strlen(path) - 1];
    if (c == '/' || c == '\\') {
        dvci_root_dir[strlen(dvci_root_dir) - 1] = 0;
    }
}

char *dvCiGetRootDir(void)
{
    return dvci_root_dir;
}

int dvCiSetSeekPos(int lsn)
{
    return SRD_SetDvdSeekPos(lsn);
}

static char dvci_root_dir[DVCI_ROOT_DIR_SIZE] = {0};
static char dvci_dir_path[DVCI_DIR_PATH_SIZE] = {0};
