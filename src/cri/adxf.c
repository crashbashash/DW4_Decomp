/* CRI ADXF: files read by name, by a range of a file, or by partition (AFS file) and file number, into memory or a
 * stream joint, through an ADXSTM stream each. The reads run on the file-system server; the calls whose name has Nw
 * return at once. */
#include <string.h>
#include "dw4/cri/cri_adxf.h"
#include "dw4/cri/adxstm.h"
#include "dw4/cri/adxcrs.h"
#include "dw4/cri/adxerrs.h"
#include "dw4/cri/adx_ps2.h"
#include "dw4/cri/cri_cvfs.h"
#include "dw4/sony/libkernl.h"
#include "dw4/cri/sj.h"

#define ADXF_PART_MAX 256
#define ADXF_FILE_MAX 65536         /* files of one partition */
#define ADXF_OBJ_MAX 16
#define ADXF_CMD_HSTRY_MAX 16
#define ADXF_DEF_REQ_RD_SCT 512     /* sectors of one read */
#define ADXF_DMA_ALIGN 64
#define ADXF_WAIT_1MS 50000         /* turns of the loop of adxf_wait_1ms */
#define ADXF_MAX_NSCT16 0xFFFF      /* the sector counts a table of 16-bit ones holds */
#define ADXF_MAX_FSIZE 0x7ffff7ff   /* a larger size is not known yet: the file has not been opened */

/* The calls the command history records, and where in the call an entry was made. */
enum AdxfCmd {
    ADXF_CMD_OPEN = 1,
    ADXF_CMD_OPEN_AFS = 2,
    ADXF_CMD_CLOSE = 3,
    ADXF_CMD_READ_NW32 = 4,
    ADXF_CMD_STOP = 5,
    ADXF_CMD_SEEK = 6,
    ADXF_CMD_STOP_NW = 7
};
#define ADXF_CMD_ENTER 0
#define ADXF_CMD_LEAVE 1

/* CRI's ADX_FS. */
struct AdxfHandle {
    signed char used;
    signed char stat;           /* AdxfStat */
    signed char sjflag;         /* the joint is the caller's */
    signed char stopnw_flg;     /* ADXF_StopNw waits for the stream */
    AdxStmObj *stm;
    SjObj *sj;
    int fnsct;                  /* the file's size in sectors and in bytes */
    int fsize;
    int skpos;                  /* the position in the file, in sectors */
    int rdstpos;                /* the last read: the disc file's sector it started at, */
    int rqsct;                  /* the sectors asked for */
    int rdsct;                  /* and those read */
    void *buf;                  /* the caller's buffer behind sj, and its bytes */
    int bsize;
    int rqrdsct;                /* sectors one read asks the device for */
    int ofst;                   /* where the file starts in the disc file */
    void *dir;
    const char *fname;
    int stm_ofst;               /* the range the stream is bound to */
    int stm_nsct;
};

/* CRI's ADXF_PTINFO, the file table of a partition: after top, the first file's sector, come the sector counts of all
 * files. ADXF_GetPtStat fills it from the head of the AFS file. */
struct AdxfPtInfo {
    AdxfPtInfo *next;
    int size;
    int nfile;
    unsigned short nentry;
    signed char type;
    signed char fmglong;        /* top and the counts are 32 bits wide, else 16 */
    char fname[ADXF_FNAME_MAX];
    void *curdir;
    int ofst;                   /* where the AFS file starts in the disc file */
    unsigned int top;
};

/* CRI's ADXF_CMD_HSTRY. */
typedef struct AdxfCmdHstry {
    signed char cmdid;          /* AdxfCmd */
    signed char fg;             /* ADXF_CMD_ENTER or ADXF_CMD_LEAVE */
    unsigned short ncall;
    int prm[3];
} AdxfCmdHstry;

static char *volatile adxf_build = "\nADXF/PS2EE Ver.7.18 Build:Oct  6 2004 11:47:23\n";
static int adxf_init_cnt = 0;
static AdxfHandle adxf_obj[ADXF_OBJ_MAX] = {0};
static AdxfPtInfo *adxf_ptinfo[ADXF_PART_MAX] = {0};
static int adxf_dcache_sw = 0;
static AdxfCmdHstry adxf_cmd_hstry[ADXF_CMD_HSTRY_MAX] = {0};
static unsigned short adxf_cmd_ncall[ADXF_CMD_HSTRY_MAX] = {0};
static int adxf_hstry_no = 0;
/* The one partition load that can run at a time: files entered so far, its file, partition, state and buffer. */
static int adxf_ldptnw_nfile = 0;
static AdxfHandle *adxf_ldptnw_hn = 0;
static int adxf_ldptnw_ptid = 0;
static int adxf_ldptnw_stat = 0;
static int adxf_ldptnw_reserved = 0; /* no function reads it */
static unsigned char *adxf_ldptnw_buf = 0;
static int adxf_ldptnw_nsct = 0;
static char adxf_ldptnw_work[8528] = {0};

/* The 64-byte aligned transfer buffer inside the work area. */
#define ADXF_LDPTNW_TMPBUF ((void *)((int)&adxf_ldptnw_work[144] & ~(ADXF_DMA_ALIGN - 1)))

void ADXF_Ocbi(void *base, int length)
{
    InvalidDCache(base, (char *)base + length - 1);
}

void ADXF_Init(void)
{
    adxf_build;  /* read so that it is linked */
    if (adxf_init_cnt == 0) {
        memset(adxf_obj, 0, sizeof(adxf_obj));
        memset(adxf_ptinfo, 0, sizeof(adxf_ptinfo));
        memset(adxf_cmd_hstry, 0xFF, sizeof(adxf_cmd_hstry));
        memset(adxf_cmd_ncall, 0, sizeof(adxf_cmd_ncall));
        adxf_hstry_no = 0;
        adxf_dcache_sw = 0;
        adxf_ldptnw_nfile = 0;
        adxf_ldptnw_hn = 0;
        adxf_ldptnw_ptid = -1;
        adxf_ldptnw_stat = ADXF_STAT_STOP;
    }
    adxf_init_cnt++;
}

void ADXF_Finish(void)
{

    if (--adxf_init_cnt != 0) {
        return;
    }
    ADXF_CloseAll();
    adxf_ldptnw_stat = ADXF_STAT_STOP;
    adxf_ldptnw_ptid = -1;
    adxf_ldptnw_hn = 0;
    adxf_ldptnw_nfile = 0;
    adxf_dcache_sw = 0;
    adxf_hstry_no = 0;
    memset(adxf_cmd_ncall, 0, sizeof(adxf_cmd_ncall));
    memset(adxf_cmd_hstry, 0xFF, sizeof(adxf_cmd_hstry));
    memset(adxf_ptinfo, 0, sizeof(adxf_ptinfo));
    memset(adxf_obj, 0, sizeof(adxf_obj));
}

int ADXF_CALC_BYTE2SCT(int nbyte)
{
    return nbyte / ADXSTM_SCT_LEN + (nbyte % ADXSTM_SCT_LEN > 0);
}

void adxf_SetCmdHstry(int cmdid, int fg, int prm0, int prm1, int prm2)
{
    AdxfCmdHstry *hstry;

    adxf_hstry_no = adxf_hstry_no % ADXF_CMD_HSTRY_MAX;
    hstry = &adxf_cmd_hstry[adxf_hstry_no];
    if (fg == ADXF_CMD_ENTER) {
        adxf_cmd_ncall[cmdid]++;
    }
    hstry->prm[2] = prm2;
    hstry->prm[0] = prm0;
    hstry->prm[1] = prm1;
    hstry->cmdid = cmdid;
    hstry->fg = fg;
    adxf_hstry_no++;
    hstry->ncall = adxf_cmd_ncall[cmdid];
}

void adxf_wait_1ms(void)
{
    int i;

    for (i = 0; i < ADXF_WAIT_1MS; i++) {
    }
}

int adxf_ChkPrmPt(unsigned int ptid, AdxfPtInfo *ptinfo)
{
    if (ptid >= ADXF_PART_MAX) {
        ADXERR_CallErrFunc1("E9040801:partition ID is range outside.(adxf_ChkPrmPt)");
        return ADXF_ERR_PRM;
    }
    if (ptinfo == 0) {
        ADXERR_CallErrFunc1("E9040802:'ptinfo' is NULL.(adxf_ChkPrmPt)");
        return ADXF_ERR_PRM;
    }
    return 0;
}

int ADXF_LoadPartition(int ptid, const char *fname, AdxfPtInfo *ptinfo)
{
    return ADXF_LoadPartitionEx(ptid, fname, 0, ptinfo);
}

int ADXF_LoadPartitionEx(int ptid, const char *fname, void *dir, AdxfPtInfo *ptinfo)
{
    int result = ADXF_LoadPartitionNw(ptid, fname, dir, ptinfo);
    int stat;

    if (result < 0) {
        return result;
    }
    for (;;) {
        stat = ADXF_GetPtStatEx(ptid);
        if (stat == ADXF_STAT_READEND) {
            result = 0;
            break;
        }
        if (stat == ADXF_STAT_ERROR) {
            result = ADXF_ERR_FATAL;
            break;
        }
        ADXM_ExecMain();
        adxf_wait_1ms();
    }
    return result;
}

int ADXF_LoadPartitionNw(int ptid, const char *fname, void *dir, AdxfPtInfo *ptinfo)
{
    return ADXF_LoadPtNwEx(ptid, fname, dir, ptinfo, ADXF_LDPTNW_TMPBUF, ADXSTM_SCT_LEN);
}

int ADXF_LoadPartitionFromAfsNw(int ptid, int afsid, int flid, AdxfPtInfo *ptinfo)
{
    return ADXF_LoadPtFromAfsNwEx(ptid, afsid, flid, ptinfo, ADXF_LDPTNW_TMPBUF, ADXSTM_SCT_LEN);
}

int ADXF_LoadPartitionFmgLongNw(int ptid, const char *fname, void *dir, AdxfPtInfo *ptinfo)
{
    return ADXF_LoadPtFmgLongNwEx(ptid, fname, dir, ptinfo, ADXF_LDPTNW_TMPBUF, ADXSTM_SCT_LEN);
}

int ADXF_LoadPartitionFromAfsFmgLongNw(int ptid, int afsid, int flid, AdxfPtInfo *ptinfo)
{
    return ADXF_LoadPtFromAfsFmgLongNwEx(ptid, afsid, flid, ptinfo, ADXF_LDPTNW_TMPBUF, ADXSTM_SCT_LEN);
}

int adxf_LoadPtBothNw(int ptid, int afsid, int flid, const char *fname, void *dir, AdxfPtInfo *ptinfo,
                 void *tmpbuf, int tbsize, int fmglong);

int ADXF_LoadPtNwEx(int ptid, const char *fname, void *dir, AdxfPtInfo *ptinfo, void *tmpbuf, int tbsize)
{
    return adxf_LoadPtBothNw(ptid, 0, 0, fname, dir, ptinfo, tmpbuf, tbsize, 0);
}

int ADXF_LoadPtFromAfsNwEx(int ptid, int afsid, int flid, AdxfPtInfo *ptinfo, void *tmpbuf, int tbsize)
{
    return adxf_LoadPtBothNw(ptid, afsid, flid, 0, 0, ptinfo, tmpbuf, tbsize, 0);
}

int ADXF_LoadPtFmgLongNwEx(int ptid, const char *fname, void *dir, AdxfPtInfo *ptinfo, void *tmpbuf, int tbsize)
{
    return adxf_LoadPtBothNw(ptid, 0, 0, fname, dir, ptinfo, tmpbuf, tbsize, 1);
}

int ADXF_LoadPtFromAfsFmgLongNwEx(int ptid, int afsid, int flid, AdxfPtInfo *ptinfo, void *tmpbuf, int tbsize)
{
    return adxf_LoadPtBothNw(ptid, afsid, flid, 0, 0, ptinfo, tmpbuf, tbsize, 1);
}

int adxf_LoadPtBothNw(int ptid, int afsid, int flid, const char *fname, void *dir, AdxfPtInfo *ptinfo,
                 void *tmpbuf, int tbsize, int fmglong)
{
    int result;
    int ofst;
    int nsct;
    int size;

    if (adxf_ldptnw_stat == ADXF_STAT_READING) {
        ADXERR_CallErrFunc1("E20040917 : It is impossible to load AFS files in parallel.");
        return ADXF_ERR_FATAL;
    }
    if (adxf_ldptnw_hn != 0) {
        ADXF_Close(adxf_ldptnw_hn);
        adxf_ldptnw_hn = 0;
    }
    adxf_ldptnw_ptid = -1;
    adxf_ldptnw_stat = ADXF_STAT_STOP;
    if (tmpbuf == 0) {
        ADXERR_CallErrFunc1("E1110701:'tmpbuf' is null.(load partition)");
        adxf_ldptnw_stat = ADXF_STAT_ERROR;
        return ADXF_ERR_PRM;
    }
    if (tbsize <= 0) {
        ADXERR_CallErrFunc1("E1110702:'tbsize' <= 0.(load partition)");
        adxf_ldptnw_stat = ADXF_STAT_ERROR;
        return ADXF_ERR_PRM;
    }
    result = adxf_ChkPrmPt(ptid, ptinfo);
    if (result < 0) {
        adxf_ldptnw_stat = ADXF_STAT_ERROR;
        return result;
    }
    if (adxf_ldptnw_ptid >= 0) {
        ADXERR_CallErrFunc1("E0042401:multi-load partition.(load partition)");
        adxf_ldptnw_stat = ADXF_STAT_ERROR;
        return ADXF_ERR_FATAL;
    }
    adxf_ldptnw_stat = ADXF_STAT_READING;
    adxf_ldptnw_ptid = ptid;
    adxf_ldptnw_nfile = 0;
    memset(ptinfo, 0, sizeof(AdxfPtInfo));
    adxf_ptinfo[ptid] = ptinfo;
    ptinfo->next = 0;
    if (fname == 0) {
        adxf_ldptnw_hn = ADXF_OpenAfs(afsid, flid);
        if (adxf_ldptnw_hn == 0) {
            ADXERR_CallErrFunc1("E9040804:can't open file.(load partition)");
            adxf_ldptnw_stat = ADXF_STAT_ERROR;
            return ADXF_ERR_FATAL;
        }
        result = ADXF_GetFnameRangeEx(afsid, flid, ptinfo->fname, &dir, &ofst, &size);
        if (result < 0) {
            adxf_ldptnw_stat = ADXF_STAT_ERROR;
            return result;
        }
        ptinfo->ofst = ofst;
    } else {
        adxf_ldptnw_hn = ADXF_Open(fname, dir);
        if (adxf_ldptnw_hn == 0) {
            ADXERR_CallErrFunc1("E9040804:can't open file.(load partition)");
            adxf_ldptnw_stat = ADXF_STAT_ERROR;
            return ADXF_ERR_FATAL;
        }
        strncpy(ptinfo->fname, fname, ADXF_FNAME_MAX);
    }
    ptinfo->fmglong = fmglong;
    ptinfo->type = 0;
    nsct = tbsize / ADXSTM_SCT_LEN;
    ptinfo->curdir = dir;
    adxf_ldptnw_buf = tmpbuf;
    adxf_ldptnw_nsct = nsct;
    result = ADXF_ReadNw(adxf_ldptnw_hn, nsct, tmpbuf);
    if (result < 0) {
        ADXF_Close(adxf_ldptnw_hn);
        adxf_ldptnw_stat = ADXF_STAT_ERROR;
        return result;
    }
    ptinfo->nfile = 0;
    return 0;
}

void adxf_CloseLdptnwHn(void)
{
    ADXF_Close(adxf_ldptnw_hn);
    adxf_ldptnw_hn = 0;
    adxf_ldptnw_nfile = 0;
    adxf_ldptnw_nsct = 0;
}

void ADXF_StopPtLd(void)
{
    if (adxf_ldptnw_hn != 0 && adxf_ldptnw_ptid >= 0) {
        if (ADXF_GetStat(adxf_ldptnw_hn) != ADXF_STAT_STOP) {
            ADXF_Stop(adxf_ldptnw_hn);
        }
        adxf_CloseLdptnwHn();
    }
}

int ADXF_GetPtStatEx(int ptid)
{
    return ADXF_GetPtStat(ptid);
}

/* A little-endian word of an AFS table of contents. */
#define ADXF_LE32(p) ((p)[0] | (p)[1] << 8 | (p)[2] << 16 | (p)[3] << 24)

/* Carries a partition load on: once a piece of the AFS file's head has arrived, enters its files into ptinfo and asks
 * for the next one. */
int ADXF_GetPtStat(int ptid)
{
    AdxfPtInfo *ptinfo;
    unsigned short *nsct16 = 0;
    unsigned int *nsct32 = 0;
    unsigned short *top16 = 0;
    unsigned int *top32 = 0;
    int stat;
    int nfile;
    int nsct;
    int nword;
    int i;

    if (ptid != adxf_ldptnw_ptid) {
        ADXERR_CallErrFunc1("E0041303:illigal parameter 'ptid'.(ADXF_GetPtStat)");
        return ADXF_ERR_PRM;
    }
    if (adxf_ldptnw_hn == 0 && ptid != -1) {
        return adxf_ldptnw_stat;
    }
    stat = ADXF_GetStat(adxf_ldptnw_hn);
    adxf_ldptnw_stat = stat;
    if (stat != ADXF_STAT_READEND) {
        return stat;
    }
    ptinfo = adxf_ptinfo[ptid];
    if (ptinfo->fmglong == 1) {
        top32 = &ptinfo->top;
        nsct32 = top32 + 1;
    } else {
        top16 = (unsigned short *)&ptinfo->top;
        nsct16 = top16 + 1;
    }
    if (ptinfo->nfile == 0) {
        if (memcmp(adxf_ldptnw_buf, "AFS", 3) != 0) {
            ADXERR_CallErrFunc1("E0040701:Illigal format(not AFS).(ADXF_GetPtStat)");
            adxf_ldptnw_stat = ADXF_STAT_ERROR;
            adxf_CloseLdptnwHn();
            return adxf_ldptnw_stat;
        }
        /* word 1 of the head is the file count, word 2 the first file's offset */
        i = 1;  /* matching construct: natural (the offsets as constants): 209 words differ */
        if (ADXF_LE32(adxf_ldptnw_buf + i * 4) > ADXF_FILE_MAX) {
            ADXERR_CallErrFunc1("E0040702:Illigal number of file.(ADXF_GetPtStat)");
            adxf_ldptnw_stat = ADXF_STAT_ERROR;
            adxf_CloseLdptnwHn();
            return adxf_ldptnw_stat;
        }
        nfile = ptinfo->nentry = adxf_ldptnw_buf[i * 4] | adxf_ldptnw_buf[i * 4 + 1] << 8;
        ptinfo->nfile = nfile;
        if (ptinfo->fmglong == 1) {
            ptinfo->size = sizeof(AdxfPtInfo) + (nfile + 1) * 4;
        } else {
            ptinfo->size = (nfile * 2 + sizeof(AdxfPtInfo)) >> 2 << 2;
        }
        if (ptinfo->fmglong == 1) {
            *top32 = ADXF_LE32(adxf_ldptnw_buf + 8) / ADXSTM_SCT_LEN;
        } else {
            *top16 = ADXF_LE32(adxf_ldptnw_buf + 8) / ADXSTM_SCT_LEN;
        }
        i = 3; /* the first size, in words */
    } else {
        i = 1; /* a sector begins with an offset */
    }
    /* then an offset and a size for each file: take the sizes */
    nword = adxf_ldptnw_nsct * (ADXSTM_SCT_LEN / 4);
    for (; i < nword; i += 2) {
        if (ptinfo->fmglong == 1) {
            nsct32[adxf_ldptnw_nfile++] = ADXF_CALC_BYTE2SCT(ADXF_LE32(adxf_ldptnw_buf + i * 4));
        } else {
            nsct = ADXF_CALC_BYTE2SCT(ADXF_LE32(adxf_ldptnw_buf + i * 4));
            if (nsct & ~ADXF_MAX_NSCT16) {
                ADXERR_CallErrFunc1("E2122501:AFS file has 128MB or more of inside file.(ADXF_GetPtStat)");
                adxf_ldptnw_stat = ADXF_STAT_ERROR;
                adxf_CloseLdptnwHn();
                return adxf_ldptnw_stat;
            }
            nsct16[adxf_ldptnw_nfile++] = nsct;
        }
        if (adxf_ldptnw_nfile >= ptinfo->nfile) {
            adxf_ldptnw_stat = ADXF_STAT_READEND;
            adxf_CloseLdptnwHn();
            break;
        }
    }
    if (i < nword) {
        return adxf_ldptnw_stat;
    }
    if (ADXF_ReadNw(adxf_ldptnw_hn, adxf_ldptnw_nsct, adxf_ldptnw_buf) < 0) {
        adxf_ldptnw_stat = ADXF_STAT_ERROR;
        adxf_CloseLdptnwHn();
    } else {
        adxf_ldptnw_stat = adxf_ldptnw_hn->stat;
    }
    return adxf_ldptnw_stat;
}

int ADXF_GetPtinfoSize(int ptid)
{
    return adxf_ptinfo[ptid]->size;
}

AdxfHandle *adxf_AllocAdxFs(void)
{
    AdxfHandle *found = 0;
    int i;

    for (i = 0; i < ADXF_OBJ_MAX; i++) {
        if (adxf_obj[i].used == 0) {
            found = &adxf_obj[i];
            break;
        }
    }
    return found;
}

AdxfHandle *adxf_CreateAdxFs(void)
{
    AdxfHandle *adxf = adxf_AllocAdxFs();
    void *stm;

    if (adxf == 0) {
        ADXERR_CallErrFunc1("E04041201:not enough ADXF handle (adxf_CreateAdxFs)");
        return 0;
    }
    stm = ADXSTM_Create(0, ADXSTM_NRML_NSCT);
    adxf->stm = stm;
    if (stm == 0) {
        ADXERR_CallErrFunc1("E02111001:can't create stm handle (adxf_CreateAdxFs)");
        return 0;
    }
    adxf->stat = ADXF_STAT_STOP;
    adxf->rdstpos = 0;
    adxf->rqsct = 0;
    adxf->rdsct = 0;
    adxf->sjflag = 0;
    adxf->sj = 0;
    adxf->stopnw_flg = 0;
    adxf->rqrdsct = ADXF_DEF_REQ_RD_SCT;
    adxf->used = 1;
    return adxf;
}

int adxf_SetFileInfoEx(AdxfHandle *adxf, const char *fname, void *dir)
{
    int size;

    if (fname == 0) {
        ADXERR_CallErrFunc1("E9081901:illigal parameter fname=null.(ADXF_Open)");
        return ADXF_ERR_FATAL;
    }
    adxf->dir = dir;
    adxf->fname = fname;
    adxf->skpos = 0;
    ADXSTM_BindFile(adxf->stm, fname, dir, 0, ADXSTM_NSCT_ALL);
    if (ADXSTM_GetStat(adxf->stm) == ADXSTM_STAT_ERROR) {
        ADXSTM_ReleaseFile(adxf->stm);
        return ADXF_ERR_FATAL;
    }
    adxf->fsize = ADXSTM_GetFileLen(adxf->stm);
    size = ADXSTM_GetFileSct(adxf->stm);
    adxf->stm_ofst = 0;
    adxf->fnsct = size;
    adxf->stm_nsct = size;
    return 0;
}

AdxfHandle *ADXF_Open(const char *fname, void *dir)
{
    AdxfHandle *adxf;

    adxf_SetCmdHstry(ADXF_CMD_OPEN, ADXF_CMD_ENTER, (int)fname, (int)dir, -1);
    adxf = adxf_CreateAdxFs();
    if (adxf != 0) {
        if (adxf_SetFileInfoEx(adxf, fname, dir) < 0) {
            ADXF_Close(adxf);
            adxf = 0;
        }
    }
    adxf_SetCmdHstry(ADXF_CMD_OPEN, ADXF_CMD_LEAVE, (int)fname, (int)dir, -1);
    return adxf;
}

int adxf_SetFileInfoRange(AdxfHandle *adxf, const char *fname, void *dir, int ofst, int nsct)
{
    adxf->dir = dir;
    adxf->fname = fname;
    adxf->ofst = ofst;
    adxf->stm_ofst = ofst;
    adxf->stm_nsct = nsct;
    adxf->skpos = 0;
    ADXSTM_BindFile(adxf->stm, fname, dir, ofst, nsct);
    if (ADXSTM_GetStat(adxf->stm) == ADXSTM_STAT_ERROR) {
        ADXSTM_ReleaseFile(adxf->stm);
        return ADXF_ERR_FATAL;
    }
    adxf->fnsct = nsct;
    adxf->fsize = nsct * ADXSTM_SCT_LEN;
    return 0;
}

AdxfHandle *ADXF_OpenRange(const char *fname, void *dir, int ofst, int nsct)
{
    AdxfHandle *adxf;

    adxf_SetCmdHstry(ADXF_CMD_OPEN, ADXF_CMD_ENTER, (int)fname, (int)dir, -1);
    adxf = adxf_CreateAdxFs();
    if (adxf != 0) {
        if (adxf_SetFileInfoRange(adxf, fname, dir, ofst, nsct) < 0) {
            ADXF_Close(adxf);
            adxf = 0;
        }
    }
    adxf_SetCmdHstry(ADXF_CMD_OPEN, ADXF_CMD_LEAVE, (int)fname, (int)dir, -1);
    return adxf;
}

int adxf_SetAfsFileInfo(AdxfHandle *adxf, int afsid, int flid)
{
    char fname[ADXF_FNAME_MAX];
    void *dir;
    int ofst;
    int nsct;
    char *ptname;

    if (ADXF_GetFnameRangeEx(afsid, flid, fname, &dir, &ofst, &nsct) < 0) {
        return ADXF_ERR_PRM;
    }
    adxf->ofst = ofst;
    adxf->dir = dir;
    ptname = ADXF_GetFnameFromPt(afsid);
    adxf->skpos = 0;
    adxf->fname = ptname;
    adxf->stm_nsct = nsct;
    adxf->stm_ofst = ofst;
    ADXSTM_BindFile(adxf->stm, ptname, adxf->dir, ofst, nsct);
    if (ADXSTM_GetStat(adxf->stm) == ADXSTM_STAT_ERROR) {
        ADXSTM_ReleaseFile(adxf->stm);
        return ADXF_ERR_FATAL;
    }
    adxf->fnsct = nsct;
    adxf->fsize = nsct * ADXSTM_SCT_LEN;
    return 0;
}

AdxfHandle *ADXF_OpenAfs(int afsid, int flid)
{
    AdxfHandle *adxf;

    adxf_SetCmdHstry(ADXF_CMD_OPEN_AFS, ADXF_CMD_ENTER, afsid, flid, -1);
    adxf = adxf_CreateAdxFs();
    if (adxf != 0) {
        if (adxf_SetAfsFileInfo(adxf, afsid, flid) < 0) {
            ADXF_Close(adxf);
            adxf = 0;
        }
    }
    adxf_SetCmdHstry(ADXF_CMD_OPEN_AFS, ADXF_CMD_LEAVE, afsid, flid, -1);
    return adxf;
}

/* After a read into memory: destroys the stream joint ADXF made over the caller's buffer. One that the caller gave stays. With
 * the switch on, the CPU's cache is cleared of the buffer, which the DMA has filled. */
void adxf_CloseSjStm(AdxfHandle *adxf)
{
    SjObj *sj;

    if (adxf->sj != 0 && adxf->sjflag == 0) {
        if (adxf_dcache_sw == 1) {
            ADXF_Ocbi(adxf->buf, adxf->bsize);
        }
        sj = adxf->sj;
        adxf->sj = 0;
        SJ_Destroy(sj);
    }
}

void ADXF_Close(AdxfHandle *adxf)
{
    void *stm;

    adxf_SetCmdHstry(ADXF_CMD_CLOSE, ADXF_CMD_ENTER, (int)adxf, -1, -1);
    if (adxf != 0) {
        if (adxf->stat == ADXF_STAT_READING) {
            ADXF_Stop(adxf);
        }
        stm = adxf->stm;
        if (stm != 0) {
            adxf->used = 0;
            adxf->stm = 0;
            ADXSTM_ReleaseFile(stm);
            ADXSTM_Destroy(stm);
        }
        memset(adxf, 0, sizeof(AdxfHandle));
        adxf_SetCmdHstry(ADXF_CMD_CLOSE, ADXF_CMD_LEAVE, (int)adxf, -1, -1);
    }
}

void ADXF_CloseAll(void)
{
    AdxfHandle *adxf = adxf_obj;
    int i;

    for (i = 0; i < ADXF_OBJ_MAX; i++, adxf++) {
        if (adxf->used == 1) {
            ADXF_Close(adxf);
        }
    }
}

int adxf_read_sj32(AdxfHandle *adxf, int nsct, SjObj *sj)
{
    int remaining;
    int count;

    if (ADXSTM_GetStat(adxf->stm) != ADXSTM_STAT_STOP) {
        ADXSTM_Stop(adxf->stm);
    }
    ADXCRS_Lock();
    remaining = adxf->fnsct - adxf->skpos;
    adxf->rdsct = 0;
    if (nsct < remaining) {
        remaining = nsct;
    }
    adxf->rdstpos = adxf->ofst + adxf->skpos;
    adxf->rqsct = remaining;
    if (remaining == 0) {
        adxf->stat = ADXF_STAT_READEND;
        count = 0;
    } else {
        ADXSTM_SetEos(adxf->stm, -1);
        ADXSTM_SetSj(adxf->stm, sj);
        ADXSTM_SetReqRdSize(adxf->stm, adxf->rqrdsct);
        adxf->stat = ADXF_STAT_READING;
        adxf->stopnw_flg = 0;
        ADXSTM_SetPause(adxf->stm, 0);
        ADXSTM_Seek(adxf->stm, adxf->skpos);
        ADXSTM_Start2(adxf->stm, adxf->rqsct);
        count = adxf->rqsct;
    }
    ADXCRS_Unlock();
    return count;
}

int ADXF_ReadSj32(AdxfHandle *adxf, int nsct, SjObj *sj)
{
    int count;

    if (adxf == 0) {
        ADXERR_CallErrFunc1("E9040811:'adxf' is NULL.(ADXF_ReadSj32)");
        return ADXF_ERR_PRM;
    }
    if (nsct < 0) {
        ADXERR_CallErrFunc1("E9040812:'nsct'is negative.(ADXF_ReadSj32)");
        return ADXF_ERR_PRM;
    }
    if (sj == 0) {
        ADXERR_CallErrFunc1("E9040813:'sj'is NULL.(ADXF_ReadSj32)");
        return ADXF_ERR_PRM;
    }
    if (adxf->stat == ADXF_STAT_READING) {
        return 0;
    }
    count = adxf_read_sj32(adxf, nsct, sj);
    adxf->sjflag = 1;
    return count;
}

int ADXF_ReadSj(AdxfHandle *adxf, int nsct, SjObj *sj)
{
    return ADXF_ReadSj32(adxf, nsct, sj);
}

int ADXF_ReadNw32(AdxfHandle *adxf, int nsct, void *buf)
{
    SjObj *sj;
    int size;
    int result;

    adxf_SetCmdHstry(ADXF_CMD_READ_NW32, ADXF_CMD_ENTER, (int)adxf, nsct, (int)buf);
    if (adxf == 0) {
        ADXERR_CallErrFunc1("E9040816:'adxf' is NULL.(ADXF_ReadNw32)");
        return ADXF_ERR_PRM;
    }
    if (nsct < 0) {
        ADXERR_CallErrFunc1("E9040817:'nsct' is negative.(ADXF_ReadNw32)");
        return ADXF_ERR_PRM;
    }
    if (buf == 0) {
        ADXERR_CallErrFunc1("E9040818:'buf' is NULL.(ADXF_ReadNw32)");
        return ADXF_ERR_PRM;
    }
    if (adxf->stat == ADXF_STAT_READING)
        return 0;
    if (adxf->sj != 0) {
        ADXERR_CallErrFunc1("E9040821:'sj' must be NULL.(ADXF_ReadNw32)");
        return ADXF_ERR_FATAL;
    }
    size = nsct * ADXSTM_SCT_LEN;
    sj = SJRBF_Create(buf, size, 0);
    if (sj == 0)
        return ADXF_ERR_INTERNAL;
    ADXCRS_Lock();
    adxf->buf = buf;
    adxf->sj = sj;
    adxf->bsize = size;
    if (adxf_dcache_sw == 1)
        ADXF_Ocbi(buf, size);
    ADXCRS_Unlock();
    result = adxf_read_sj32(adxf, nsct, adxf->sj);
    if (result <= 0) {
        ADXCRS_Lock();
        if (adxf->sj != 0) {
            SJ_Destroy(adxf->sj);
            adxf->sj = 0;
        }
        ADXCRS_Unlock();
    }
    adxf->sjflag = 0;
    adxf_SetCmdHstry(ADXF_CMD_READ_NW32, ADXF_CMD_LEAVE, (int)adxf, nsct, (int)buf);
    return result;
}

int ADXF_ReadNw(AdxfHandle *adxf, int nsct, void *buf)
{
    if ((unsigned int)buf & (ADXF_DMA_ALIGN - 1)) {
        ADXERR_CallErrFunc1("E0120401:'buf' isn't 64byte alignment.(ADXF_ReadNw)");
        return ADXF_ERR_PRM;
    }
    return ADXF_ReadNw32(adxf, nsct, buf);
}

void adxf_CloseSjStm(AdxfHandle *adxf);

int ADXF_Stop(AdxfHandle *adxf)
{
    adxf_SetCmdHstry(ADXF_CMD_STOP, ADXF_CMD_ENTER, (int)adxf, -1, -1);
    if (adxf == 0) {
        ADXERR_CallErrFunc1("E9040822:'adxf' is NULL.(ADXF_Stop)");
        return ADXF_ERR_PRM;
    }
    if (adxf->stat != ADXF_STAT_STOP) {
        if (adxf->stat == ADXF_STAT_READEND) {
            adxf->stat = ADXF_STAT_STOP;
        } else {
            if (adxf->stm == 0) {
                ADXERR_CallErrFunc1("E9040823:'adxf->stm' is NULL.(ADXF_Stop)");
                return ADXF_ERR_FATAL;
            }
            ADXSTM_Stop(adxf->stm);
            ADXCRS_Lock();
            adxf->rdsct = ADXSTM_Tell(adxf->stm) - adxf->skpos;
            adxf_CloseSjStm(adxf);
            adxf->stat = ADXF_STAT_STOP;
            ADXCRS_Unlock();
            adxf_SetCmdHstry(ADXF_CMD_STOP, ADXF_CMD_LEAVE, (int)adxf, -1, -1);
        }
    }
    return adxf->skpos;
}

int ADXF_StopNw(AdxfHandle *adxf)
{
    adxf_SetCmdHstry(ADXF_CMD_STOP_NW, ADXF_CMD_ENTER, (int)adxf, -1, -1);
    if (adxf == 0) {
        ADXERR_CallErrFunc1("E2092301:'adxf' is NULL.(ADXF_StopNw)");
        return ADXF_ERR_PRM;
    }
    if (adxf->stat != ADXF_STAT_STOP) {
        if (adxf->stat == ADXF_STAT_READEND) {
            adxf->stat = ADXF_STAT_STOP;
        } else {
            if (adxf->stm == 0) {
                ADXERR_CallErrFunc1("E2092302:'adxf->stm' is NULL.(ADXF_StopNw)");
                return ADXF_ERR_FATAL;
            }
            ADXSTM_StopNw(adxf->stm);
            adxf->stopnw_flg = 1;
            adxf_SetCmdHstry(ADXF_CMD_STOP_NW, ADXF_CMD_LEAVE, (int)adxf, -1, -1);
        }
    }
    return adxf->skpos;
}

void adxf_ExecOne(AdxfHandle *adxf)
{
    int stat;
    int rdsct;

    if (adxf->stat == ADXF_STAT_READING) {
        adxf->stat = ADXSTM_GetStat(adxf->stm);  /* the states have the same numbers */
        rdsct = ADXSTM_Tell(adxf->stm) - adxf->skpos;
        adxf->rdsct = rdsct;
        if ((unsigned char)adxf->stat == ADXF_STAT_READEND || (unsigned char)adxf->stat == ADXF_STAT_ERROR) {
            adxf->skpos += rdsct;
            adxf_CloseSjStm(adxf);
        }
    }
    if (adxf->stopnw_flg == 1) {
        stat = ADXSTM_GetStat(adxf->stm);
        if (stat == ADXSTM_STAT_STOP) {
            adxf->rdsct = ADXSTM_Tell(adxf->stm) - adxf->skpos;
            adxf_CloseSjStm(adxf);
            adxf->stat = stat;
            adxf->stopnw_flg = 0;
        }
    }
}

void ADXF_ExecServer(void)
{
    AdxfHandle *adxf;
    int i;

    ADXCRS_Lock();
    adxf = adxf_obj;
    for (i = 0; i < ADXF_OBJ_MAX; i++, adxf++) {
        if (adxf->used == 1) {
            adxf_ExecOne(adxf);
        }
    }
    ADXCRS_Unlock();
}

int ADXF_Seek(AdxfHandle *adxf, int ofst, int whence)
{
    adxf_SetCmdHstry(ADXF_CMD_SEEK, ADXF_CMD_ENTER, (int)adxf, ofst, whence);
    if (adxf == 0) {
        ADXERR_CallErrFunc1("E9040825:'adxf' is NULL.(ADXF_Seek)");
        return ADXF_ERR_PRM;
    }
    if (adxf->stat == ADXF_STAT_READING) {
        ADXF_Stop(adxf);
    }
    if (whence == ADXF_SEEK_SET) {
        adxf->skpos = ofst;
    } else if (whence == ADXF_SEEK_CUR) {
        adxf->skpos = adxf->skpos + ofst;
    } else if (whence == ADXF_SEEK_END) {
        adxf->skpos = adxf->fnsct + ofst;
    } else {
        ADXERR_CallErrFunc1("E9040826:'type' is illigal.(ADXF_Seek)");
        return ADXF_ERR_PRM;
    }
    if (adxf->skpos < 0) {
        adxf->skpos = 0;
    } else if (adxf->fnsct < adxf->skpos) {
        adxf->skpos = adxf->fnsct;
    }
    adxf_SetCmdHstry(ADXF_CMD_SEEK, ADXF_CMD_LEAVE, (int)adxf, ofst, whence);
    return adxf->skpos;
}

int ADXF_Tell(AdxfHandle *adxf)
{
    if (adxf == 0) {
        ADXERR_CallErrFunc1("E9040827:'adxf' is NULL.(ADXF_Tell)");
        return ADXF_ERR_PRM;
    }
    return adxf->skpos;
}

int ADXF_GetFsizeSct(AdxfHandle *adxf)
{
    return adxf->fnsct = (ADXF_GetFsizeByte(adxf) + ADXSTM_SCT_LEN - 1) / ADXSTM_SCT_LEN;
}

int ADXF_GetFsizeByte(AdxfHandle *adxf)
{
    if (adxf == 0) {
        ADXERR_CallErrFunc1("E9040828:'adxf' is NULL.(ADXF_GetFsizeSct)");
        return ADXF_ERR_PRM;
    }
    if (adxf->fsize > ADXF_MAX_FSIZE) {
        ADXSTM_OpenCvfs(adxf->stm);
        if (ADXSTM_GetStat(adxf->stm) == ADXSTM_STAT_ERROR) {
            return ADXF_ERR_FSIZE;
        }
    }
    adxf->fsize = ADXSTM_GetFileLen(adxf->stm);
    return adxf->fsize;
}

int ADXF_GetNumReqSct(AdxfHandle *adxf, int *ofst)
{
    if (adxf == 0) {
        ADXERR_CallErrFunc1("E9040830:'adxf' is NULL.(ADXF_GetNumReqSct)");
        *ofst = 0;
        return ADXF_ERR_PRM;
    }
    *ofst = adxf->rdstpos;
    return adxf->rqsct;
}

int ADXF_GetNumReadSct(AdxfHandle *adxf)
{
    if (adxf == 0) {
        ADXERR_CallErrFunc1("E9040831:'adxf' is NULL.(ADXF_GetNumReadSct)");
        return ADXF_ERR_PRM;
    }
    return adxf->rdsct;
}

int ADXF_GetStat(AdxfHandle *adxf)
{
    if (adxf == 0) {
        ADXERR_CallErrFunc1("E9040832:'adxf' is NULL.(ADXF_GetStat)");
        return ADXF_ERR_PRM;
    }
    return adxf->stat;
}

int adxf_ChkPrmGfr(unsigned int ptid, int flid)
{
    AdxfPtInfo *ptinfo;

    if (ptid >= ADXF_PART_MAX) {
        ADXERR_CallErrFunc1("E9040828:'ptid' is range outside.");
        return ADXF_ERR_PRM;
    }
    ptinfo = adxf_ptinfo[ptid];
    if (ptinfo == 0) {
        ADXERR_CallErrFunc1("E9040828:'ptid' is range outside.");
        return ADXF_ERR_PRM;
    }
    if (flid < 0 || flid >= ptinfo->nfile) {
        ADXERR_CallErrFunc1("E9040828:'flid' is range outside.");
        return ADXF_ERR_PRM;
    }
    return 0;
}

int ADXF_GetFnameRange(int ptid, int flid, char *fname, int *ofst, int *nsct)
{
    void *dir[4];

    return ADXF_GetFnameRangeEx(ptid, flid, fname, dir, ofst, nsct);
}

/* Where file flid of a loaded partition lies: the AFS file's name and directory, the sector it starts at and its sectors.
 * The table has the first file's place (top) and then the files' lengths, so the place is a sum; the entries are 32 or 16
 * bits wide. */
int ADXF_GetFnameRangeEx(int ptid, int flid, char *fname, void **dir, int *ofst, int *nsct)
{
    AdxfPtInfo *ptinfo;
    int result = adxf_ChkPrmGfr(ptid, flid);
    int top;
    int i;

    if (result < 0) {
        *dir = 0;
        *ofst = -1;
        *nsct = -1;
        return result;
    }
    ptinfo = adxf_ptinfo[ptid];
    if (ptinfo->fmglong == 1) {
        unsigned int *nsct_tbl = &ptinfo->top;

        top = *nsct_tbl++;
        for (i = 0; i < flid; i++) {
            top += nsct_tbl[i];
        }
        *nsct = nsct_tbl[flid];
    } else {
        unsigned short *nsct_tbl = (unsigned short *)&ptinfo->top;

        top = *nsct_tbl++;
        for (i = 0; i < flid; i++) {
            top += nsct_tbl[i];
        }
        *nsct = nsct_tbl[flid];
    }
    strncpy(fname, ptinfo->fname, ADXF_FNAME_MAX);
    *dir = ptinfo->curdir;
    *ofst = ptinfo->ofst + top;
    return result;
}

char *ADXF_GetFnameFromPt(int ptid)
{
    return adxf_ptinfo[ptid]->fname;
}

/* With 1, a read into memory clears the CPU's cache of its buffer before and after (ADXF_Ocbi). OCBI is what the Dreamcast's processor
 * calls that. It is off at first, and nothing in the game calls this. */
void ADXF_SetOcbiSw(int sw)
{
    adxf_dcache_sw = sw;
}

void ADXF_SetReqRdSct(AdxfHandle *adxf, int rqrdsct)
{
    if (adxf->stat == ADXF_STAT_READING) {
        ADXERR_CallErrFunc1("E0041201:state is reading(ADXF_SetReqRdSct)");
        return;
    }
    adxf->rqrdsct = rqrdsct;
}

int ADXF_GetStatRead(AdxfHandle *adxf)
{
    if (adxf == 0)
        return 0;
    if (adxf->stm == 0)
        return 0;
    return ADXSTM_GetReadFlg(adxf->stm);
}

int ADXF_GetFileSize(const char *fname)
{
    return cvFsGetFileSize(fname);
}
