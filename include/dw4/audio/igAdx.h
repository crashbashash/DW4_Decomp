#ifndef DW4_IGADX_H
#define DW4_IGADX_H
#include "dw4/core/igSmartPointer.h"

/* ADXF_GetStat: the read has finished, or failed. */
enum { ADXF_STAT_READEND = 3, ADXF_STAT_ERROR = 4 };

namespace Gap {
class igAdxAfsFileList;
}

extern "C" {

extern bool g_adxIopReady;
extern int g_adxMediaMode;
extern int g_adxPartitionCount;
extern bool g_adxUseFileInfoCache;
extern igSmartPointer<igAdxAfsFileList> g_adxAfsFileList;

}

#endif
