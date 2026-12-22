/* CRI ADX on PS2, disc side: sets up the disc and memory devices, the disc read mode and the file cache, and plays
 * files that lie in memory. */
#include "dw4/cri/adx_ps2.h"
#include <stdio.h>
#include "dw4/cri/cri_adxt.h"
#include "dw4/cri/adxerrs.h"
#include "dw4/cri/cri_adxf.h"
#include "dw4/cri/cri_cvfs.h"
#include "dw4/cri/dvci.h"
#include "dw4/cri/mfci.h"

/* The name of a memory file: its address and its size. A bug of the original: MFCI takes the size in bytes, and these
 * calls write it in sectors. */
#define MFS_FNAME_FORMAT "%08x.%08x"
#define MFS_FNAME_SIZE 32

/* the build string in two parts, the first without a terminator; read so that they are linked */
static volatile char adxrt_build[16] = "\nADXRT  Ver.2810";
static volatile char adxrt_build_ver[] = " Build:Oct  6 2004 11:47:31\n";
int adxt_srd_rmode_sw = 0;

void adxps2_err_dvd(void *obj, const char *msg, void *hn)
{
    ADXERR_CallErrFunc1(msg);
}

void ADXPS2_SetupDvdFs(AdxDvdFsPrm *prm)
{
    adxrt_build;
    adxrt_build_ver;
    cvFsEntryErrFunc(adxps2_err_dvd, 0);
    cvFsAddDev("MFS", mfCiGetInterface, 0);
    cvFsEntryErrFunc(adxps2_err_dvd, 0);
    cvFsAddDev("CDV", dvCiGetInterface, 0);
    cvFsSetDefDev("CDV");
    if (prm != 0) {
        dvCiSetRdMode(prm->trycount, prm->spindlctrl, prm->datapattern, prm->rdmode);
        dvCiSetRootDir(prm->rootdir);
        return;
    }
    dvCiSetRdMode(0, 0, 0, 0);
    dvCiSetRootDir(0);
}

int ADXPS2_LoadFcacheDvd(AdxFcachePrm *prm)
{
    int size = 0;

    if (prm != 0) {
        size = dvCiLoadFcache(prm->flist, prm->buf, prm->bufsize, prm->fnamelen);
    } else {
        dvCiLoadFcache(0, 0, 0, 0);
    }
    return size;
}

int ADXPS2_LoadFcacheDvdMem(AdxFcachePrm *prm, char *list, int listlen)
{
    int size = 0;

    if (prm != 0) {
        size = dvCiSetFcache(list, listlen, prm->buf, prm->bufsize, prm->fnamelen);
    } else {
        dvCiLoadFcache(0, 0, 0, 0);
    }
    return size;
}

void ADXPS2_SetRdModeDvd(AdxDvdFsPrm *prm)
{
    if (prm != 0) {
        dvCiSetRdMode(prm->trycount, prm->spindlctrl, prm->datapattern, prm->rdmode);
        dvCiSetRootDir(prm->rootdir);
        return;
    }
    dvCiSetRdMode(0, 0, 0, 0);
    dvCiSetRootDir(0);
}

int ADXPS2_IsExistFileDvd(const char *fname)
{
    return dvCiIsExistFcache(fname);
}

void ADXPS2_SetDvdLayer(unsigned int layer)
{
    dvCiSetDvdLayer(layer);
}

int ADXPS2_GetDvdLayer(void)
{
    return dvCiGetDvdLayer();
}

int ADXPS2_SeekDvd(int lsn)
{
    return dvCiSetSeekPos(lsn);
}

void ADXT_StartMfs(AdxtObj *adxt, void *addr, unsigned int size)
{
    char fname[MFS_FNAME_SIZE];

    sprintf(fname, MFS_FNAME_FORMAT, addr, (size + ADXT_SCT_LEN - 1) / ADXT_SCT_LEN);
    ADXT_StartFname(adxt, fname);
}

void ADXT_EntryMfs(AdxtObj *adxt, void *addr, unsigned int size)
{
    char fname[MFS_FNAME_SIZE];

    sprintf(fname, MFS_FNAME_FORMAT, addr, (size + ADXT_SCT_LEN - 1) / ADXT_SCT_LEN);
    ADXT_StartFnameLp(adxt, fname);
}

AdxfHandle *ADXF_OpenMfs(void *addr, unsigned int size, void *dir)
{
    char fname[MFS_FNAME_SIZE];

    sprintf(fname, MFS_FNAME_FORMAT, addr, (size + ADXT_SCT_LEN - 1) / ADXT_SCT_LEN);
    return ADXF_Open(fname, dir);
}

/* Whether ADXSTM sets the disc's speed for each read (srd_spindlctrl): with 1, real-time streams get the one for streaming, others the
 * nominal one. It is 0 at first, and nothing in the game calls these two. */
void ADXT_SetSrdRmodeSw(int sw)
{
    adxt_srd_rmode_sw = sw;
}

int ADXT_GetSrdRmodeSw(void)
{
    return adxt_srd_rmode_sw;
}
