/* The MWSFD player handle (MWPLY): one 696-byte entry of the player table in the MWSFD work area. */
#ifndef DW4_CRI_MWPLY_H
#define DW4_CRI_MWPLY_H

#include "dw4/cri/sj.h"

typedef struct MwsfdPly MwsfdPly;

/* The kinds of file (MwsfdCreInf.type). */
enum {
    MWSFD_FTYPE_NON = 0,
    MWSFD_FTYPE_SFD = 1,           /* a system stream with video and audio */
    MWSFD_FTYPE_MPV = 2,           /* MPEG video alone; this version refuses it */
    MWSFD_FTYPE_VONLYSFD = 3       /* a system stream with video only */
};

/* How the movie is put over the picture behind it (MwsfdCreInf.compoMode, mwPlyFxSetCompoMode), and what a CRI header says of a
 * movie. */
enum {
    MWSFD_COMPO_AUTO = 0,          /* what the movie's header says */
    MWSFD_COMPO_OPAQ = 0x11,       /* opaque */
    MWSFD_COMPO_ALPHFULL = 0x21,   /* the lower half of the picture is the alpha */
    MWSFD_COMPO_ALPHLUMI = 0x31,   /* luminance key */
    MWSFD_COMPO_ALPH3 = 0x41,      /* three levels of alpha, */
    MWSFD_COMPO_ALPH3_110 = 0x51,  /* the two ways a header tells of them */
    MWSFD_COMPO_ALPH3_211 = 0x61,
    MWSFD_COMPO_Z = 0x101          /* the lower half is a depth */
};

/* The format of the frames handed out (MwsfdCreInf.bufFmt, MwsfdFrm.buffmt). */
enum {
    MWSFD_BUFFMT_DEFAULT = 0,
    MWSFD_BUFFMT_MB_YCC420 = 1,    /* macroblocks, YCC 4:2:0 */
    MWSFD_BUFFMT_MB_ARGB8888 = 2,  /* macroblocks, 32-bit RGB */
    MWSFD_BUFFMT_PLN_YCC420 = 3    /* planes, YCC 4:2:0 */
};

/* MwsfdFrm.ptype */
enum {
    MWSFD_PTYPE_I = 1,
    MWSFD_PTYPE_P = 2,
    MWSFD_PTYPE_B = 3,
    MWSFD_PTYPE_D = 4
};

/* mwPlySetFrmSync */
enum {
    MWSFD_FRMSYNC_TIME = 0,        /* frames that are late are passed over */
    MWSFD_FRMSYNC_NONE = 1
};

/* the player's function table (mwsfd_if); CRI's mwPly* calls on a handle go through it */
typedef struct MwsfdPlyVtbl {
    void *reserved0[3];
    void (*vsyncProc)(void);                                  /* 12: mwSfdVsync */
    int (*execSvrHndl)(MwsfdPly *ply);                        /* 16: mwSfdExecSvrHndl */
    void (*destroy)(MwsfdPly *ply);                           /* 20: mwSfdDestroy */
    void (*startFname)(MwsfdPly *ply, char *fname);           /* 24: mwSfdStartFname */
    void (*stop)(MwsfdPly *ply);                              /* 28: mwSfdStop */
    int (*getStat)(MwsfdPly *ply);                            /* 32: mwSfdGetStat */
    void (*getTime)(MwsfdPly *ply, int *count, int *unit);    /* 36: mwSfdGetTime */
    void (*pause)(MwsfdPly *ply, int sw);                     /* 40: mwSfdPause */
    void (*setOutVol)(MwsfdPly *ply, int vol);                /* 44: mwSfdSetOutVol */
    int (*getOutVol)(MwsfdPly *ply);                          /* 48: mwSfdGetOutVol */
    void (*setOutPan)(MwsfdPly *ply, int channel, int pan);   /* 52: mwSfdSetOutPan */
    int (*getOutPan)(MwsfdPly *ply, int channel);             /* 56: mwSfdGetOutPan */
    void (*setSj)(MwsfdPly *ply, SjObj *sj);                  /* 60: mwSfdStartSj */
    void (*startMem)(MwsfdPly *ply, char *buf, int size);     /* 64: mwSfdStartMem */
} MwsfdPlyVtbl;

/* the creation parameters (mwPlyCreateSofdec), copied into the handle */
typedef struct MwsfdCreInf {
    int type;        /* 0: MWSFD_FTYPE_* */
    int maxBps;      /* 4: bits per second, from which the input buffer is sized */
    int maxWidth;    /* 8 */
    int maxHeight;   /* 12 */
    int nfrmPoolWk;  /* 16: frames in the work pool */
    int maxStm;      /* 20: files read at the same time; the input buffer grows by it */
    char *work;      /* 24: the player's malloc pool; 0 needs malloc functions */
    int workSize;    /* 28 */
    int compoMode;   /* 32: MWSFD_COMPO_*; _AUTO and _Z take the additional-information stream */
    int bufFmt;      /* 36: MWSFD_BUFFMT_*, not _PLN_YCC420 */
    int rsv[2];      /* 40: 0 */
} MwsfdCreInf;

/* what mwPlyGetHdrInf reports about the start of a file; valid is 0 for one that cannot be played */
typedef struct MwsfdHdrInf {
    int valid;
    int type;        /* MWSFD_FTYPE_* */
    int width;
    int height;
    int rate;        /* frames per second times 1000 */
    int frmnum;      /* 20: all video frames; this and the next three from the CRI header */
    int compoMode;   /* 24 */
    int numVid;      /* 28: video streams */
    int numAud;      /* 32: audio streams */
    int audioFreq;   /* 36 */
    int audioNch;    /* 40: audio channels */
} MwsfdHdrInf;

/* the player's own allocation pool */
typedef struct MwsfdMemPool {
    char *base;
    int size;
    char *cur;
    int used;
} MwsfdMemPool;

/* The siting of the chroma samples (M2vChromaPos). */
typedef enum MwsfdChromaPos {
    MWSFD_CHROMAPOS_COSITED = 0,
    MWSFD_CHROMAPOS_CENTRE = 1
} MwsfdChromaPos;

/* MwsfdFrm.frmType */
enum {
    MWSFD_FRMTYPE_PROG = 0,
    MWSFD_FRMTYPE_FIELD = 2        /* interlaced, or a frame that holds a single field */
};

/* What the luminance key makes transparent. */
typedef enum MwsfdLumiKey {
    MWSFD_LUMIKEY_BLACK = 0,
    MWSFD_LUMIKEY_WHITE = 1,
    MWSFD_LUMIKEY_END
} MwsfdLumiKey;

/* The picture details of the frame handed out: the last seven words of the SFD frame (SfdFrameInfo's
 * tail), copied unchanged. */
typedef struct MwsfdFrmTail {
    long long w[7];
} MwsfdFrmTail;

/* The frame mwPlyGetCurFrm hands out. */
typedef struct MwsfdFrm {
    unsigned char *bufadr;    /* 0: the decoder's output buffer */
    int buffmt;               /* 4: MWSFD_BUFFMT_* */
    int width;                /* 8 */
    int height;               /* 12 */
    int x_mb;                 /* 16: the size in macroblocks */
    int y_mb;                 /* 20 */
    int ptype;                /* 24: MWSFD_PTYPE_* */
    int fps;                  /* 28: frames per second times 1000 */
    int fno;                  /* 32: the number of the frame, and its time */
    int time;                 /* 36 */
    int tunit;                /* 40 */
    int concat_cnt;           /* 44: files joined before this one; number and time within it */
    int fno_per_file;         /* 48 */
    int time_per_file;        /* 52 */
    int errcnt;               /* 56: data errors in the picture, and those recovered from */
    int rcvcnt;               /* 60 */
    char *usrdat;             /* 64: the picture user data without its 4-byte header */
    int usrdatlen;            /* 68 */
    int frmType;              /* 72: MWSFD_FRMTYPE_* */
    char pad76[4];
    MwsfdFrmTail tail;        /* 80 */
} MwsfdFrm;

/* The picture information of the frame handed out, as SFX takes it (mwsfsfx_SetPicFmtToSfx). */
typedef struct MwsfdPicInf {
    unsigned int pictureStructure; /* 0 */
    unsigned int chromaFormat;     /* 4 */
    int progressiveFrame;          /* 8 */
    int topFieldFirst;             /* 12 */
    int repeatFirstField;          /* 16 */
    MwsfdChromaPos chromaPosH;     /* 20 */
    MwsfdChromaPos chromaPosV;     /* 24 */
    int rsv;                       /* 28: cleared when the information is taken, read nowhere */
} MwsfdPicInf;

/* What the CRI header of one of the joined files says. */
#define MWSFD_NSFH 8
typedef struct MwsfdSfhInf {
    int valid;          /* 0 */
    int no;             /* 4: the number of the file */
    int ccs;            /* 8: mwsffrm_AnalyCcs */
    int maxfrm;         /* 12: its video frames, -1 when not told */
    int compoMode;      /* 16: MWSFD_COMPO_* */
} MwsfdSfhInf;

/* a picture user buffer: (nfrmPoolWk + 4) units of `unit` bytes */
typedef struct MwsfdPicUsrBuf {
    char *addr;
    int size;
    int unit;
} MwsfdPicUsrBuf;

typedef struct MwsfdUsrBuf {
    char *buf; /* 0 */
    int size;  /* 4 */
    int concatCnt; /* 8: the concatenation count of the last frame taken (-1 after a reset) */
} MwsfdUsrBuf;

typedef struct MwsfdAddInf {
    int valid;  /* 0 */
    char *addr; /* 4 */
    int size;   /* 8 */
} MwsfdAddInf;

/* MWSST (mwsfsst.c): an audio player besides ADXT, given by a table of functions, and the ring it plays from */
typedef struct MwsfdSst {
    int created;            /* 0: 1 once MWSST_Create succeeded */
    char *work;             /* 4 */
    int workSize;           /* 8 */
    SjObj *sj;              /* 12: SJRBF over work */
    int stmNo;              /* 16: the audio stream it takes */
    int extHn;              /* 20: the audio player's handle */
} MwsfdSst;

/* the player's state (mwPlyGetStat) */
typedef enum MwsfdStat {
    MWSFD_STAT_STOP = 0,
    MWSFD_STAT_PREP = 1,
    MWSFD_STAT_PLAYING = 2,
    MWSFD_STAT_PLAYEND = 3,
    MWSFD_STAT_ERROR = 4
} MwsfdStat;

struct MwsfdPly {
    MwsfdPlyVtbl *vtbl;             /* 0 */
    volatile int used;                       /* 4 */
    MwsfdStat stat;                 /* 8 */
    MwsfdCreInf cre;                /* 12 */
    int rsvMade;                    /* 60: set to 1 when the player is made; nothing reads it */
    void *sfd;                      /* 64: the SFD player handle */
    void *stm;                      /* 68: the MWSTM (ADXSTM) file stream */
    void *adxt;                     /* 72: the ADXT handle, mwPlyGetAdxtHn */
    struct LscObj *lsc;             /* 76: the link stream controller of seamless playback */
    int compoSet;                   /* 80: the composition mode asked for, */
    int compoMode;                  /* 84: and the one in use */
    int frmSync;                    /* 88: MWSFD_FRMSYNC_* */
    int sjbSize;                    /* 92: the input buffer size the MPV work calculation gives */
    int waitingSvr;                 /* 96: set while a caller waits for the server */
    int svrBusy;                    /* 100: set by the server around a pass */
    int inSfdExec;                  /* 104: set by the server around its SFD execution */
    int execFlg;                    /* 108: the server pass's used-state */
    int rsvMade2;                   /* 112: the same */
    signed char linkReq;            /* 116: mwPlyLinkStm's switch */
    signed char linkPrev;           /* 117: set on a 1 -> 0 link switch: a term is pending */
    signed char pause;              /* 118: the pause switch, re-applied on start */
    char pad119;
    int nEntry;                     /* 120: files entered by mwPlyEntryFname, cleared by mwSfdStop */
    struct SfdFrameInfo *curFrm;          /* 124: the frame held by mwPlyGetCurFrm */
    int frmGot;                     /* 128: frames handed out */
    int frmRel;                     /* 132: and given back */
    int numSkipDisp;                /* 136: frames passed over for being late */
    MwsfdPicInf pic;                /* 140 */
    void *sfx;                      /* 172 */
    char *sfxWork;                  /* 176 */
    int sfxWorkSize;                /* 180 */
    int sfhCnt;                     /* 184: CRI headers met: one for each joined file */
    int sfhNo;                      /* 188: the file the last frame was from */
    int sfhWr;                      /* 192 */
    MwsfdSfhInf sfhInf[MWSFD_NSFH]; /* 196: by the file's number, modulo */
    MwsfdPicUsrBuf sysPicUsrBuf;    /* 356: carved from the buffer given to mwsfcre_SetupPicUsrDat */
    MwsfdPicUsrBuf attPicUsrBuf;    /* 368: the one given to mwPlyAttachPicUsrBuf */
    MwsfdPicUsrBuf *picUsrBuf;      /* 380: the one in use */
    char *udbuf;                    /* 384 */
    int udbufsize;                  /* 388 */
    char *ud;                       /* 392: the current picture's user data */
    int udsize;                     /* 396 */
    SjObj *addInfSj;               /* 400 */
    char *addInfBase;               /* 404 */
    int addInfSize;                 /* 408 */
    MwsfdUsrBuf usrBuf;             /* 412 */
    MwsfdAddInf addInf;             /* 424 */
    char pad436[4];
    char *fname;                    /* 440 */
    int fnameMax;                   /* 444: capacity of fname */
    int stmReq;                     /* 448: a file read is still to be started on stm */
    void *stmDir;                   /* 452: the range of the file to read */
    int stmOfst;                    /* 456 */
    int stmNsct;                    /* 460 */
    SjObj *sj;                      /* 464: the SJ the SFD reads from */
    SjObj *defSj;                   /* 468: the player's own input SJ, mwPlyGetInputSj */
    char *inputBuf;                 /* 472: the input ring buffer */
    int inputBufSize;               /* 476 */
    int inputXSize;                 /* 480 */
    int srcType;                    /* 484: SFD_SUPPLY_USR */
    char *srcBuf;                   /* 488: the caller's SJ: buffer address, size and extra size, all 0 */
    int srcSize;                    /* 492 */
    int srcXSize;                   /* 496 */
    SjObj *memSj;                   /* 500: the SJ made over mwSfdStartMem's buffer */
    char *memBuf;                   /* 504 */
    int memSize;                    /* 508 */
    MwsfdMemPool pool;              /* 512 */
    int mallocCnt;                  /* 528 */
    void *mallocBlk[32];            /* 532: MWSFD_Malloc's blocks, freed together */
    MwsfdSst sst;                   /* 660: the SST input */
    char pad684[8];
    int rsv;                        /* 692: cleared by mwSfdStopDec, read nowhere */
};

#endif
