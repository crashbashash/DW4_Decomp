#ifndef DW4_IGADX_H
#define DW4_IGADX_H
#include "dw4/core/igSmartPointer.h"

struct igMetaObject;
namespace Gap {
class igAdxAfsFileList;
}

extern "C" {

extern unsigned char g_adxIopReady;
extern int g_adxMediaMode;
extern int g_adxPartitionCount;
extern char g_adxUseFileInfoCache;
extern igSmartPointer<Gap::igAdxAfsFileList> g_adxAfsFileList;


}

#endif
