/* CRI SFD's video driver (sfmpv.c, sfmpvps2.c): the decoded frames, the decoder's work and the frame information handed out. */
#ifndef DW4_CRI_SFMPV_H
#define DW4_CRI_SFMPV_H

#include "dw4/cri/m2v.h"
#include "dw4/cri/sfd.h"
#include "dw4/sony/libmpeg.h"
#include "dw4/sony/libipu.h"

/* The planes of a YCC 4:2:0 frame. */
typedef struct SfdPlanes {
    char *cb;
    char *cr;
    char *y;
    short cwidth;            /* the bytes of a line */
    short ywidth;
} SfdPlanes;

/* what one picture decode writes and predicts from */
typedef struct SfdFrmPara {
    SfdPlanes ref[2];        /* the forward and the backward reference picture */
    char *dst;
    M2vPicAtr *pic;
    int errcnt;              /* data errors in the picture (the frame's errcnt) */
    int rcvcnt;              /* errors recovered from */
} SfdFrmPara;

/* The user data of a sequence header. */
typedef struct SfdUserData {
    char data[512];
    int size;
} SfdUserData;

/* The video stream's analysis in the seek record: whether it is done, the byte rate as a count per unit, the time of the first
 * picture and the first sequence header (sfmpv_SetMpvHd), decoded again after a seek. */
typedef struct SfdRecVideo {
    int valid;
    int byteRate;            /* 0 with a variable bit rate */
    int unit;
    SfdTimeRec stamp;
    SfdUserData shc;
} SfdRecVideo;

/* The states of a decoded frame, SfdMpvFrm.stat. */
enum {
    SFMPV_FRM_FREE = 0,
    SFMPV_FRM_ALLOC = 1,     /* being decoded */
    SFMPV_FRM_STBY = 2,      /* waiting to be displayed */
    SFMPV_FRM_DRAWN = 3,     /* displayed, still a reference picture */
    SFMPV_FRM_REF = 4        /* waiting to be displayed and a reference picture */
};

#define SFMPV_NFRM 16

/* A decoded frame of the video driver: its state, its locks, its buffer, its display time and the counts handed out with it
 * (MwsfdFrmObj's errcnt, rcvcnt, concat_cnt, time_per_file and time), its picture user data and attributes, and its PTS. */
typedef struct SfdMpvFrm {
    int stat;                /* 0: SFMPV_FRM_* */
    int lock;                /* 4: SFD_LockFrm calls */
    void *buf;               /* 8: the frame's picture buffer */
    SfdTimeRec ttu;          /* 12: its time from the stream's first picture */
    int ftime;               /* 56: the display time the frame is synchronised on */
    int tunit;               /* 60 */
    int errcnt;              /* 64 */
    int rcvcnt;              /* 68 */
    int concat_cnt;          /* 72 */
    int time_per_file;       /* 76 */
    int cat_time;            /* 80: the time with the files played before it */
    SjChunk *picusr;         /* 84 */
    M2vPicAtr picatr;        /* 88 */
    long long pts;           /* 216 */
    int frmcnt;              /* 224: SFMPVP_GetFrameCount when it was decoded */
    int pad228;
} SfdMpvFrm;

/* The picture user data buffers: a caller's buffer cut into `num` pieces. */
enum {
    SFMPV_PICUSR_CUR = 0,    /* the picture being decoded */
    SFMPV_PICUSR_REF = 1,    /* the last reference picture, shown after the B pictures decoded behind it */
    SFMPV_PICUSR_FRM = 2,    /* and one for each frame from here on */
    SFMPV_PICUSR_NUM = SFMPV_PICUSR_FRM + SFMPV_NFRM
};
typedef struct SfdPicUsrPool {
    char *buf;
    int num;
    int size;                /* of one piece */
    SjChunk ck[SFMPV_PICUSR_NUM];
} SfdPicUsrPool;

/* The video decoder's parameters (SFD_SetMpvPara, SFD_SetMpvParaTbl): the reference frame size and area, the largest picture,
 * the frame buffer size, count and area. The areas are aligned to 64 bytes when set. */
typedef struct SfdMpvPara {
    int rfb_width;
    int rfb_height;
    int max_width;
    int max_height;
    char *rfb_adr;
    int frm_width;
    int frm_height;
    int nfrm;
    char *ta_adr;            /* the frame buffers, one behind the other; 0 with SFD_SetMpvParaTbl */
} SfdMpvPara;

/* The addresses of the two reference frame buffers. Sony's decoder uses the first as its work and the second for the IPU's
 * input ring instead (SFMPVP_Create). */
typedef struct SfdMpvRfbTbl {
    int adr[2];
} SfdMpvRfbTbl;

/* The addresses of the frame buffers. */
typedef struct SfdMpvTaTbl {
    int adr[SFMPV_NFRM];
} SfdMpvTaTbl;

/* One time stamp of the IPU input ring (Sony's TimeStamp): cleared by viBufReset, read nowhere in SFD. */
typedef struct SfdViBufTs {
    long long pts;       /* 0: TS_NONE (-1) when empty */
    long long dts;       /* 8 */
    int pos;             /* 16 */
    int len;             /* 20 */
} SfdViBufTs;

/* One DMA tag quadword of the IPU input chain. */
typedef struct SfdDmaTag {
    long long tag;
    long long pad;
} SfdDmaTag;

/* The two work areas of the PS2 decoder (SfdMpvPara): Sony's sceMpeg, and the ring in front of the IPU with 256 sectors, a DMA tag
 * for each (and one more for the jump back) and the time stamps, each part aligned to 64 bytes. */
#define SFMPVP_MPEG_WORK(width, height) ((width) * (height) * 9 / 2 + 10304)
#define SFMPVP_VIBUF_NSCT 256
#define SFMPVP_VIBUF_NTS 512
#define SFMPVP_VIBUF_WORK 0x840D0

#define VIBUF_SCT_SIZE 2048

/* The IPU input ring, Sony's ViBuf (vibuf.c of the ezmpegplay sample, kept in sfmpvps2.c): a DMA chain with one tag for each
 * 2 KB sector. The sectors from dmaStart on are queued for DMA; the bytes behind them are put but not yet queued. */
typedef struct SfdViBuf {
    void *data;
    SfdDmaTag *tag;          /* uncached */
    int n;                   /* sectors */
    int dmaStart;            /* the first sector queued */
    int dmaN;                /* sectors queued */
    int readBytes;           /* bytes put behind them */
    int buffSize;
    sceIpuDmaEnv env;        /* 28: the DMA and IPU registers while stopped */
    int sema;                /* 64 */
    int isActive;            /* 68: DMA may be restarted */
    long long totalBytes;    /* 72 */
    SfdViBufTs *ts;
    int n_ts;
    int count_ts;            /* 88: time stamps held */
    int wt_ts;               /* 92: the next one written */
} SfdViBuf;

/* The decoder on Sony's libmpeg and the IPU (sfmpvps2.c), inside the video work. */
typedef struct SfdIpuCtl {
    int enabled;
    int pscNext;             /* 4: picture start codes found by the put before the last */
    int pscFound;            /* 8: found by the last put */
    int pscCount;            /* 12: picture start codes waiting in the ring */
    char tail0;              /* 16: the last three bytes put, for a start code across two puts */
    char tail1;
    char tail2;
    char pad19;
    int endRequest;          /* 20: a picture is being decoded: when the ring runs dry it is to end */
    int endSent;             /* 24: the end codes for that are in the ring */
    int flushed;             /* 28: SFMPVP_Flush was called: no more input */
    int endcode;             /* 32: and the stream ended with an end code */
    int pad36;
    sceMpeg mpeg;            /* 40 */
    SfdViBuf vibuf;          /* 112 */
    sceMpegCbDataError error; /* 208: the last error the decoder reported */
} SfdIpuCtl;


/* What PTS a picture without one gets: the temporal reference of the picture that carried the last PTS, the frames of the groups
 * since, the furthest picture seen in this group, and that PTS queue entry. */
typedef struct SfdPtsComp {
    int tmpref;
    int ofst;
    int max;
    int pad12;
    SfdItem ptsent;
} SfdPtsComp;

/* How far the pictures that can be decoded have come after a group whose references are missing, SfdMpv.picstat. */
enum {
    SFMPV_PICSTAT_WAIT_I = 2,    /* P and B pictures are skipped until an I picture has come */
    SFMPV_PICSTAT_WAIT_REF = 3,  /* B pictures are, until a second reference picture has */
    SFMPV_PICSTAT_ALL = 5
};

/* The video driver's work (handle +9120). */
typedef struct SfdMpv {
    struct MpvHn *dec;       /* the MPV decoder; it reads the headers, Sony's library decodes */
    SfdMpvPara para;
    SfdMpvRfbTbl rfb;
    SfdMpvTaTbl ta;
    SfdMpvFrm *curfrm;       /* the frame last handed out */
    unsigned int picstat;    /* 116: SFMPV_PICSTAT_* */
    int dlmmask;             /* 120: the start codes the decoder accepts */
    int termflg;             /* 124: nothing more will be decoded */
    int gopstat;             /* 128: SFMPVF_SetGopStat */
    int nskip;               /* 132: frames skipped in a row */
    int nconcat;             /* 136: files concatenated */
    M2vPicAtr picatr;        /* 140: of the picture being decoded */
    int last_ngop;           /* 268: the GOP count of the last picture */
    int newgop;              /* 272: the picture starts a new GOP */
    int vbvsiz;              /* 276: bytes the video ring must hold before playback */
    SfdPtsComp ptscomp;      /* 280 */
    int refidx_fwd;          /* 312: which of the two planes holds the forward and the backward reference picture */
    int refidx_bwd;          /* 316 */
    SfdPlanes planes[2];
    SfdMpvFrm *ref_fwd;      /* 352: the reference pictures: the one before the last, and the last */
    SfdMpvFrm *ref_bwd;
    SfdMpvFrm *pendfrm;      /* 360: the frame whose second field is still to come */
    int skipret;             /* 364: whether the first field was skipped, which decides for the second */
    int dlmwait;             /* 368: a header was read, its picture not yet */
    int tmpref_adj;          /* 372: a picture arrived out of temporal order */
    int nfrm;                /* 376 */
    int pad380;
    SfdMpvFrm frm[SFMPV_NFRM];
    SfdPicUsrPool picusr;
    int pad4252;
    long long pts;           /* 4256: the PTS of the picture being decoded */
    SfdIpuCtl ipu;
} SfdMpv;

/* The MPEG picture type of a frame handed out (MWSFD converts it with mwl_convPtypeFromSFD). */
typedef enum SfdPicType {
    SFD_PICTYPE_I = 1,
    SFD_PICTYPE_P = 2,
    SFD_PICTYPE_B = 3
} SfdPicType;

/* The siting of the chroma samples against the luma, horizontally and vertically: the M2V decoder
 * reports 0 horizontally and 1 vertically (MPEG-2 4:2:0), the MPEG-1 decoder 1 and 1. An enum of
 * its own in CRI's header. */
typedef enum SfdChromaPos {
    SFD_CHROMAPOS_COSITED = 0,
    SFD_CHROMAPOS_CENTRE = 1
} SfdChromaPos;

typedef struct SfdFrameDetail {
    int strmType;                       /* 72: MPV_STRM_*, by the chroma siting */
    char pad76[4];
    long long pts;                      /* 80 */
    int picture_structure;              /* 88 */
    int chroma_format;                  /* 92 */
    int bit_rate;                       /* 96 */
    int vbv_buffer_size;                /* 100 */
    unsigned short display_horizontal_size; /* 104 */
    unsigned short display_vertical_size;   /* 106 */
    signed char progressive_frame;      /* 108 */
    signed char top_field_first;        /* 109 */
    signed char repeat_first_field;     /* 110 */
    unsigned char aspect_ratio_information; /* 111 */
    unsigned char constrained_parameters_flag; /* 112 */
    unsigned char frame_rate_extension_n; /* 113 */
    unsigned char frame_rate_extension_d; /* 114 */
    unsigned char profile_and_level_indication; /* 115 */
    unsigned char progressive_sequence; /* 116 */
    unsigned char low_delay;            /* 117 */
    unsigned char video_format;         /* 118 */
    unsigned char colour_description;   /* 119 */
    unsigned char colour_primaries;     /* 120 */
    unsigned char transfer_characteristics; /* 121 */
    unsigned char matrix_coefficients;  /* 122 */
    char pad123[5];
} SfdFrameDetail;

/* The frame information handed to the application. Its fields are enums, pointers and a union as
 * in CRI's header: the details from 72 on are also the seven words MWSFD hands on unchanged, and
 * a store through the union conflicts with every load. The counts at 36..52 become MwsfdFrmObj's
 * errcnt, rcvcnt, concat_cnt, time_per_file and time. */
typedef struct SfdFrameInfo {
    int width;               /* 0 */
    int height;              /* 4 */
    int x_mb;                /* 8 */
    int y_mb;                /* 12 */
    SfdPicType picType;      /* 16 */
    int time;                /* 20: the frame's time */
    int unit;                /* 24 */
    SfdBufFmt bufFmt;        /* 28 */
    void *buf;               /* 32 */
    int errcnt;              /* 36 */
    int rcvcnt;              /* 40 */
    int concat_cnt;          /* 44 */
    int time_per_file;       /* 48 */
    int cat_time;            /* 52 */
    SjChunk *picUsr;        /* 56 */
    SfdChromaPos chromaPosH; /* 60 */
    int chromaPosV;          /* 64 */
    char pad68[4];
    union {
        SfdFrameDetail detail;
        long long words[7];
    } tail;                  /* 72 */
} SfdFrameInfo;

/* What is handed out for the decoded frame of the same number, and whether it is. */
typedef struct SfdVfrm {
    int used;                /* 0 */
    int f4;
    SfdFrameInfo inf;        /* 8 */
} SfdVfrm;

#endif
