#ifndef DW4_IGADX_H
#define DW4_IGADX_H
#include "dw4/core/igSmartPointer.h"

/* ADXF_GetStat: the read has finished, or failed. */
enum { ADXF_STAT_READEND = 3, ADXF_STAT_ERROR = 4 };

struct igMetaObject;
namespace Gap {
class igAdxAfsFileList;
}

extern "C" {

extern unsigned char g_adxIopReady;
extern int g_adxMediaMode;
extern int g_adxPartitionCount;
extern unsigned char g_adxUseFileInfoCache;
extern igSmartPointer<Gap::igAdxAfsFileList> g_adxAfsFileList;


}

#endif
