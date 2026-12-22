/* defhandler.c - the callbacks a stream starts with for sceMpegCbStopDMA and sceMpegCbRestartDMA (libmpeg.a
 * defhandler.o). */
#include "dw4/sony/libmpeg.h"

int _sceMpegDefaultStopDMA(sceMpeg *mp, sceMpegCbData *cbdata, void *anyData) {
    sceIpuStopDMA(&mp->sys->ipu_dma_env);
    return 1;
}

int _sceMpegDefaultRestartDMA(sceMpeg *mp, sceMpegCbData *cbdata, void *anyData) {
    sceIpuRestartDMA(&mp->sys->ipu_dma_env);
    return 1;
}
