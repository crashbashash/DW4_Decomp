/* CRI cvFs: the file-system layer under ADX. A call finds the device a path names, or takes the handle's, and passes
 * the request to a slot of its interface table; an empty slot is an error. */
#include "dw4/cri/cri_cvfs.h"
#include <stdio.h>
#include <string.h>

#define CVFS_MAX_PATH (CVFS_PATH_SIZE - 7)

static char *volatile cvfs_build = "\nCVFS/PS2EE Ver.2.37 Build:Oct  6 2004 11:47:39\n";
static CvFsErrFn cvfs_errfn = 0;
static void *cvfs_errobj = 0;
static int cvfs_init_cnt = 0;
static CvFsHandle cvfs_handles[CVFS_MAX_HANDLES];
static CvFsDevice cvfs_devices[CVFS_MAX_DEVICES];
static char cvfs_defdev[CVFS_DEF_DEV_SIZE];
static char cvfs_path_work[CVFS_PATH_SIZE];

void cvFsCallUsrErrFn(void *obj, const char *msg, void *hn)
{
    if (cvfs_errfn != 0) {
        cvfs_errfn(cvfs_errobj, msg, hn);
    }
}

void cvFsError(const char *msg)
{
    cvFsCallUsrErrFn(&cvfs_errobj, msg, 0);
}

void cvFsInit(void)
{
    int i;

    cvfs_build;  /* read so that it is linked */
    if (cvfs_init_cnt == 0) {
        for (i = 0; i < CVFS_MAX_HANDLES; i++) {
            cvfs_handles[i].vtbl = 0;
            cvfs_handles[i].fd = 0;
        }
        for (i = CVFS_MAX_DEVICES - 1; i >= 0; i--) {
            cvfs_devices[i].name[0] = 0;
        }
        memset(cvfs_defdev, 0, sizeof(cvfs_defdev));
        cvfs_defdev[0] = 0;
    }
    cvfs_init_cnt++;
}

void cvFsFinish(void)
{
    int i;

    if (--cvfs_init_cnt != 0) {
        return;
    }
    for (i = 0; i < CVFS_MAX_HANDLES; i++) {
        if (cvfs_handles[i].vtbl != 0) {
            cvfs_handles[i].vtbl->Close(cvfs_handles[i].fd);
        }
        cvfs_handles[i].vtbl = 0;
        cvfs_handles[i].fd = 0;
    }
    for (i = CVFS_MAX_DEVICES - 1; i >= 0; i--) {
        cvfs_devices[i].name[0] = 0;
    }
    memset(cvfs_defdev, 0, sizeof(cvfs_defdev));
    cvfs_defdev[0] = 0;
}

void cvFsAddDev(char *devname, CvFsVtbl *(*get_if)(void), void *prm)
{
    CvFsVtbl *vtbl;

    cvfs_build;
    if (devname == 0) {
        cvFsError("cvFsAddDev #1:illegal device name");
        return;
    }
    if (get_if == 0) {
        cvFsError("cvFsAddDev #2:illegal I/F func name");
        return;
    }
    vtbl = addDevice(devname, get_if);
    if (vtbl == 0) {
        cvFsError("cvFsAddDev #3:failed added a device");
        return;
    }
    if (vtbl->EntryErrFunc != 0) {
        vtbl->EntryErrFunc(cvFsCallUsrErrFn, 0);
    }
}

CvFsVtbl *addDevice(char *devname, CvFsVtbl *(*get_if)(void))
{
    CvFsVtbl *vtbl;
    int i;

    toUpperStr(devname);
    vtbl = get_if();
    i = 0;
    if (getDevice(devname) != 0) {
        return vtbl;
    }
    for (; i < CVFS_MAX_DEVICES; i++) {
        if (cvfs_devices[i].name[0] == 0) {
            break;
        }
    }
    if (i == CVFS_MAX_DEVICES) {
        return 0;
    }
    cvfs_devices[i].vtbl = vtbl;
    memcpy(cvfs_devices[i].name, devname, strlen(devname) + 1);
    return vtbl;
}

CvFsVtbl *getDevice(const char *devname)
{
    unsigned int len = strlen(devname);
    unsigned int i;

    for (i = 0; i < CVFS_MAX_DEVICES; i++) {
        if (strncmp(devname, cvfs_devices[i].name, len) == 0) {
            return cvfs_devices[i].vtbl;
        }
    }
    return 0;
}

void toUpperStr(char *str)
{
    unsigned int len = strlen(str);
    unsigned int i;
    int c;

    for (i = 0; i < len + 1; i++) {
        c = ((unsigned char *)str)[i];
        if (c >= 'a' && c <= 'z') {
            str[i] = c - ('a' - 'A');
        }
    }
}

void cvFsDelDev(const char *devname)
{
    unsigned int len;
    unsigned int i;

    if (devname == 0) {
        cvFsError("cvFsDelDev #1:illegal device name");
        return;
    }
    len = strlen(devname);
    for (i = 0; i < CVFS_MAX_DEVICES; i++) {
        if (strncmp(devname, cvfs_devices[i].name, len) == 0) {
            cvfs_devices[i].name[0] = 0;
            return;
        }
    }
}

void cvFsSetDefDev(char *devname)
{
    int len;

    if (devname == 0) {
        cvFsError("cvFsSetDefDev #1:illegal device name");
        return;
    }
    len = strlen(devname);
    if (len == 0) {
        cvfs_defdev[0] = 0;
        return;
    }
    toUpperStr(devname);
    if (isExistDev(devname, len) == 1) {
        memcpy(cvfs_defdev, devname, len + 1);
        return;
    }
    cvFsError("cvFsSetDefDev #2:unknown device name");
}

int isExistDev(const char *devname, int len)
{
    int i;

    for (i = 0; i < CVFS_MAX_DEVICES; i++) {
        if (strncmp(devname, cvfs_devices[i].name, len) == 0) {
            return 1;
        }
    }
    return 0;
}

char *cvFsGetDefDev(void)
{
    return cvfs_defdev;
}

/* The device for a split path: the one named, or the default one, which an unknown name also gets, with the whole
 * path. */
CvFsVtbl *variousProc(char *devname, char *fname, const char *path)
{
    CvFsVtbl *vtbl;

    if (devname[0] == 0) {
        getDefDev(devname);
        if (devname[0] == 0) {
            return 0;
        }
    }
    addDevName(devname, fname);
    vtbl = getDevice(devname);
    if (vtbl == 0) {
        getDefDev(devname);
        vtbl = getDevice(devname);
        if (vtbl == 0) {
            return 0;
        }
        strcpy(fname, path);
    }
    return vtbl;
}

CvFsHandle *cvFsOpen(const char *path, void *atr, int rw)
{
    char devname[CVFS_PATH_SIZE];
    char fname[CVFS_PATH_SIZE];
    CvFsHandle *hdl;
    CvFsVtbl *vtbl;

    if (path == 0) {
        cvFsError("cvFsOpen #1:illegal file name");
        return 0;
    }
    getDevName(devname, fname, path);
    if (fname[0] == 0) {
        cvFsError("cvFsOpen #1:illegal file name");
        return 0;
    }
    hdl = allocCvFsHn();
    if (hdl == 0) {
        cvFsError("cvFsOpen #3:failed handle alloced");
        return 0;
    }
    /* true of no array: here and in the calls below this message never appears */
    if (devname == 0) {
        cvFsError("cvFsOpen #2:illegal device name");
        return 0;
    }
    vtbl = variousProc(devname, fname, path);
    hdl->vtbl = vtbl;
    if (vtbl == 0) {
        releaseCvFsHn(hdl);
        cvFsError("cvFsOpen #4:device not found");
        return 0;
    }
    if (vtbl->Open != 0) {
        hdl->fd = vtbl->Open(fname, atr, rw);
    } else {
        releaseCvFsHn(hdl);
        cvFsError("cvFsOpen #5:vtbl error");
        return 0;
    }
    if (hdl->fd == 0) {
        releaseCvFsHn(hdl);
        cvFsError("cvFsOpen #6:open failed");
        return 0;
    }
    return hdl;
}

CvFsHandle *allocCvFsHn(void)
{
    int i;

    for (i = 0; i < CVFS_MAX_HANDLES; i++) {
        if (cvfs_handles[i].fd == 0) {
            break;
        }
    }
    if (i == CVFS_MAX_HANDLES) {
        return 0;
    }
    return &cvfs_handles[i];
}

void releaseCvFsHn(CvFsHandle *hdl)
{
    hdl->fd = 0;
    hdl->vtbl = 0;
}

/* Splits "DEV:name"; one letter before the colon is a drive of a PC path and stays with the name. */
void getDevName(char *devname, char *fname, const char *path)
{
    int i;
    int j;

    if (path == 0) {
        return;
    }
    for (i = 0; i < CVFS_MAX_PATH && path[i] != ':' && path[i] != 0; i++) {
        devname[i] = path[i];
    }
    if (path[i] == 0) {
        devname[i] = 0;
        memcpy(fname, devname, strlen(devname) + 1);
        devname[0] = 0;
        return;
    }
    devname[i] = 0;
    i++;
    if (i == 2) {
        devname[0] = 0;
        i = 0;
    }
    for (j = i; j < CVFS_MAX_PATH && path[j] != 0; j++) {
        fname[j - i] = path[j];
    }
    fname[j - i] = 0;
    toUpperStr(devname);
}

void getDefDev(char *devname)
{
    unsigned int len = strlen(cvfs_defdev);

    if (cvfs_defdev[0] == 0) {
        devname[0] = 0;
        return;
    }
    memcpy(devname, cvfs_defdev, len + 1);
}

void cvFsClose(CvFsHandle *hdl)
{
    if (hdl == 0) {
        cvFsError("cvFsClose #1:handle error");
        return;
    }
    if (hdl->vtbl->Close != 0) {
        hdl->vtbl->Close(hdl->fd);
        releaseCvFsHn(hdl);
        return;
    }
    cvFsError("cvFsClose #2:vtbl error");
}

int cvFsTell(CvFsHandle *hdl)
{
    int pos;

    if (hdl == 0) {
        cvFsError("cvFsTell #1:handle error");
        return 0;
    }
    if (hdl->vtbl->Tell != 0) {
        pos = hdl->vtbl->Tell(hdl->fd);
    } else {
        pos = 0;
        cvFsError("cvFsTell #2:vtbl error");
    }
    return pos;
}

int cvFsSeek(CvFsHandle *hdl, int offset, int origin)
{
    int pos;

    if (hdl == 0) {
        cvFsError("cvFsSeek #1:handle error");
        return 0;
    }
    if (hdl->vtbl->Seek != 0) {
        pos = hdl->vtbl->Seek(hdl->fd, offset, origin);
    } else {
        pos = 0;
        cvFsError("cvFsSeek #2:vtbl error");
    }
    return pos;
}

int cvFsReqRd(CvFsHandle *hdl, int nsct, void *buf)
{
    int nreq;

    if (hdl == 0) {
        cvFsError("cvFsReqRd #1:handle error");
        return 0;
    }
    if (hdl->vtbl->ReqRd != 0) {
        nreq = hdl->vtbl->ReqRd(hdl->fd, nsct, buf);
    } else {
        nreq = 0;
        cvFsError("cvFsReqRd #2:vtbl error");
    }
    return nreq;
}

int cvFsReqWr(CvFsHandle *hdl, int nsct, void *buf)
{
    int nreq = 0;

    if (hdl == 0) {
        cvFsError("cvFsReqWr #1:handle error");
        return 0;
    }
    if (hdl->vtbl->ReqWr != 0) {
        nreq = hdl->vtbl->ReqWr(hdl->fd, nsct, buf);
    } else {
        cvFsError("cvFsReqWr #2:vtbl error");
    }
    return nreq;
}

void cvFsStopTr(CvFsHandle *hdl)
{
    if (hdl == 0) {
        cvFsError("cvFsStopTr #1:handle error");
        return;
    }
    if (hdl->vtbl->StopTr != 0) {
        hdl->vtbl->StopTr(hdl->fd);
        return;
    }
    cvFsError("cvFsStopTr #2:vtbl error");
}

void cvFsExecServer(void)
{
    int i;

    for (i = 0; i < CVFS_MAX_DEVICES; i++) {
        if (cvfs_devices[i].vtbl != 0 && cvfs_devices[i].vtbl->ExecServer != 0) {
            cvfs_devices[i].vtbl->ExecServer();
        }
    }
}

int cvFsGetStat(CvFsHandle *hdl)
{
    int stat = CVFS_STAT_ERROR;

    if (hdl == 0) {
        cvFsError("cvFsGetStat #1:handle error");
        return CVFS_STAT_ERROR;
    }
    if (hdl->vtbl->GetStat != 0) {
        stat = hdl->vtbl->GetStat(hdl->fd);
    } else {
        cvFsError("cvFsGetStat #2:vtbl error");
    }
    return stat;
}

int cvFsGetFileSize(const char *path)
{
    char devname[CVFS_PATH_SIZE];
    char fname[CVFS_PATH_SIZE];
    CvFsVtbl *vtbl;
    int size;

    if (path == 0) {
        cvFsError("cvFsGetFileSize #1:illegal file name");
        return 0;
    }
    getDevName(devname, fname, path);
    if (fname[0] == 0) {
        cvFsError("cvFsGetFileSize #1:illegal file name");
        return 0;
    }
    if (devname == 0) {
        cvFsError("cvFsGetFileSize #2:illegal device name");
        return 0;
    }
    vtbl = variousProc(devname, fname, path);
    if (vtbl == 0) {
        cvFsError("cvFsGetFileSize #3:device not found");  /* A bug of the original: it goes on without a table */
    }
    if (vtbl->GetFileSize != 0) {
        size = vtbl->GetFileSize(fname);
    } else {
        cvFsError("cvFsGetFileSize #4:vtbl error");
        return 0;
    }
    return size;
}

/* The size of a file in the directory `dir`, a record that cvFsLoadDirInfo has filled; ADXSTM of CRI's kit of 2002 calls it so.
 * No device here has this call. */
int cvFsGetFileSizeEx(const char *path, void *dir)
{
    char devname[CVFS_PATH_SIZE];
    char fname[CVFS_PATH_SIZE];
    CvFsVtbl *vtbl;
    int size;

    if (path == 0) {
        cvFsError("cvFsGetFileSizeEx #1:illegal file name");
        return 0;
    }
    getDevName(devname, fname, path);
    if (fname[0] == 0) {
        cvFsError("cvFsGetFileSizeEx #1:illegal file name");
        return 0;
    }
    if (devname == 0) {
        cvFsError("cvFsGetFileSizeEx #2:illegal device name");
        return 0;
    }
    vtbl = variousProc(devname, fname, path);
    if (vtbl == 0) {
        cvFsError("cvFsGetFileSizeEx #3:device not found");  /* A bug of the original: it goes on without a table */
    }
    if (vtbl->GetFileSizeEx != 0) {
        size = vtbl->GetFileSizeEx(fname, dir);
    } else {
        cvFsError("cvFsGetFileSizeEx #4:vtbl error");
        return 0;
    }
    return size;
}

/* The size of an open file, or CVFS_SIZE_UNKNOWN from a device that does not tell. */
int cvFsGetFileSizeByHndl(CvFsHandle *hdl)
{
    int size;

    if (hdl == 0) {
        cvFsError("cvFsGetFileSizeByHndl #1:illegal file handle");
        return -1;
    }
    size = CVFS_SIZE_UNKNOWN;
    if (hdl->vtbl->OptFn1 != 0) {
        size = hdl->vtbl->OptFn1(hdl->fd, CVFS_OPT_FILE_SIZE_BY_HNDL, 0, 0);
    }
    return size;
}

int cvFsGetFreeSize(const char *devname)
{
    char name[CVFS_PATH_SIZE];
    CvFsVtbl *vtbl;
    int len;
    int i;
    int size = 0;

    if (devname == 0 || devname[0] == 0) {
        getDefDev(name);
        if (name[0] == 0) {
            cvFsError("cvFsGetFreeSize #5:device not found");
            return 0;
        }
    } else {
        memcpy(name, devname, strlen(devname) + 1);
    }
    len = strlen(name);
    if (len <= 0) {
        cvFsError("cvFsGetFreeSize #5:device not found");
        return 0;
    }
    for (i = 0; i < CVFS_MAX_DEVICES; i++) {
        if (strncmp(name, cvfs_devices[i].name, len) == 0) {
            vtbl = cvfs_devices[i].vtbl;
            if (vtbl != 0) {
                if (vtbl->GetFreeSize != 0) {
                    size = vtbl->GetFreeSize();
                }
            } else {
                cvFsError("cvFsGetFreeSize #6:vtbl error");
                return 0;
            }
        }
    }
    return size;
}

int cvFsGetSctLen(CvFsHandle *hdl)
{
    int len = 0;

    if (hdl == 0) {
        cvFsError("cvFsGetSctLen #1:handle error");
        return 0;
    }
    if (hdl->vtbl->GetSctLen != 0) {
        len = hdl->vtbl->GetSctLen(hdl->fd);
    } else {
        cvFsError("cvFsGetSctLen #2:vtbl error");
    }
    return len;
}

void cvFsSetSctLen(CvFsHandle *hdl, int len)
{
    if (hdl == 0) {
        cvFsError("cvFsSetSctLen #3:handle error");
        return;
    }
    if (hdl->vtbl->SetSctLen != 0) {
        hdl->vtbl->SetSctLen(hdl->fd, len);
        return;
    }
    cvFsError("cvFsSetSctLen #4:vtbl error");
}

int cvFsGetNumTr(CvFsHandle *hdl)
{
    int ntr = 0;

    if (hdl == 0) {
        cvFsError("cvFsGetNumTr #1:handle error");
        return 0;
    }
    if (hdl->vtbl->GetNumTr != 0) {
        ntr = hdl->vtbl->GetNumTr(hdl->fd);
    } else {
        cvFsError("cvFsGetNumTr #2:vtbl error");
    }
    return ntr;
}

int cvFsChangeDir(const char *path)
{
    char devname[CVFS_PATH_SIZE];
    char fname[CVFS_PATH_SIZE];
    CvFsVtbl *vtbl;
    int result;

    if (path == 0) {
        cvFsError("cvFsChangeDir #1:illegal directory name");
        return -1;
    }
    getDevName(devname, fname, path);
    if (fname[0] == 0) {
        cvFsError("cvFsChangeDir #1:illegal directory name");
        return -1;
    }
    if (devname == 0) {
        cvFsError("cvFsChangeDir #2:illegal device name");
        return -1;
    }
    vtbl = variousProc(devname, fname, path);
    if (vtbl == 0) {
        cvFsError("cvFsChangeDir #3:device not found");  /* A bug of the original: it goes on without a table */
    }
    if (vtbl->ChangeDir != 0) {
        result = vtbl->ChangeDir(fname);
    } else {
        cvFsError("cvFsChangeDir #4:vtbl error");
        return -1;
    }
    return result;
}

int cvFsIsExistFile(const char *path)
{
    char devname[CVFS_PATH_SIZE];
    char fname[CVFS_PATH_SIZE];
    CvFsVtbl *vtbl;

    getDevName(devname, fname, path);
    if (fname[0] == 0) {
        cvFsError("cvFsIsExistFile #1:illegal file name");
        return 0;
    }
    if (devname == 0) {
        cvFsError("cvFsIsExistFile #2:illegal device name");
        return 0;
    }
    vtbl = variousProc(devname, fname, path);
    if (vtbl == 0) {
        cvFsError("cvFsIsExistFile #3:device not found");  /* A bug of the original: it goes on without a table */
    }
    if (vtbl->IsExistFile != 0) {
        return vtbl->IsExistFile(fname);
    }
    cvFsError("cvFsIsExistFile #4:vtbl error");
    return 0;
}

int cvFsGetNumFiles(const char *devname)
{
    CvFsOptPrm optprm;
    CvFsVtbl *vtbl;
    unsigned int len = strlen(devname);
    int nfile = 0;
    int i;

    for (i = 0; i < CVFS_MAX_DEVICES; i++) {
        if (strncmp(devname, cvfs_devices[i].name, len) != 0) {
            continue;
        }
        vtbl = cvfs_devices[i].vtbl;
        if (isNeedDevName(devname) != 0) {
            if (vtbl != 0 && vtbl->OptFn1 != 0) {
                optprm.prm[CVFS_OPTPRM_VOLUME] = (void *)devname;
                nfile = vtbl->OptFn1(&optprm, CVFS_OPT_GET_NUM_FILES, 0, 0);
                break;
            }
        } else {
            if (vtbl != 0 && vtbl->GetNumFiles != 0) {
                nfile = vtbl->GetNumFiles();
                break;
            }
        }
    }
    return nfile;
}

int cvFsLoadDirInfo(const char *path, void *work, int nfile)
{
    char devname[CVFS_PATH_SIZE];
    char fname[CVFS_PATH_SIZE];
    CvFsVtbl *vtbl;
    int nload;

    getDevName(devname, fname, path);
    nload = 0;
    if (devname[0] == 0) {
        getDefDev(devname);
        if (devname[0] == 0) {
            cvFsError("cvFsIsExistFile #2:illegal device name");
            return 0;
        }
    }
    addDevName(devname, fname);
    vtbl = getDevice(devname);
    if (vtbl != 0 && vtbl->LoadDirInfo != 0) {
        nload = vtbl->LoadDirInfo(path, work, nfile);
    }
    return nload;
}

int cvFsGetMaxByteRate(CvFsHandle *hdl)
{
    if (hdl == 0) {
        cvFsError("cvFsGetMaxByteRate #1:handle error");
    } else if (hdl->vtbl->GetMaxByteRate != 0) {
        return hdl->vtbl->GetMaxByteRate(hdl->fd);
    } else {
        cvFsError("cvFsGetMaxByteRate #2:vtbl error");
    }
    return 0;
}

int cvFsMakeDir(const char *path)
{
    char devname[48];  /* A bug of the original: too short, the other calls have CVFS_PATH_SIZE */
    char fname[48];
    CvFsVtbl *vtbl;
    int result;

    if (path == 0) {
        cvFsError("cvFsMakeDir #1:illegal directory name");
        return -1;
    }
    getDevName(devname, fname, path);
    if (fname[0] == 0) {
        cvFsError("cvFsMakeDir #1:illegal directory name");
        return -1;
    }
    if (devname == 0) {
        cvFsError("cvFsMakeDir #2:illegal device name");
        return -1;
    }
    vtbl = variousProc(devname, fname, path);
    if (vtbl == 0) {
        cvFsError("cvFsMakeDir #3:device not found");  /* A bug of the original: it goes on without a table */
    }
    if (vtbl->MakeDir != 0) {
        result = vtbl->MakeDir(fname);
    } else {
        cvFsError("cvFsMakeDir #4:vtbl error");
        return -1;
    }
    return result;
}

int cvFsRemoveDir(const char *path)
{
    char devname[CVFS_PATH_SIZE];
    char fname[CVFS_PATH_SIZE];
    CvFsVtbl *vtbl;
    int result;

    if (path == 0) {
        cvFsError("cvFsRemoveDir #1:illegal directory name");
        return -1;
    }
    getDevName(devname, fname, path);
    if (fname[0] == 0) {
        cvFsError("cvFsRemoveDir #1:illegal directory name");
        return -1;
    }
    if (devname == 0) {
        cvFsError("cvFsRemoveDir #2:illegal device name");
        return -1;
    }
    vtbl = variousProc(devname, fname, path);
    if (vtbl == 0) {
        cvFsError("cvFsRemoveDir #3:device not found");  /* A bug of the original: it goes on without a table */
    }
    if (vtbl->RemoveDir != 0) {
        result = vtbl->RemoveDir(fname);
    } else {
        cvFsError("cvFsRemoveDir #4:vtbl error");
        return -1;
    }
    return result;
}

int cvFsDeleteFile(const char *path)
{
    char devname[CVFS_PATH_SIZE];
    char fname[CVFS_PATH_SIZE];
    CvFsVtbl *vtbl;
    int result;

    if (path == 0) {
        cvFsError("cvFsDeleteFile #1:illegal file name");
        return -1;
    }
    getDevName(devname, fname, path);
    if (fname[0] == 0) {
        cvFsError("cvFsDeleteFile #1:illegal file name");
        return -1;
    }
    if (devname == 0) {
        cvFsError("cvFsDeleteFile #2:illegal device name");
        return -1;
    }
    vtbl = variousProc(devname, fname, path);
    if (vtbl == 0) {
        cvFsError("cvFsDeleteFile #3:device not found");  /* A bug of the original: it goes on without a table */
    }
    if (vtbl->DeleteFile != 0) {
        result = vtbl->DeleteFile(fname);
    } else {
        cvFsError("cvFsDeleteFile #4:vtbl error");
        return -1;
    }
    return result;
}

char *cvFsGetDevName(CvFsHandle *hdl)
{
    int i;

    if (hdl == 0) {
        cvFsError("cvFsGetDevName #1:vtbl error");
        return 0;
    }
    for (i = 0; i < CVFS_MAX_DEVICES; i++) {
        if (cvfs_devices[i].vtbl == hdl->vtbl) {
            break;
        }
    }
    /* A bug of the original: a miss is not checked for, and returns the name past the table. */
    return cvfs_devices[i].name;
}

void cvFsEntryErrFunc(CvFsErrFn func, void *obj)
{
    if (func == 0) {
        cvfs_errfn = 0;
        cvfs_errobj = 0;
        return;
    }
    cvfs_errfn = func;
    cvfs_errobj = obj;
}

/* A device's own requests for an open file (`code` is CVFS_OPT_*, with one argument). The result is the device's; 0 after an
 * error, which is reported for a missing handle or a device without such requests. */
int cvFsOptFn1(CvFsHandle *hdl, int code, int arg)
{
    int result = 0;

    if (hdl == 0) {
        cvFsError("cvFsOptFn1 #1:handle error");
        return 0;
    }
    if (hdl->vtbl->OptFn1 != 0) {
        result = hdl->vtbl->OptFn1(hdl->fd, code, arg);
    } else {
        cvFsError("cvFsOptFn1 #2:vtbl error");
    }
    return result;
}

int cvFsOptFn2(CvFsHandle *hdl, int code, int arg)
{
    int result = 0;

    if (hdl == 0) {
        cvFsError("cvFsOptFn2 #1:handle error");
        return 0;
    }
    if (hdl->vtbl->OptFn2 != 0) {
        result = hdl->vtbl->OptFn2(hdl->fd, code, arg);
    } else {
        cvFsError("cvFsOptFn2 #2:vtbl error");
    }
    return result;
}

int cvFsSetCurVolume(const char *devname, void *image)
{
    CvFsOptPrm optprm;
    CvFsVtbl *vtbl;

    if (devname == 0) {
        cvFsError("cvFsSetCurVolume #1:illegal device name");
        return -1;
    }
    if (image == 0) {
        cvFsError("cvFsSetCurVolume #2:illegal image handle");
        return -1;
    }
    vtbl = getDevice(devname);
    if (vtbl == 0) {
        cvFsError("cvFsSetCurVolume #3:device not found");
        return -1;
    }
    memset(&optprm, 0, sizeof(optprm));
    optprm.prm[CVFS_OPTPRM_IMAGE] = image;
    if (vtbl->OptFn1 != 0) {
        return vtbl->OptFn1(&optprm, CVFS_OPT_SET_CUR_VOLUME, 0, 0);
    }
    return -1;
}

int cvFsAddVolume(void)
{
    return 0;
}

int cvFsAddVolumeEx(const char *devname, const char *volume, void *image, int option)
{
    CvFsOptPrm optprm;
    CvFsVtbl *vtbl;

    if (devname == 0) {
        cvFsError("cvFsAddVolumeEx #1:illegal device name");
        return -1;
    }
    if (volume == 0) {
        cvFsError("cvFsAddVolumeEx #2:illegal volume name");
        return -1;
    }
    if (image == 0) {
        cvFsError("cvFsAddVolumeEx #3:illegal image handle");
        return -1;
    }
    vtbl = getDevice(devname);
    if (vtbl == 0) {
        cvFsError("cvFsAddVolumeEx #3:device not found");
        return -1;
    }
    memset(&optprm, 0, sizeof(optprm));
    optprm.prm[CVFS_OPTPRM_IMAGE] = image;
    optprm.prm[CVFS_OPTPRM_VOLUME] = (void *)volume;
    optprm.prm[CVFS_OPTPRM_ARG] = (void *)option;
    if (vtbl->OptFn1 != 0) {
        return vtbl->OptFn1(&optprm, CVFS_OPT_ADD_VOLUME, 0, 0);
    }
    return -1;
}

int cvFsDelVolume(const char *devname, const char *volume)
{
    CvFsOptPrm optprm;
    CvFsVtbl *vtbl;

    if (devname == 0) {
        cvFsError("cvFsDelVolume #1:illegal device name");
        return -1;
    }
    if (volume == 0) {
        cvFsError("cvFsDelVolume #2:illegal volume name");
        return -1;
    }
    vtbl = getDevice(devname);
    if (vtbl == 0) {
        cvFsError("cvFsDelVolume #3:device not found");
        return -1;
    }
    memset(&optprm, 0, sizeof(optprm));
    optprm.prm[CVFS_OPTPRM_VOLUME] = (void *)volume;
    if (vtbl->OptFn1 != 0) {
        return vtbl->OptFn1(&optprm, CVFS_OPT_DEL_VOLUME, 0, 0);
    }
    return -1;
}

int cvFsGetVolumeInfo(const char *devname, const char *volume, void *info)
{
    CvFsOptPrm optprm;
    CvFsVtbl *vtbl;

    if (devname == 0) {
        cvFsError("cvFsGetVolumeInfo #1:illegal device name");
        return -1;
    }
    if (volume == 0) {
        cvFsError("cvFsGetVolumeInfo #2:illegal volume name");
        return -1;
    }
    vtbl = getDevice(devname);
    if (vtbl == 0) {
        cvFsError("cvFsGetVolumeInfo #3:device not found");
        return -1;
    }
    memset(&optprm, 0, sizeof(optprm));
    optprm.prm[CVFS_OPTPRM_VOLUME] = (void *)volume;
    optprm.prm[CVFS_OPTPRM_ARG] = info;
    if (vtbl->OptFn1 != 0) {
        return vtbl->OptFn1(&optprm, CVFS_OPT_GET_VOLUME_INFO, 0, 0);
    }
    return -1;
}

void cvFsSetDefVol(const char *devname, const char *volume)
{
    CvFsOptPrm optprm;
    CvFsVtbl *vtbl;

    if (devname == 0) {
        cvFsError("cvFsSetDefVol #1:illegal device name");
        return;
    }
    if (volume == 0) {
        cvFsError("cvFsSetDefVol #2:illegal volume name");
        return;
    }
    vtbl = getDevice(devname);
    if (vtbl == 0) {
        cvFsError("cvFsSetDefVol #3:device not found");
        return;
    }
    memset(&optprm, 0, sizeof(optprm));
    optprm.prm[CVFS_OPTPRM_VOLUME] = (void *)volume;
    if (vtbl->OptFn1 != 0) {
        vtbl->OptFn1(&optprm, CVFS_OPT_SET_DEF_VOL, 0, 0);
    }
}

/* Whether a device wants its own name in front of the file names it gets. */
int isNeedDevName(const char *devname)
{
    CvFsVtbl *vtbl = getDevice(devname);

    if (vtbl == 0) {
        return 0;
    }
    if (vtbl->OptFn1 != 0) {
        return vtbl->OptFn1(0, CVFS_OPT_IS_FULL_PATH, 0, 0);
    }
    return 0;
}

void addDevName(char *devname, char *fname)
{
    if (devname == 0) {
        devname = cvFsGetDefDev();
    }
    if (isNeedDevName(devname) == 1) {
        strcpy(cvfs_path_work, fname);
        sprintf(fname, "%s:%s", devname, cvfs_path_work);
    }
}

int cvFsIsExistDevice(const char *devname)
{
    return getDevice(devname) != 0;
}

long long cvFsGetNumTr64(CvFsHandle *hdl)
{
    long long ntr = 0;

    if (hdl == 0) {
        cvFsError("cvFsGetNumTr64 #1:handle error");
        return 0;
    }
    if (hdl->vtbl->OptFn1 != 0) {
        ntr = ((long long)hdl->vtbl->OptFn1(hdl->fd, CVFS_OPT_NUM_TR64_HIGH, 0, 0) << 32)
            + (unsigned int)hdl->vtbl->OptFn1(hdl->fd, CVFS_OPT_NUM_TR64_LOW, 0, 0);
    }
    return ntr;
}

long long cvFsGetFileSize64(const char *path)
{
    char devname[CVFS_PATH_SIZE];
    char fname[CVFS_PATH_SIZE];
    CvFsVtbl *vtbl;
    long long size = 0;
    int high;

    getDevName(devname, fname, path);
    vtbl = variousProc(devname, fname, path);
    if (vtbl->OptFn1 != 0) {
        high = vtbl->OptFn1(path, CVFS_OPT_FILE_SIZE64_HIGH, fname, 0);
        size = ((long long)high << 32)
             + (unsigned int)vtbl->OptFn1(path, CVFS_OPT_FILE_SIZE64_LOW, fname, 0);
    }
    return size;
}

long long cvFsGetFileSizeEx64(const char *path, void *dir)
{
    char devname[CVFS_PATH_SIZE];
    char fname[CVFS_PATH_SIZE];
    CvFsVtbl *vtbl;
    long long size;
    int high;

    /* A bug of the original: devname is not filled in yet */
    vtbl = getDevice(devname);
    if (vtbl == 0) {
        return 0;
    }
    getDevName(devname, fname, path);
    size = 0;
    if (vtbl->OptFn1 != 0) {
        high = vtbl->OptFn1(path, CVFS_OPT_FILE_SIZE_EX64_HIGH, fname, dir);
        size = ((long long)high << 32)
             + (unsigned int)vtbl->OptFn1(path, CVFS_OPT_FILE_SIZE_EX64_LOW, fname, dir);
    }
    return size;
}

int cvFsGetFsys64Info(CvFsHandle *hdl)
{
    int result = 0;

    if (hdl == 0) {
        cvFsError("cvFsGetFsys64Info #1:handle error");
        return 0;
    }
    if (hdl->vtbl->OptFn1 != 0) {
        result = hdl->vtbl->OptFn1(hdl->fd, CVFS_OPT_FSYS64_INFO, 0, 0);
    }
    return result;
}
