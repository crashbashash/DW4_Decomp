/* CRI SFD: the Sofdec playback library. An SFD handle takes a Sofdec stream apart and decodes it through a graph of stream
 * modules (sfdtrn.c) with buffers between them:
 *
 *   input -> [system] -> demultiplexer -> [video] -> MPEG decoder -> [frames]       -> video output
 *                                      -> [audio] -> ADXT         -> [audio ring]   -> audio output
 *                                      -> [user]  -> user outputs
 *
 * MWSFD (cri_mwsfd.h), the player the application calls, runs the handle's server step (SFD_ExecOne) each frame. The handle is
 * passed as `void *sfd`; every SFD file reads it as the one handle object, SfdPly (sfdply.h). This header holds the
 * handle's parts. */
#ifndef DW4_CRI_SFD_H
#define DW4_CRI_SFD_H

#include "dw4/cri/sfderr.h"
#include "dw4/cri/sj.h"

struct SfdRecSlot;
struct SfdRec;
struct SfdMpvPara;
struct SfdPlanes;
struct SfdFrameInfo;
struct SfdPly;
struct SfdFrmPara;
struct MpvHn;

/* The states of a handle (SFD_GetHnStat), which SfdPly.stat holds and SfdPly.reqStat asks for; negative after an error. */
enum {
    SFD_STAT_FREE = 0,
    SFD_STAT_STOP = 1,
    SFD_STAT_PREP = 2,      /* the input is read and decoded until enough is ready */
    SFD_STAT_STBY = 3,      /* prepared, waiting for the start */
    SFD_STAT_PLAY = 4,
    SFD_STAT_FIN = 6        /* played to the end */
};

#define SFD_NHN 8             /* handles that can exist at a time */

/* The states of all handles together (SFD_GetSvrStat). */
enum {
    SFD_SVRSTAT_IDLE = 0,   /* no handle, or only free ones */
    SFD_SVRSTAT_BUSY = 1,
    SFD_SVRSTAT_END = 2     /* every handle has finished or failed */
};

/* What SFPL2_Pause passes on to the time and the audio. */
enum {
    SFD_PAUSE_OFF = 0,
    SFD_PAUSE_ON = 1,
    SFD_PAUSE_STEP = 2      /* a pause while paused: goes on by one frame */
};

/* The stream modules of a handle, by slot. */
enum {
    SFD_TR_INPUT = 0,       /* the application writes the stream (sfdsup.c) */
    SFD_TR_SYSTEM = 1,      /* the MPEG system stream demultiplexer (sfmps.c) */
    SFD_TR_VIDEO = 2,       /* the MPEG video decoder (sfmpv.c) */
    SFD_TR_AUDIO = 3,       /* the ADX decoder (sfadx.c) */
    SFD_TR_VIDEO_POST = 4,  /* a stage between decoder and output; this library has none */
    SFD_TR_AUDIO_POST = 5,  /* the same for audio */
    SFD_TR_VIDEO_OUT = 6,   /* the application takes the frames (sfdout.c) */
    SFD_TR_AUDIO_OUT = 7,   /* the audio decoder plays by itself (sfdusr.c) */
    SFD_TR_USER_OUT = 8,    /* private streams for the application (sfdainf.c) */
    SFD_TR_NUM = 9,
    SFD_TR_NONE = 9
};

/* The entries of a stream module (SfdTrnFn tables, SFTRN_CallTrtTrif). */
enum {
    SFD_TRF_INIT = 0,
    SFD_TRF_FINISH = 1,
    SFD_TRF_EXEC_SERVER = 2,
    SFD_TRF_CREATE = 3,
    SFD_TRF_DESTROY = 4,
    SFD_TRF_STANDBY = 5,
    SFD_TRF_START = 6,
    SFD_TRF_STOP = 7,
    SFD_TRF_PAUSE = 8,
    SFD_TRF_GET_WRITE = 9,
    SFD_TRF_ADD_WRITE = 10,
    SFD_TRF_GET_READ = 11,
    SFD_TRF_ADD_READ = 12,
    SFD_TRF_SEEK = 13,
    SFD_TRF_NUM = 14
};

/* Times that are no time: what the count of a time and its unit holds instead. */
#define SFTIM_NOT_PLAYING (-1)  /* the time while the handle does not play */
#define SFTIM_NO_CLOCK (-2)     /* the time without a clock: every frame is due */
#define SFSEE_NO_SEEK (-3)      /* no seek was asked for */
#define SFD_ETIME_NONE (-4)     /* no end time */
#define SFTIM_SPEED_NORMAL 1000  /* SfdTim.speed */
#define SFTIM_UNSET (-5)        /* a time not known yet */
#define SFTIM_NEVER 0x7FFFFFFF  /* later than any time */
#define SFD_PTS_FREQ 90000      /* time stamps per second */
#define SFSEE_UNKNOWN (-8)      /* the total time of a movie before it is known */

/* A clock source: the time of the handle as a count of units. */
typedef int (*SfdTimeFn)(void *sfd, int *time, int *unit);

/* A time code: the frame-rate index into SFTIM_prate, the drop-frame flag and the hours to frames; repeat
 * counts the fields the picture repeats and field the half frame. */
typedef struct SfdTimeCode {
    int rate;      /* 0 */
    int drop;      /* 4 */
    int hour;      /* 8 */
    int minute;    /* 12 */
    int second;    /* 16 */
    int frame;     /* 20 */
    int add;       /* 24: added to frame */
    short repeat;  /* 28 */
    short field;   /* 30 */
} SfdTimeCode;

/* A time with the time code it came from (SFTIM_InitTtu). */
typedef struct SfdTimeRec {
    int valid;       /* 0 */
    SfdTimeCode tc;  /* 4 */
    int time;        /* 36 */
    int unit;        /* 40 */
} SfdTimeRec;

/* A ratio of 64-bit counts: a time and its unit. */
typedef struct SfdRatio {
    long long num;
    long long den;
} SfdRatio;

/* The time stabiliser of a handle (sfdtst.c). The master is the clock to follow, the audio; help is a finer clock the time is
 * read from. Every SfdRatio is a time. */
typedef struct SfdTst {
    int tstflg;                /* 0: the stabiliser is on */
    unsigned int pastat;       /* 4: paused */
    unsigned int adjmode;      /* 8: the master runs */
    int adjflg;                /* 12: the output is corrected by the master; 0 once the audio has ended */
    int count;                 /* 16: the values of the moving average */
    int pos;                   /* 20 */
    int values[60];            /* 24: the last differences of master and output */
    SfdRatio master;           /* 264: the times of the last call */
    SfdRatio help;             /* 280 */
    SfdRatio out;              /* 296 */
    SfdRatio tolerance;        /* 312: the average difference left alone */
    SfdRatio excess;           /* 328: a difference after which the output jumps to the master */
    SfdRatio adj_start;        /* 344: added to the master's time at the first start, */
    SfdRatio adj_poff;         /* 360: and when a pause ends */
    long long base_hlp;        /* 376: the output runs on from base_out by the help clock from base_hlp on; -1 with none */
    long long base_out;        /* 384 */
    long long mt_max;          /* 392: the latest time of the master */
    int adj_limit;             /* 400: counters for the debug print from here on */
    int adj_front;
    int adj_rear;
    int resethist;
    int excesserr;
    int movave_1st;            /* the average, before and after a correction */
    int movave_2nd;
    int diff_l_max;            /* the difference while the master stands, */
    int diff_l_min;
    int diff_a_max;            /* and while it runs */
    int diff_a_min;
    int pad444;
} SfdTst;

#define SFD_PICUSR_EXTRA 4      /* the pictures need so many user data buffers more than there are frames */
#define SFD_NFIELD 64           /* SfdTim.fields */

#define SFCON_NHIST 32

/* Joined files (sfdsync.c): the length of all before the one playing, and that sum after each of the last files. */
typedef struct SfdSyncTally {
    int total;           /* 0 */
    int count;           /* 4 */
    int history[SFCON_NHIST];     /* 8 */
} SfdSyncTally;

/* The queue in which the audio handler tells the video handler the samples of each file joined (SFCON_WriteTotSmplQue). */
typedef struct SfdSyncQueue {
    int sfreq;           /* 0: the sampling frequency given with the last entry */
    int samples;         /* 4: the audio samples of the files joined so far */
    int wr;              /* 8 */
    int rd;              /* 12 */
    int items[SFCON_NHIST];       /* 16 */
} SfdSyncQueue;

/* The repeated fields of the picture with one temporal reference, and the fields accumulated before it. */
typedef struct SfdFieldEntry {
    short repeat;
    unsigned short total;
} SfdFieldEntry;

/* The video PTS manager entry kept across a player reset. */
typedef struct SfdPtsm {
    int mgr;             /* 0: the manager; a reset re-attaches a non-zero one */
    int rsv[2];          /* 4: copied with it; never read */
} SfdPtsm;

/* A stream header's audio stream. */
typedef struct SfdHdrAudio {
    int codec;
    int layer;
    int nch;
    int sfreq;
} SfdHdrAudio;

/* What a stream header says about the whole movie: its elementary streams, lengths and frames. */
typedef struct SfdHdrMux {
    int numElemTot;
    int numElemAud;
    int numElemVid;
    int numElemPrv;      /* private streams */
    int maxPlyLenAud;
    int maxPlyLenVid;    /* milliseconds */
    int maxFrmNum;
} SfdHdrMux;

/* A stream header's video stream. */
typedef struct SfdHdrVideo {
    int codec;      /* 0 */
    int bitRate;    /* 4 */
    int width;      /* 8 */
    int height;     /* 12 */
    int frameRate;  /* 16 */
    int hasFtr;     /* 20: the header describes the stream's features, the fields that follow */
    int colType;    /* 24 */
    int picType;    /* 28 */
    int fixFlg;     /* 32: constant bit rate */
    int shcFixFlg;  /* 36: every sequence header is the same */
    int expand;     /* 40 */
    int gopN;       /* 44: the pictures of a group */
    int gopM;       /* 48: the distance of its reference pictures */
} SfdHdrVideo;

/* What the CRI header in private stream 2 says about a movie, and the header bytes it was read from. */
typedef struct SfdHdrInf {
    int valid;           /* 0 */
    int verMajor;        /* 4 */
    int verMinor;        /* 8 */
    int byteRate;        /* 12: bytes per second; negative before version 1.10 */
    int hdrSize;         /* 16 */
    int packType;        /* 20 */
    int pketSizLen;      /* 24: the bytes of a packet's length field */
    int packSize;        /* 28 */
    SfdHdrMux mux;       /* 32 */
    int stmidPrv1;       /* 60: 0xBD, private stream 1, when present */
    int stmidPrv2;       /* 64: 0xBF, private stream 2, when present */
    int stmidAud;        /* 68: the first audio stream, 0xC0 to 0xDF */
    int stmidVid;        /* 72: the first video stream, 0xE0 to 0xEF */
    SfdHdrAudio audio;   /* 76 */
    SfdHdrVideo video;   /* 92 */
    int size;            /* 144 */
    char data[2048];     /* 148 */
} SfdHdrInf;

/* The stream information of a handle (handle +2316), cleared by sfply_InitMvInf and filled from the
 * stream header, the first picture's attributes and the system header (SFD_GetMvInf). */
typedef struct SfdMvInf {
    int width;           /* 0: the picture size */
    int height;          /* 4 */
    int mbWidth;         /* 8: the size in macroblocks */
    int mbHeight;        /* 12 */
    int bitRate;         /* 16: the sequence header's bit rate; 0 until a picture is read */
    int frameRate;       /* 20: the frame-rate index into SFTIM_prate */
    int muxRate;         /* 24: the pack header's mux rate */
    int fixedFlag;       /* 28: the system header's fixed flag; 1 until one is read */
    int vbvSize;         /* 32: the sequence header's VBV buffer size */
    int audioBound;      /* 36: audio streams; -1 until known */
    int videoBound;      /* 40: video streams */
    int privateBound;    /* 44: private streams */
    int f48[4];
} SfdMvInf;

/* The playback information of a handle (handle +2384, SFD_GetPlyInf): decode and skip counts, the
 * buffer-pause state and the 64-bit flow counters of the system stream, the video input, the audio input
 * and the audio decoder's stream joint. */
typedef struct SfdPlyInf {
    int numTotalDec;     /* 0: pictures decoded */
    int numSkip;         /* 4: skipped decodes, empty B pictures included */
    int dctCnt[2];       /* 8: MPV_GetDctCnt after each picture; always 0 */
    int numSkipEmptyB;   /* 16 */
    int numSkipEmptyP;   /* 20: empty P pictures skipped */
    int frmOut;          /* 24: a frame is handed out (SFD_GetFrm until SFD_RelFrm) */
    int bpaActive;       /* 28: playback paused for want of data */
    int noSupply;        /* 32: times playback paused for want of data (MwsfdPlyInf no_supply_cnt) */
    int vidShort;        /* 36: the video input holds no whole picture */
    int noFreeFrm;       /* 40: the decoder found no free frame */
    int lockCnt;         /* 44: frames locked by SFD_LockFrm */
    long long sysFlow;   /* 48: the system stream ring's flow count */
    long long sysByte;   /* 56: system stream bytes demultiplexed */
    long long sysSkip;   /* 64 */
    long long vidFlow;   /* 72: the video input ring's flow count */
    long long vidByte;   /* 80: video bytes handed to the decoder */
    long long vidSkip;   /* 88: video bytes skipped up to a start code */
    long long audInWr;   /* 96: the audio input ring: written */
    long long audInRd;   /* 104: read */
    long long audByte;   /* 112: audio bytes handed to the decoder */
    long long audSjWr;   /* 120: the decoder's stream joint: written */
    long long audSjRd;   /* 128: read */
    long long audSjRsv;  /* 136: the third count of the joint's group, cleared with it and written nowhere */
    int f144[4];
} SfdPlyInf;

/* What the start of a stream says it is: which handlers would play it and the movie's parameters. */
typedef struct SfdAnaInf {
    char found;          /* 0 */
    char isAv;           /* 1 */
    char pad2[2];
    const void *system;        /* 4: the MPS handler when the data is a system stream */
    const void *video;         /* 8: the video handler */
    const void *audio;         /* 12: the audio handler */
    int packSize;        /* 16; -1 when the packs are not evenly spaced */
    int width;           /* 20 */
    int height;          /* 24 */
    int bps;             /* 28 */
    int frameRate;       /* 32 */
    int vbvSize;         /* 36 */
    signed char nch;     /* 40 */
    char pad41[3];
    int sfreq;           /* 44 */
    char pad48[16];
} SfdAnaInf;

/* The callback told about each error of a handle. */
typedef void (*SfdErrFn)(void *obj, int code);

/* An error block: the first code recorded and the callback told about each error. */
typedef struct SfdErrInf {
    SfdErrFn func;                      /* 0 */
    void *obj;                          /* 4 */
    int code;                           /* 8 */
    int errcnt;                         /* 12: data errors of the pictures decoded */
    int rcvcnt;                         /* 16: errors recovered from */
} SfdErrInf;

/* The external clock SFD_SetExtClockFn installs. */
typedef int (*SfdExtClockFn)(int ctx, int *time, int *unit);
/* The user's skip decision SFD_SetUsrIsSkipFn installs. */
typedef int (*SfdIsSkipFn)(void *sfd, int type, int time, int unit);

/* The time work of a handle (sftim.c), at handle +3368: the clock sources, the time stamps of the stream,
 * the decode tallies, the clock state, the time stabiliser, the field table and the PTS manager entry. */
typedef struct SfdTim {
    SfdTimeFn timefn[6];       /* 0: clock sources; [4] is the user's */
    SfdIsSkipFn isSkipFn;      /* 24 */
    SfdTimeCode tc;            /* 28 */
    SfdTimeRec head;           /* 60: the stream's first picture; the other records count from it */
    SfdTimeRec furthest;       /* 104: the furthest picture so far */
    SfdTimeRec tot;            /* 148: the total time */
    SfdTimeRec cur;            /* 192: the picture being decoded */
    SfdTimeRec vstart;         /* 236: the last picture skipped before the video starts */
    SfdTimeRec vofst;          /* 280: the first picture decoded */
    int astart_smpl;           /* 324: SFTIM_SetStartTime */
    int astart_sfreq;          /* 328 */
    int pad332;
    long long baseTime;        /* 336 */
    long long ofsTime;         /* 344 */
    int concat_frmcnt;         /* 352: the IPU frame count when the last file was joined */
    SfdSyncTally tally;        /* 356 */
    SfdSyncQueue queue;        /* 492 */
    int out_time;              /* 636: the time of the last frame handed out */
    int out_unit;              /* 640 */
    int dec_time;              /* 644: the time of the furthest frame decoded */
    int dec_unit;              /* 648 */
    int now;                   /* 652: the current time, taken from the clock source (sftim_UpdateTime) */
    int now_unit;              /* 656 */
    int itime;                 /* 660: the time of the last I picture */
    int itime_gap;             /* 664: the usual distance of two, 0x7FFFFFFF until known; then the longest and shortest */
    int itime_gap_max;         /* 668 */
    int itime_gap_min;         /* 672 */
    int usr_frm_sync;          /* 676: SFD_OutUsrFrmSync calls */
    volatile int vsync_time;   /* 680: the V-syncs played, times 1000 at normal speed */
    int speed;                 /* 684: 1000 = normal */
    int disp_sync_cnt;         /* 688: SFD_OutDispSync calls */
    int disp_sync_time;        /* 692 */
    int disp_sync_unit;        /* 696 */
    int gr_passed;             /* 700: sftim_IsGrExecTime: frames passed since its last close decision */
    float gr_passed_time;      /* 704: the frame counted there last */
    int gr_verdict;            /* 708: that decision */
    float gr_time;             /* 712: the frame it was about */
    volatile int wait_time;    /* 716: V-syncs since the first frame was asked for; -1 before */
    int chg_base;              /* 720: the clock when the time last changed */
    SfdExtClockFn ext_fn;      /* 724: the application's clock (SFD_SetExtClockFn) */
    volatile int ext_last;     /* 728: its last count */
    volatile int ext_time;     /* 732: the counts played */
    volatile int ext_unit;     /* 736: counts per second */
    volatile int ext_wrap;     /* 740: the count after which it starts at 0 again */
    int ext_obj;               /* 744 */
    int pad748;
    SfdTst tst;                /* 752 */
    SfdFieldEntry fields[SFD_NFIELD];  /* 1200: by temporal reference */
    SfdPtsm ptsm;              /* 1456 */
    char pad1468[36];
} SfdTim;

/* The clock sources, SFD_COND_SYNCMODE and the index in SfdTim.timefn. */
enum {
    SFD_SYNCMODE_NONE = 0,          /* no clock: every frame is due */
    SFD_SYNCMODE_VSYNC = 1,
    SFD_SYNCMODE_AUDIO = 2,
    SFD_SYNCMODE_USR_FRM = 3,       /* SFD_OutUsrFrmSync; the time is only ever "not playing" */
    SFD_SYNCMODE_USR_FN = 4,        /* SFD_SetUsrTimeFn */
    SFD_SYNCMODE_EXT_CLOCK = 5      /* SFD_SetExtClockFn */
};

/* SFD_COND_ETRG: the output whose end is the end of the movie. */
enum {
    SFD_ETRG_BOTH = 0,
    SFD_ETRG_AUDIO = 1,
    SFD_ETRG_VIDEO = 2,
    SFD_ETRG_EITHER = 3
};

/* The SFD conditions (SFD_SetCond, SFSET_GetCond): a handle's settings, read by index. Callbacks are kept in them as
 * a function and the object it is given. */
enum {
    SFD_COND_DEC_RECOVER = 0,       /* the MPEG decoder's conditions 1 and 2 (MPV_COND_RECOVER) */
    SFD_COND_DEC_COND2 = 1,
    SFD_COND_DEC_IPIC = 2,          /* I, P and B pictures are decoded; 0 skips them */
    SFD_COND_DEC_PPIC = 3,
    SFD_COND_DEC_BPIC = 4,
    SFD_COND_VIDEO = 5,             /* the movie has video to play */
    SFD_COND_AUDIO = 6,             /* the movie has audio to play */
    SFD_COND_DEC_EMPTY_PIC = 7,     /* pictures without a change are decoded; 0 skips them */
    SFD_COND_KEEPSUP = 8,           /* a reset keeps the supply pointer */
    SFD_COND_USR_DRAW_TIME = 14,    /* the application asks when to draw (SFD_IsDrawTime) and may take a frame at any time */
    SFD_COND_SYNCMODE = 15,         /* the clock source, SFD_SYNCMODE_* */
    SFD_COND_ETIME = 20,            /* the end time, SFD_ETIME_NONE for none */
    SFD_COND_ETUNIT = 21,           /* its unit */
    SFD_COND_PREP_SYSTEM_SIZE = 22, /* prepared once so many bytes of system stream are in */
    SFD_COND_PREP_NFRM = 23,        /* and so many frames decoded; -1 all the handle has */
    SFD_COND_ETRG = 25,             /* SFD_ETRG_* */
    SFD_COND_REPORT_ADXT_ERR = 26,
    SFD_COND_ADXT_SVR_FREQ = 27,    /* ADXT server calls per second */
    SFD_COND_ADJUST_Y16 = 28,       /* the header's colour type decides whether black is 16 (sfmpv_SetCondY16) */
    SFD_COND_VIDEO_CH = 29,         /* the stream to play; -1 the first one */
    SFD_COND_AUDIO_CH = 30,
    SFD_COND_DEC_FN = 36,           /* called after a picture is decoded, and after one is skipped */
    SFD_COND_SKIP_FN = 37,
    SFD_COND_MAX_SKIP = 38,         /* late pictures skipped in a row */
    SFD_COND_NEVER_SKIP = 39,
    SFD_COND_DEC_LEAD_TIME = 42,    /* a picture is late when so much time is left to its display */
    SFD_COND_DEC_LEAD_UNIT = 43,
    SFD_COND_GETFRM_LEAD = 44,      /* V-syncs times 1000 a frame is handed out before its time */
    SFD_COND_DRAW_LEAD = 45,        /* and is due for drawing (SFD_IsDrawTime) */
    SFD_COND_SYNC_MARGIN = 46,      /* how far frame and clock may be apart, in 1/10000 s (sftim_IsGrExecTime) */
    SFD_COND_HEAD_ANALY = 47,       /* only the head is analysed, for seeking: nothing is decoded */
    SFD_COND_SEEK_KEEP_SHC = 48,    /* after a seek decoding starts at a group too, with the sequence header kept */
    SFD_COND_LNKSTM = 49,           /* the next file follows in the same stream: end codes are passed over */
    SFD_COND_STAGNANT_SEC = 51,     /* seconds the audio time may stand still before that is an error; 0 no limit */
    SFD_COND_REFORM_TC = 52,        /* the time codes are made anew from the PTS; set when the stream's are of no use */
    SFD_COND_TC_GAP_SEC = 53,       /* a time code that far from the last one is an error */
    SFD_COND_LIMIT_TIME = 54,       /* milliseconds after which playback stops */
    SFD_COND_CH_SWITCH_ANY = 55,    /* a stream is changed at any packet of a lower number, not only at the first stream's */
    SFD_COND_SYSTEM_ENDCODE_SKIP = 56,
    SFD_COND_VIDEO_ENDCODE_SKIP = 57,
    SFD_COND_AUTO_VIDEO_CH = 59,    /* 2: with several video streams number 2 is played, not the first */
    SFD_COND_PREP_VBV = 60,         /* preparation waits for the decoder's buffer to fill as the stream asks */
    SFD_COND_TIMER_CH = 61,
    SFD_COND_TST_MOVAVE_RANGE = 62, /* the time stabiliser (sfdtst.c); its times in microseconds */
    SFD_COND_TST_TOLERANCE = 63,
    SFD_COND_TST_EXCESS_ERR = 64,
    SFD_COND_TST_ADJ_START = 65,
    SFD_COND_TST_ADJ_POFF = 66,
    SFD_COND_BPA = 67,              /* playback pauses by itself while data is missing */
    SFD_COND_BPA_ON_USEC = 68,      /* when less than so much decoded video is left, */
    SFD_COND_BPA_OFF_USEC = 69,     /* until there is so much */
    SFD_COND_BPA_OFF_SIZE = 70,     /* or so many bytes in the video ring */
    SFD_COND_TIME_BY_VBIN = 71,     /* the time is updated at the V-sync, not by SFD_UpdateTime */
    SFD_COND_TST = 72,              /* the time stabiliser is on */
    SFD_COND_HEAD_BROKEN_LINK = 73, /* the first group is decoded as if its link were broken */
    SFD_COND_SFH_FN = 75,           /* called with each CRI header */
    SFD_COND_SFH_OBJ = 76,
    SFD_COND_SHC_FN = 77,           /* called with each video sequence header */
    SFD_COND_SHC_OBJ = 78,
    SFD_COND_VIDEO_AUTO_OFF = 79,   /* SFD_COND_VIDEO and _AUDIO go off when the stream has none */
    SFD_COND_AUDIO_AUTO_OFF = 80,
    SFD_COND_SYSHD_FN = 85,         /* called with each system header */
    SFD_COND_SYSHD_OBJ = 86,
    SFD_COND_PSMAP_FN = 87,         /* handed to MPS_SetPsMapFn */
    SFD_COND_PSMAP_OBJ = 88,
    SFD_COND_PES_FN = 91,           /* called after each packet header */
    SFD_COND_PES_OBJ = 92,
    SFD_COND_SHC_DATA = 93,         /* a sequence header to decode with before the stream has brought one */
    SFD_COND_SHC_SIZE = 94,
    SFD_COND_SEQSIZE_FN = 95,       /* called with the picture size of each sequence header, may refuse it */
    SFD_COND_NUM = 100
};

/* The frame buffer format the handle was created with (MWSFD converts it with
 * mwl_convBufFmtFromSFD); an enum in CRI's header. */
typedef enum SfdBufFmt {
    SFD_BUFFMT_DEFAULT = 0,
    SFD_BUFFMT_MB_YCC420 = 1,     /* macroblocks, YCC 4:2:0 */
    SFD_BUFFMT_MB_ARGB8888 = 2,   /* macroblocks, 32-bit RGB */
    SFD_BUFFMT_PLN_YCC420 = 3     /* planes, YCC 4:2:0: the frames serve as the decoder's reference pictures */
} SfdBufFmt;

/* the bytes of a macroblock of 16 x 16 pixels, and of a frame with what its alignment takes; the planar format needs as much as
 * the other YCC one */
#define SFD_MB_ARGB8888_SIZE (16 * 16 * 4)
#define SFD_MB_YCC420_SIZE (16 * 16 * 3 / 2)
#define SFD_FRM_SIZE(fmt, mbWidth, mbHeight) \
    (((fmt) == SFD_BUFFMT_MB_ARGB8888 ? (mbWidth) * (mbHeight) * SFD_MB_ARGB8888_SIZE \
                                      : (mbWidth) * (mbHeight) * SFD_MB_YCC420_SIZE) + 64)

/* The buffers of a handle; SFD_BUF_NONE marks a module's end with no buffer connected. */
typedef enum SfdBufId {
    SFD_BUF_SYSTEM = 0,           /* the system stream */
    SFD_BUF_VIDEO = 1,            /* the video stream */
    SFD_BUF_AUDIO = 2,            /* the audio stream */
    SFD_BUF_VFRM = 3,             /* decoded frames */
    SFD_BUF_PCM = 4,              /* decoded audio */
    SFD_BUF_VFRM_POST = 5,        /* the two after the post-processing stages */
    SFD_BUF_PCM_POST = 6,
    SFD_BUF_USER = 7,             /* the user outputs */
    SFD_BUF_NUM = 8,
    SFD_BUF_NONE = 8
} SfdBufId;

/* The creation parameters (SFD_Create); the handle starts with a copy of them. The buffer work is cut
 * into the eight buffers by their sizes. */
typedef struct SfdCrePrm {
    const struct SfdTrnConfig *trnConfig;   /* 0: the stream modules by slot (SFTRN_InitHn) */
    char *bufWork;            /* 4 */
    int bufSize[SFD_BUF_NUM]; /* 8 */
    int unit;                 /* 40: the input's sector size, the zero padding of a short read */
    int nfrm;                 /* 44: the decoder's frame buffers */
    int width;                /* 48: the largest picture */
    int height;               /* 52 */
    SfdBufFmt bufFmt;         /* 56: the frame buffer format */
    char *work;               /* 60: the handle work */
    unsigned int workSize;    /* 64 */
} SfdCrePrm;

/* A time stamp queued with the data it belongs to. */
typedef struct SfdItem {
    long long pos;            /* 0; negative = none */
    unsigned int addr;        /* 8 */
    unsigned int size;        /* 12 */
} SfdItem;

/* The time-stamp queue of a ring buffer (SFPTS). */
typedef struct SfdRing {
    SfdItem *items;           /* 0 */
    int size;                 /* 4 */
    int count;                /* 8 */
    int wr;                   /* 12 */
    int rd;                   /* 16 */
} SfdRing;

/* The data waiting in a ring or its free space, in two pieces when it passes the ring's end (SFBUF_RingGetRead,
 * SFBUF_RingGetWrite). */
typedef struct SfdBufStat {
    SjChunk ck0;              /* 0 */
    SjChunk ck1;              /* 8 */
    char *tailData;           /* 16: what follows is always 0 */
    int tailLen;
    int tailFlag;
    int pad28;
} SfdBufStat;

/* What a ring's stream joint is laid over. */
typedef enum SfdSupplyKind {
    SFD_SUPPLY_INPUT_RING = 0,    /* the player's input ring */
    SFD_SUPPLY_MEM = 1,           /* a memory buffer */
    SFD_SUPPLY_USR = 2            /* a caller's SJ */
} SfdSupplyKind;

/* A ring buffer's supply: the stream joint it is fed from and the memory under it (SFD_SetSupplySj). */
typedef struct SfdSupplyPrm {
    SfdSupplyKind kind;       /* 0 */
    struct SjObj *sj;         /* 4 */
    char *buf;                /* 8 */
    int size;                 /* 12 */
    int xsize;                /* 16 */
    int rsv;                  /* 20: 0; SFD refuses an input ring where it is positive */
} SfdSupplyPrm;

/* The frame buffers; their size is 0 in this library, since the decoder has buffers of its own. */
typedef struct SfdBufVfrm {
    char *data;               /* 0 */
    int size;                 /* 4 */
    int rsv[2];
    struct SfdVfrm *vfrm;     /* 16: the information handed out for each */
} SfdBufVfrm;

/* The delimiter a ring's reader has reached and the end of the data searched for it (SFBUF_RingGetDlm). */
typedef struct SfdBufDlm {
    char *pos;
    char *end;
} SfdBufDlm;

/* A ring buffer: its supply, the delimiter, the totals written and read and the time-stamp queue. */
typedef struct SfdBufRing {
    SfdSupplyPrm sup;           /* 0 */
    SfdBufDlm dlm;            /* 24 */
    int wtot;                 /* 32 */
    int rtot;                 /* 36 */
    SfdRing ptsque;           /* 40 */
} SfdBufRing;

/* An audio ring: one area, cut into a ring for each channel once the sample format is known (SFBUF_FixAringBuf). */
typedef struct SfdBufAring {
    char *data;               /* 0 */
    int size;                 /* 4 */
    int usr;                  /* 8: a word of the decoder's */
    int bits;                 /* 12: per sample */
    int nch;                  /* 16 */
    char *ch0;                /* 20: the two channels */
    char *ch1;                /* 24 */
    int len;                  /* 28: the samples each holds */
    int wpos;                 /* 32: where the next sample is written and read */
    int rpos;                 /* 36 */
    int wtot;                 /* 40 */
    int rtot;                 /* 44 */
} SfdBufAring;

#define SFD_NUOCH 3           /* user outputs: 0 takes the CRI header, 1 and 2 the private stream of that number */

typedef void (*SfdUochFn)(void *obj, int id);

/* A user-data output of a buffer: the joint it goes into and the callbacks run around each put. */
typedef struct SfdUoch {
    struct SjObj *sj;
    SfdUochFn begin;
    SfdUochFn end;
    void *arg;
} SfdUoch;

/* What a buffer is, SfdBufEnt.mode. */
enum {
    SFBUF_MODE_VFRM = 1,      /* frames */
    SFBUF_MODE_ARING = 2,     /* an audio ring */
    SFBUF_MODE_UOCH = 3,      /* the user outputs' stream joints */
    SFBUF_MODE_NONE = 4,      /* a ring the handle was created without; SFD_SetSupplySj may give it one */
    SFBUF_MODE_RING = 5
};

/* A buffer of the handle and the stream modules writing and reading it, SFD_TR_NONE for none. */
typedef struct SfdBufEnt {
    int mode;                 /* 0: SFBUF_MODE_* */
    int used;                 /* 4 */
    int prepFlg;              /* 8 */
    int termFlg;              /* 12 */
    union {
        SfdBufRing ring;
        SfdBufAring aring;
        SfdBufVfrm vfrm;
        SfdUoch uoch[SFD_NUOCH];
    } u;                      /* 16 */
    int inTr;                 /* 76 */
    int outTr;                /* 80 */
    char pad84[32];
} SfdBufEnt;

/* A stream module's entry: init, finish, server, create, destroy, ... (SFTRN), called with the
 * arguments each one takes. */
typedef int (*SfdTrnFn)();

/* The stream modules the library is initialised with. */
#define SFTRN_NMODULE 15
typedef struct SfdTrnModules {
    const SfdTrnFn *fns[SFTRN_NMODULE];   /* 0 ends them */
} SfdTrnModules;

/* The stream modules of a handle by slot (SFD_TR_*). */
typedef struct SfdTrnConfig {
    const SfdTrnFn *fns[SFD_TR_NUM];
} SfdTrnConfig;

/* The ADX audio stream module's entries (sfadx.c); a handle whose audio slot holds it plays ADX. */
extern const SfdTrnFn SFD_tr_ad_adxt[];

/* What the application's audio-data callback is told about a write. */
typedef struct SfmpsWrInf {
    long pts;
    int len;
} SfmpsWrInf;
extern int (*sfmps_audio_fn)(void *obj, SfmpsWrInf *inf);

/* The default conditions of a new handle (sfdply.c). */
extern const int SFPLY_cond_dfl[];

/* What SFD_Init is given: the stream modules and the V-sync rate. */
typedef struct SfdInitPrm {
    const SfdTrnModules *modules;   /* 0 */
    int vrate;                /* 4 */
} SfdInitPrm;

/* The stream ids of packets, 0xBC (MPS_STMID_PSMAP) to 0xFF. */
#define SFMPS_NSTMID 68

/* The system stream handler's work (sfmps.c): the demultiplexer, an output per stream id 0xBC..0xFF
 * and the callback run on its data. */
typedef struct SfdMpsPrm {
    void *mps;                              /* 0: the MPS demultiplexer */
    int videoBound;                         /* 4: the most video streams a system header announced */
    int audioBound;                         /* 8: the most audio streams a system header announced */
    int pad12;
    long long startPts;                     /* 16 */
    long long firstPts;                     /* 24; LONG_MAX when unset */
    int nconcat;                            /* 32: end codes passed over in concatenated playback */
    int lastVid;                            /* 36: the last video stream id seen; INT_MAX when reset */
    int lastAud;                            /* 40: the last audio stream id seen */
    int firstVid;                           /* 44: the first video stream id seen; -1 when reset */
    int firstAud;                           /* 48: the first audio stream id seen */
    int videoCh;                            /* 52 */
    int audioCh;                            /* 56 */
    int endcode;                            /* 60: the last start code seen was an end code */
    struct SjObj *object[SFMPS_NSTMID];     /* 64: SFD_SetElementOutSj, by stream id from 0xBC on */
    int (*stmCb)(void *obj, int id);        /* 336: called after data went into one of them */
    void *stmCbObj;                         /* 340 */
    int skip;                               /* 344: bytes passed since an end code, up to a sector padding and not lost data;
                                             * -1 after a packet */
} SfdMpsPrm;

/* The ADX audio parameters (SFD_SetAdxtPara): the ring buffer and the ADXT work, both aligned to 32
 * bytes when set. */
typedef struct SfdAdxCfg {
    int bsize;         /* 0: ring buffer size */
    int xsize;         /* 4: its extra size */
    char *buf;         /* 8: the ring buffer */
    int maxnch;        /* 12 */
    int rsv;           /* 16: copied by SFD_SetAdxtPara, read nowhere */
    int worksize;      /* 20 */
    char *work;        /* 24: the ADXT work */
} SfdAdxCfg;

/* What is done with the audio data in the ring: sets *used to the bytes it has taken, and SfdAdxCtx.step to what comes next. */
typedef void (*SfdAdxStep)(struct SfdPly *hn, char *buf, int size, int *used);

/* The ADX audio handler's work (sfadx.c). */
typedef struct SfdAdxCtx {
    struct AdxtObj *adxt; /* 0 */
    struct SjObj *sj;  /* 4: what ADXT reads */
    SfdAdxCfg cfg;     /* 8 */
    int time;          /* 36 */
    int unit;          /* 40 */
    int pause;         /* 44: waiting for the start of playback */
    int discard;       /* 48: samples still to be dropped for the frames stepped in a pause */
    int seeked;        /* 52: the ADX header was made up after a seek */
    int skipsmpl;      /* 56: samples left out before the first one played */
    SfdAdxStep step;   /* 60: what is done with the next audio data */
    int noHdr;         /* 64: positive, sfadxt_GetHd reports no audio header */
    int svrfreq;       /* 68: SFD_COND_ADXT_SVR_FREQ as last given to ADXT */
    int total;         /* 72: the bytes given to ADXT */
    int rsv;           /* 76: cleared by sfadxt_InitInf, read nowhere */
} SfdAdxCtx;

/* The audio output of a handle (slot 7, SFAOAP): the renderer and the pan, volume and speed functions
 * of the audio handler. */
typedef struct SfdAoap {
    int rna;                                                   /* 0 */
    void (*setOutPan)(struct SfdPly *hn, int ch, int pan);      /* 4 */
    int (*getOutPan)(struct SfdPly *hn, int ch);                /* 8 */
    void (*setOutVol)(struct SfdPly *hn, int vol);              /* 12 */
    int (*getOutVol)(struct SfdPly *hn);                        /* 16 */
    void (*setSpeed)(struct SfdPly *hn, int speed);             /* 20 */
} SfdAoap;

/* The user outputs of the additional-information channel (slot 8). */
typedef struct SfainfList {
    int nout;
    SfdUoch out[SFD_NUOCH];
} SfainfList;

/* A stream module's place in the handle's stream graph: its flags, its work (a union of the modules'
 * work types), its entries and the buffers it reads and writes, SFD_BUF_NONE for none. */
typedef struct SfdTrnSlot {
    int prepFlg;              /* 0 */
    int termFlg;              /* 4 */
    union {
        void *obj;
        SfdMpsPrm *mps;
        struct SfdMpv *mpv;
        SfdAdxCtx *adxt;
        SfdAoap *aoap;
        SfainfList *uo;
    } hn;                     /* 8 */
    const SfdTrnFn *fns;            /* 12 */
    SfdBufId bufIn;           /* 16 */
    int bufOut[3];            /* 20: the demultiplexer has a video, an audio and a user output, the others one */
    int readTot;              /* 32: the bytes the module has read from its input; -1 when unknown */
    char pad36[32];
} SfdTrnSlot;

/* The run-time statistics of a server step (SFTMR): the total, shortest and longest times and the count. */
typedef struct SfdTsum {
    long long sum;
    long long min;
    long long max;
    int count;
    int pad28;
} SfdTsum;

/* The run times of a handle (SFD_GetTmrInf): [0] all pictures, [1] to [4] a picture's decoding by its type (M2V_PICTYPE_*), and the
 * handle's server step. */
#define SFD_TMR_SERVER 5
typedef struct SfdTmrInf {
    SfdTsum tsum[SFD_TMR_SERVER + 1];
} SfdTmrInf;

/* The library's V-sync count (sftim.c). */
typedef struct SfdTimLib {
    int vcount;               /* 0 */
    int rsv;                  /* 4: cleared by SFTIM_Init; never read */
    int vrate;                /* 8: V-syncs per 1000 seconds */
} SfdTimLib;

/* What a handle's reset keeps for its new handle: whether one runs, and the ADX handle its audio module put by. */
typedef struct SfdResetInf {
    int active;
    struct AdxtObj *adxt;
} SfdResetInf;

/* The library's global state: the default conditions of a new handle, the library-wide error
 * block, the other files' library blocks and the handle table. */
typedef struct SfdLibInf {
    int cond[SFD_COND_NUM];   /* 0 */
    SfdInitPrm prm;           /* 400 */
    int sysStat;              /* 408 */
    SfdErrInf err;            /* 412 */
    SfdTimLib tim;            /* 432 */
    int buf;                  /* 444: SFBUF_Init's; sfdbuf.c keeps nothing in it */
    SfdTrnModules trn;        /* 448 */
    SfdResetInf reset;        /* 508 */
    struct SfdPly *hn[SFD_NHN];     /* 516 */
} SfdLibInf;

extern SfdLibInf SFLIB_libwork;

/* SFADXT: the ADX audio stream */
int SFADXT_IsHeader(unsigned char *header, int length, int *headerSize);
void SFD_SetAdxtPara(struct SfdAdxCfg *cfg);


/* the user streams of the audio information */
int SFD_SetUsrSj(void *sfd, int index, struct SjObj *sj, SfdUochFn begin);

/* analysis of a stream head for the creation parameters */
void SFD_AnalyCreInf(unsigned char *buf, int size, SfdAnaInf *inf);

/* SFBUF: the stream buffers */
void SFBUF_Init(void *work);
void SFBUF_Finish(void *work);
int SFBUF_InitHn(void *sfd, SfdBufEnt *ents, SfdCrePrm *prm);
void SFBUF_DestroySj(void *sfd);
int SFBUF_SetSupplySj(void *sfd, struct SfdSupplyPrm *prm);
void SFBUF_SetUoch(void *sfd, int index, int slot, struct SfdUoch *uoch);
void SFBUF_GetUoch(void *sfd, int index, int slot, struct SfdUoch *uoch);
int SFBUF_RingGetWrite(void *sfd, int index, struct SfdBufStat *stat);
int SFBUF_RingGetRead(void *sfd, int index, struct SfdBufStat *stat);
int SFBUF_RingAddWrite(void *sfd, int index, int len, int tail);
int SFBUF_RingAddRead(void *sfd, int index, int len);
void SFBUF_RingGetDlm(void *sfd, int index, char **pos, char **end);
void SFBUF_RingSetDlm(void *sfd, int index, char *pos, char *end);
int SFBUF_GetRingBufSiz(void *sfd, int index);
int SFBUF_GetRTot(void *sfd, int index);
int SFBUF_GetWTot(void *sfd, int index);
int SFBUF_RingGetSj(void *sfd, int index, struct SjObj **out);
void SFBUF_AddRtotSj(void *sfd, int index, int len);
int SFBUF_VfrmGetRead(void *sfd, int index, struct SfdFrameInfo **frm);
int SFBUF_VfrmAddRead(void *sfd, int index, struct SfdFrameInfo *frm);
void SFBUF_SetPrepFlg(void *sfd, int index, int value);
int SFBUF_GetPrepFlg(void *sfd, int index);
void SFBUF_SetTermFlg(void *sfd, int index, int value);
int SFBUF_GetTermFlg(void *sfd, int index);
int SFBUF_RingGetDataSiz(void *sfd, int index);
void sfbuf_GetSjPos(struct SjObj *sj, int *first, int *second);
long sfbuf_MergeTotal(long total, unsigned int low);

/* conditions and status */
int SFD_GetSvrStat(void);
int SFD_GetHnStat(void *sfd);
int SFD_SetCond(void *sfd, int index, int value);
void SFSET_SetCond(void *sfd, int index, int value);
int SFD_GetCond(void *sfd, int index, int *out);
int SFSET_GetCond(void *sfd, int index);
int SFD_GetMvInf(void *sfd, SfdMvInf *out);
int SFD_GetPlyInf(void *sfd, SfdPlyInf *out);
int SFD_GetTrHn(void *sfd, int index, int *out);

/* SFHDS: the stream header */
void SFHDS_InitFhd(SfdHdrInf *hdr);
void SFHDS_FinishFhd(SfdHdrInf *hdr);
int SFHDS_GetMuxVerNum(void *sfd);
int SFHDS_GetColType(void *sfd);
void SFHDS_Init(void);
void SFHDS_Finish(void);
int SFHDS_SetHdr(struct SfdPly *hn, int stm, unsigned char *p, int size, int *set);
int SFHDS_IsSfdHeader(unsigned char *p, int size);
void SFHDS_ReprocessHdr(struct SfdPly *hn);
void SFHDS_ProcessHdr(SfdHdrInf *hdr);

/* the library, errors and locks */
int SFD_IsVersionCompatible(void *work, int size);
int SFD_Init(struct SfdInitPrm *prm);
int SFD_Finish(void);
void SFLIB_InitErrInf(SfdErrInf *err);
int SFD_SetErrFn(void *sfd, SfdErrFn func, void *obj);
int SFLIB_SetErr(void *sfd, int code);
int SFLIB_CheckHn(void *sfd);
void SFLIB_LockCs(void *guard);
void SFLIB_UnlockCs(void *guard);

/* playback */
int SFD_GetPaStat(void *sfd);
int SFD_Pause(void *sfd, int sw);
int SFD_Standby(void *sfd);
int SFD_SetSpeed(void *sfd, int value);
int SFD_SetAudioCh(void *sfd, int value);
int SFD_SetVideoCh(void *sfd, int value);
void SFPLY_Init(void);
void SFD_VbIn(void);
int SFD_IsHnSvrWait(void *sfd);
int SFD_IsSvrWait(void);
int SFD_ExecOne(void *sfd);
int SFPLY_DecideSvrStat(void);
void SFPLY_AddSkipPic(void *sfd, int delta, int ptype);
void SFPLY_AddDecPic(struct SfdPly *hn, int delta, int ptype);
int SFD_Destroy(void *sfd);
int SFD_Start(void *sfd);
int SFD_Stop(void *sfd);
int SFPLY_Stop(void *sfd);
int SFPLY_GetResetFlg(void);
int SFD_GetWritePtr(void *sfd, struct SfdBufStat *inf);
int SFD_AddWritePtr(void *sfd, int len, int tail);
int SFD_TermSupply(void *sfd);
int SFD_GetFrm(void *sfd, struct SfdFrameInfo **out);
int SFD_RelFrm(void *sfd, struct SfdFrameInfo *frm);
int SFD_SetSupplySj(void *sfd, struct SfdSupplyPrm *prm);

/* SFSEE: seeking and the stream record */
void SFSEE_InitHn(struct SfdRecSlot *slot);
int SFD_EntrySeek(void *sfd, struct SfdRec *rec);
void SFSEE_FixAvPlay(void *sfd, int id3512, int id3516);
void SFSEE_ExecServer(void *sfd);
int SFD_SetFileSize(void *sfd, int value);
int SFD_SetTotTime(void *sfd, int divisor, int scale);
int SFD_SetByteRate(void *sfd, int value);
void SFD_SetSeekPos(void *sfd, int offset);

/* the time-stamp rings */
int SFPTS_WritePtsQue(void *sfd, int index, struct SfdItem *item, int *full);
int SFPTS_ReadPtsQue(struct SfdPly *hn, int index, unsigned int pos, struct SfdItem *out);
int SFPTS_IsPtsQueFull(void *sfd, int index);

/* SFCON: concatenated playback */
int SFD_SetConcatPlay(void *sfd);
int SFCON_IsEndcodeSkip(void *sfd);
int SFCON_IsSystemEndcodeSkip(void *sfd);
int SFCON_IsVideoEndcodeSkip(void *sfd);
void SFCON_UpdateConcatTime(void *sfd, int time);
int SFCON_WriteTotSmplQue(void *sfd, int nsmpl, int sfreq);
int SFCON_ReadTotSmplQue(struct SfdPly *hn, int *nsmpl, int *sfreq);

/* SFTRN: the stream modules */
int SFTRN_Init(struct SfdTrnModules *dst, const struct SfdTrnModules *src);
int SFTRN_Finish(struct SfdTrnModules *modules);
void SFTRN_InitHn(void *sfd, SfdTrnSlot *s, SfdCrePrm *prm, int arg);
int SFTRN_CallTrSetup(void *sfd, int entry);
void SFTRN_SetPrepFlg(void *sfd, int index, int value);
int SFTRN_GetPrepFlg(void *sfd, int index);
void SFTRN_SetTermFlg(void *sfd, int index, int value);
int SFTRN_GetTermFlg(void *sfd, int index);
int SFTRN_CallTrtTrif(void *sfd, int index, int entry, int a, int b);
int SFTRN_IsSetup(void *sfd, int index);

/* the pass-through wrappers between the SFD files */
void SFPTS_InitPtsQue(void *ring);
int SFD_SetVideoPts(void *sfd, void *data, int size);
void SFTMR_InitTsum(SfdTsum *tsum);
void SFTMR_AddTsum(SfdTsum *tsum, long time);
int SFMPV_SaveCond(void *sfd, int *values, unsigned int size);
void SFMPV_RestoreCond(void *sfd, int *values, int count);
int SFPL2_Standby(void *sfd);
void SFMPVP_SearchPsc(void *sfd, unsigned char *data, int size);
void SFMPVP_Destroy(void *sfd);
int SFTIM_GetAudioStartSample(SfdTim *tim, int sfreq);
void SFTIM_Pause(void *sfd, unsigned int mode);
void *SFD_Create(struct SfdCrePrm *prm, int arg);
extern const int SFTIM_prate[];

/* SFTST: the time-stamp statistics */
void SFTST_Create(SfdTst *p);
void SFTST_SetTstFlg(SfdTst *tst, int value);
void SFTST_SetTolerance(SfdTst *tst, SfdRatio *ratio);
void SFTST_SetExcessErr(SfdTst *tst, SfdRatio *ratio);
void SFTST_SetAdjStart(SfdTst *tst, SfdRatio *ratio);
void SFTST_SetAdjPoff(SfdTst *tst, SfdRatio *ratio);
void SFTST_SetMovaveRange(SfdTst *tst, int count);
void SFTST_Pause(SfdTst *tst, unsigned int pastat);
void SFTST_SetAdjFlg(SfdTst *tst, int adjflg);
void SFTST_GoNextFrame(SfdTst *tst, SfdRatio *ratio);
void SFTST_Calc(SfdTst *tst, SfdRatio *mt, SfdRatio *hlp, SfdRatio *out);

/* SFAOAP: the audio output */
void SFD_SetOutPan(void *sfd, int ch, int pan);
int SFD_GetOutPan(void *sfd, int ch);
void SFD_SetOutVol(void *sfd, int vol);
int SFD_GetOutVol(void *sfd);
void SFAOAP_SetSpeed(void *sfd, int speed);

/* SFMPS: the system stream */
int SFD_SetElementOutSj(void *sfd, int id, struct SjObj *sj, int (*cb)(void *obj, int id), void *cbObj);
int SFD_GetVideoCh(void *sfd);
int SFD_GetAudioCh(void *sfd);
int SFMPS_GetConcatCnt(void *sfd);

/* SFMPV: the video stream */
void SFD_SetMpvParaTbl(struct SfdMpvPara *para, int *rfb, int *ta);
void SFD_CalcYccPlane(char *buf, int width, int height, struct SfdPlanes *planes);
void SFD_SetMpvCond(void *sfd, int no, int value);
int SFD_GetNumFrm(void *sfd, int *out);
void SFD_SetPicUsrBuf(void *sfd, char *buf, int num, int size);
void SFD_GetNextPicUsr(void *sfd, char **data, int *size);
int SFD_GetNumRemainFrm(void *sfd);
int SFD_IsNextFrmReady(void *sfd);

/* SFMPVP: the PS2 MPEG decoder */
void SFD_SetSceMpeg(int enable);
int SFMPVP_IsSceMpegUsed(void *sfd);
void SFMPVP_Init(void);
char *SFD_GetSceErrMessage(void *sfd);
int SFMPVP_Put(void *sfd, char *src, int len);
int SFMPVP_Unput(void *sfd, int count);
void SFMPVP_Flush(void *sfd, int endcode);
int SFMPVP_GetFrameCount(void *sfd);
int SFMPVP_IsPscEnough(void *sfd);
void SFMPVP_Create(void *sfd);
int SFMPVP_DecodeFrmSj(struct MpvHn *dec, struct SjObj *sj, struct SfdFrmPara *frm, struct SfdPly *hn);

/* SFTIM: playback time */
void SFTIM_Init(SfdTimLib *lib, int vrate);
void SFTIM_Finish(SfdTimLib *lib);
void SFTIM_InitHn(void *sfd, SfdTim *tim);
void SFTIM_InitTtu(SfdTimeRec *rec, int time);
void SFTIM_UpdateItime(SfdTim *tim, int now);
int SFTIM_GetNextItime(SfdTim *tim, int now);
void SFTIM_VbIn(void);
int SFTIM_IsStagnant(void *sfd);
int SFTIM_GetVideoStartSample(SfdTim *tim, int sfreq, int *decoded);
void SFTIM_SetStartTime(SfdTim *tim, int smpl, int sfreq);
int SFD_GetTime(void *sfd, int *time, int *unit);
int SFTIM_GetTimeSub(void *sfd, int *time, int *unit);
int SFTIM_GetTime(void *sfd, int *time, int *unit);
int SFTIM_ChkRegularTime(void *sfd, int *time, int *unit);
int SFD_CmpTime(int num0, int den0, int num1, int den1);
int SFD_SetExtClockFn(void *sfd, SfdExtClockFn get, int wrap, int ctx);
int SFD_SetUsrIsSkipFn(void *sfd, SfdIsSkipFn fn);
int SFD_SetUsrTimeFn(void *sfd, SfdTimeFn fn);
int SFD_UpdateTime(void *sfd);
void SFTIM_SetTimeFn(void *sfd, SfdTimeFn fn, int index);
void SFTIM_Tc2Time(SfdTimeCode *tc, int *time, int *unit);
void SFTIM_GetTimeOneFrmVideo(void *sfd, int *time, int *unit);
int SFD_GetFps(void *sfd, int *rate);
int SFTIM_IsGetFrmTime(void *sfd, struct SfdFrameInfo *frm);
int SFTIM_IsGetFrmTimeTunit(void *sfd, int time, int unit);
int SFTIM_IsVideoTerm(void *sfd);
void SFTIM_SetSpeed(void *sfd, int speed);
int SFTIM_GetSpeed(void *sfd);

#endif
