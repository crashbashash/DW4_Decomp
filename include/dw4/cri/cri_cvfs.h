/* CRI cvFs: the file-system layer that routes ADX file access to registered devices, by the "NAME:" a path begins with
 * or to the default device: DVCI (the disc), HTCI (the host) and MFCI (memory). Positions and sizes are in sectors. */
#ifndef DW4_CRI_CRI_CVFS_H
#define DW4_CRI_CRI_CVFS_H

#ifdef __cplusplus
extern "C" {
#endif

#define CVFS_MAX_HANDLES 40
#define CVFS_MAX_DEVICES 32
#define CVFS_DEV_NAME_SIZE 12
#define CVFS_DEF_DEV_SIZE 9
#define CVFS_PATH_SIZE 304
#define CVFS_SIZE_UNKNOWN 0x7FFFFFFF
#define CVFS_SCT_LEN 2048

/* What cvFsGetStat says of a file's last read or write. */
enum CvFsStat {
    CVFS_STAT_STOP = 0,
    CVFS_STAT_COMPLETE = 1,
    CVFS_STAT_TRANSFER = 2,
    CVFS_STAT_ERROR = 3
};

/* The access cvFsOpen asks for, and the origins cvFsSeek takes. */
#define CVFS_OPEN_RD 0
#define CVFS_SEEK_SET 0
#define CVFS_SEEK_CUR 1
#define CVFS_SEEK_END 2

/* Requests a device answers through its OptFn1 slot; the 64-bit sizes come in halves. */
enum CvFsOptCode {
    CVFS_OPT_SET_CUR_VOLUME = 1,
    CVFS_OPT_ADD_VOLUME = 2,
    CVFS_OPT_DEL_VOLUME = 3,
    CVFS_OPT_GET_NUM_FILES = 4,
    CVFS_OPT_GET_VOLUME_INFO = 5,
    CVFS_OPT_SET_DEF_VOL = 6,
    CVFS_OPT_IS_FULL_PATH = 100,
    CVFS_OPT_NUM_TR64_HIGH = 200,
    CVFS_OPT_NUM_TR64_LOW = 201,
    CVFS_OPT_FILE_SIZE64_HIGH = 202,
    CVFS_OPT_FILE_SIZE64_LOW = 203,
    CVFS_OPT_FILE_SIZE_EX64_HIGH = 204,
    CVFS_OPT_FILE_SIZE_EX64_LOW = 205,
    CVFS_OPT_FSYS64_INFO = 299,
    CVFS_OPT_FILE_SIZE_BY_HNDL = 300
};

/* hn is the device's handle the error is about, or 0. */
typedef void (*CvFsErrFn)(void *obj, const char *msg, void *hn);

/* The slot types of a device's interface table. fd is the device's own handle, whose type its functions name. */
typedef void (*CvFsEntryErrFuncFn)(CvFsErrFn func, void *obj);
typedef int (*CvFsPathFn)(const char *path);
typedef int (*CvFsGetFreeSizeFn)(void);
typedef void *(*CvFsOpenFn)(const char *fname, void *atr, int rw);
typedef void (*CvFsFdFn)(void *fd);
typedef int (*CvFsFdIntFn)(void *fd);
typedef int (*CvFsSeekFn)(void *fd, int offset, int origin);
typedef int (*CvFsXferFn)(void *fd, int nsct, void *buf);
typedef void (*CvFsSetSctLenFn)(void *fd, int len);
typedef int (*CvFsGetNumFilesFn)(void);
typedef int (*CvFsLoadDirInfoFn)(const char *path, void *work, int nfile);
typedef int (*CvFsGetFileSizeExFn)(const char *path, void *dir);
typedef int (*CvFsOptFn2)(void *fd, int code, int arg);

/* A device's interface table. */
typedef struct CvFsVtbl {
    void (*ExecServer)(void);
    CvFsEntryErrFuncFn EntryErrFunc;
    CvFsPathFn GetFileSize;
    CvFsGetFreeSizeFn GetFreeSize;
    CvFsOpenFn Open;
    CvFsFdFn Close;
    CvFsSeekFn Seek;
    CvFsFdIntFn Tell;
    CvFsXferFn ReqRd;
    CvFsXferFn ReqWr;
    CvFsFdFn StopTr;
    CvFsFdIntFn GetStat;
    CvFsFdIntFn GetSctLen;
    CvFsSetSctLenFn SetSctLen;
    CvFsFdIntFn GetNumTr;
    CvFsPathFn ChangeDir;
    CvFsPathFn IsExistFile;
    CvFsGetNumFilesFn GetNumFiles;
    CvFsLoadDirInfoFn LoadDirInfo;
    CvFsFdIntFn GetMaxByteRate;
    CvFsPathFn MakeDir;
    CvFsPathFn RemoveDir;
    CvFsPathFn DeleteFile;
    CvFsGetFileSizeExFn GetFileSizeEx;
    /* The request entry: its first argument is a handle, a CvFsOptPrm or a path depending on the
     * code, so it has no prototype (as in CRI's SDK). */
    int (*OptFn1)();
    CvFsOptFn2 OptFn2;
} CvFsVtbl;

typedef struct CvFsHandle {
    CvFsVtbl *vtbl;
    void *fd;
} CvFsHandle;

typedef struct CvFsDevice {
    CvFsVtbl *vtbl;
    char name[CVFS_DEV_NAME_SIZE];
} CvFsDevice;

/* What the entries of a CvFsOptPrm hold. */
enum CvFsOptPrmNo {
    CVFS_OPTPRM_IMAGE = 0,      /* handle of the image file */
    CVFS_OPTPRM_VOLUME = 1,     /* name of the volume, or of the device for the number of files */
    CVFS_OPTPRM_ARG = 2         /* where the volume's information goes; or the option for a new volume, which
                                 * the image device of CRI's kit of 2002 does not read */
};

/* The block the volume requests pass to OptFn1 (CRI's CVS_FS_OPTPRM). */
typedef struct CvFsOptPrm {
    void *prm[5];           /* CvFsOptPrmNo */
} CvFsOptPrm;

void cvFsCallUsrErrFn(void *obj, const char *msg, void *hn);
void cvFsError(const char *msg);
void cvFsInit(void);
void cvFsFinish(void);
void cvFsAddDev(char *devname, CvFsVtbl *(*get_if)(void), void *prm);
CvFsVtbl *addDevice(char *devname, CvFsVtbl *(*get_if)(void));
CvFsVtbl *getDevice(const char *devname);
void toUpperStr(char *str);
void cvFsDelDev(const char *devname);
void cvFsSetDefDev(char *devname);
int isExistDev(const char *devname, int len);
char *cvFsGetDefDev(void);
CvFsVtbl *variousProc(char *devname, char *fname, const char *path);
CvFsHandle *cvFsOpen(const char *path, void *atr, int rw);
CvFsHandle *allocCvFsHn(void);
void releaseCvFsHn(CvFsHandle *hdl);
void getDevName(char *devname, char *fname, const char *path);
void getDefDev(char *devname);
void cvFsClose(CvFsHandle *hdl);
int cvFsTell(CvFsHandle *hdl);
int cvFsSeek(CvFsHandle *hdl, int offset, int origin);
int cvFsReqRd(CvFsHandle *hdl, int nsct, void *buf);
int cvFsReqWr(CvFsHandle *hdl, int nsct, void *buf);
void cvFsStopTr(CvFsHandle *hdl);
void cvFsExecServer(void);
int cvFsGetStat(CvFsHandle *hdl);
int cvFsGetFileSize(const char *path);
int cvFsGetFileSizeEx(const char *path, void *dir);
int cvFsGetFileSizeByHndl(CvFsHandle *hdl);
int cvFsGetFreeSize(const char *devname);
int cvFsGetSctLen(CvFsHandle *hdl);
void cvFsSetSctLen(CvFsHandle *hdl, int len);
int cvFsGetNumTr(CvFsHandle *hdl);
int cvFsChangeDir(const char *path);
int cvFsIsExistFile(const char *path);
int cvFsGetNumFiles(const char *devname);
int cvFsLoadDirInfo(const char *path, void *work, int nfile);
int cvFsGetMaxByteRate(CvFsHandle *hdl);
int cvFsMakeDir(const char *path);
int cvFsRemoveDir(const char *path);
int cvFsDeleteFile(const char *path);
char *cvFsGetDevName(CvFsHandle *hdl);
void cvFsEntryErrFunc(CvFsErrFn func, void *obj);
int cvFsOptFn1(CvFsHandle *hdl, int code, int arg);
int cvFsOptFn2(CvFsHandle *hdl, int code, int arg);
int cvFsSetCurVolume(const char *devname, void *image);
int cvFsAddVolumeEx(const char *devname, const char *volume, void *image, int option);
int cvFsDelVolume(const char *devname, const char *volume);
int cvFsGetVolumeInfo(const char *devname, const char *volume, void *info);
void cvFsSetDefVol(const char *devname, const char *volume);
int isNeedDevName(const char *devname);
void addDevName(char *devname, char *fname);
int cvFsIsExistDevice(const char *devname);
long long cvFsGetNumTr64(CvFsHandle *hdl);
long long cvFsGetFileSize64(const char *path);
long long cvFsGetFileSizeEx64(const char *path, void *dir);
int cvFsGetFsys64Info(CvFsHandle *hdl);

#ifdef __cplusplus
}
#endif

#endif
