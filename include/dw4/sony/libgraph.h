/* libgraph.h - Sony libgraph: the GS reset and the vblank-synchronised field query (Sony libgraph.h). */
#ifndef DW4_SONY_LIBGRAPH_H
#define DW4_SONY_LIBGRAPH_H

/* the display mode sceGsResetGraph set, and whether a vblank callback is installed */
typedef struct {
    short inter;
    short omode;
    short ffmode;
    unsigned short version;
    int vsync_set;
    int vsync_id;
} GsGParam;

/* sceGsResetGraph's inter, omode and ffmode */
#define SCE_GS_NOINTERLACE 0
#define SCE_GS_INTERLACE 1
#define SCE_GS_NTSC 0x02
#define SCE_GS_PAL 0x03
#define SCE_GS_VESA1A 0x1A
#define SCE_GS_VESA1B 0x1B
#define SCE_GS_VESA1C 0x1C
#define SCE_GS_VESA2A 0x2A
#define SCE_GS_VESA3C 0x3C
#define SCE_GS_DTV_576P 0x53
#define SCE_GS_FIELD 0
#define SCE_GS_FRAME 1

#ifdef __cplusplus
extern "C" {
#endif

void sceGsResetGraph(short mode, short inter, short omode, short ffmode);
GsGParam *sceGsGetGParam(void);
void sceGsResetPath(void);
int sceGsSyncV(int mode);

#ifdef __cplusplus
}
#endif

#endif
