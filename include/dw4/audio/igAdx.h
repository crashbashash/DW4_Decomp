#ifndef DW4_AUDIO_IGADX_H
#define DW4_AUDIO_IGADX_H

#include "dw4/core/igSmartPointer.h"
#include "dw4/core/igObject.h"
#include "dw4/core/igObjectMacros.h"

namespace Gap {
/* The start and stop of CRI's sound library, and the AFS archives it reads. 8 bytes. */
class igAdx : public igObject {
public:
    IG_OBJECT_DEFINE(igAdx)
    virtual void userAllocateFields(bool allocatePersistentFields);
    virtual void userResetFields(bool resetPersistent);
    virtual void userInstantiate(bool fromPersistentObject);
    virtual void userDeallocateFields();
    virtual void userRelease();
    static void userArkRegister();
    static void userArkUnregister();
    static void createScratchString();
private:
    static bool setupIop();
public:
    static bool setupOptional();
    static void errorCallback(void *obj, char *msg);
    static bool initialize(int optional);
    static void shutdown();
    static void setModulePath(const char *path);
    static void setHostRootPath(const char *path);
    static void execVsync();
    static void execServer(int count);
    static void setPartitionCount(int count);
    static void addPartitionName(int partition, const char *name);
    static int loadPartition(int partition, const char *path, int directory, int fileCount);
    static int findAfsFile(const char *name);
    static void setInsideFiles(igAdxAfsFileList *files);
};
}

/* The disc igAdx::setupIop makes the drive ready for: g_adxMediaMode. */
enum { kAdxNoDisc = 0, kAdxCd = 1, kAdxDvd = 2 };

namespace Gap {
class igAdxAfsFileList;
}

extern "C" {

extern bool g_adxIopReady;
extern int g_adxMediaMode; /* kAdxNoDisc, kAdxCd or kAdxDvd */
extern int g_adxPartitionCount;
extern bool g_adxUseFileInfoCache;
extern igSmartPointer<igAdxAfsFileList> g_adxAfsFileList;

}

#endif
