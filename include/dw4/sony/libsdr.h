/* libsdr.h - Sony libsdr: the remote calls into sdrdrv on the IOP, and what the library's two files
 * share: the IOP interrupt callbacks sceSdSetTransIntrHandler and sceSdSetSpu2IntrHandler install, with
 * their arguments and the caller's $gp; sdr_cb.c holds them for its callback thread. */
#ifndef DW4_SONY_LIBSDR_H
#define DW4_SONY_LIBSDR_H

#ifdef __cplusplus
extern "C" {
#endif

extern void *_sce_sdr_transIntr0Hdr, *_sce_sdr_transIntr1Hdr, *_sce_sdr_spu2IntrHdr;
extern void *_sce_sdr_transIntr0Arg, *_sce_sdr_transIntr1Arg, *_sce_sdr_spu2IntrArg;
extern void *_sce_sdr_transIntr0Gp, *_sce_sdr_transIntr1Gp, *_sce_sdr_spu2IntrGp;

/* sceSdRemote's functions the game asks for, and the registers rSdSetParam writes: a core's master volumes. */
#define rSdInit 0x8000
#define rSdSetParam 0x8010
#define SD_CORE_0 0
#define SD_CORE_1 1
#define SD_P_MVOLL 0x980
#define SD_P_MVOLR 0xA80

int sceSdRemoteInit(void);
int sceSdRemote(int block, ...);

#ifdef __cplusplus
}
#endif

#endif
