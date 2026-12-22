#include "dw4/core/igSmartPointer.h"
#include "dw4/core/igobject_release.h"
#include "dw4/cri/adx_ps2.h"
#include "dw4/audio/igAdx.h"
#include "dw4/audio/igAdxFile.h"
#pragma push
#pragma readonly_strings on
#include "dw4/core/igObject.h"
#include "dw4/core/igMemory.h"
extern "C" {
#include "dw4/cri/cri_adxt.h"
}
#include "dw4/core/igStringObj.h"
#include "dw4/sony/libkernl.h"
#include "dw4/cri/cri_sndf.h"
#include "dw4/cri/cri_mwsfd.h"
#include "dw4/support/eekernel.h"
#include "dw4/core/igMetaObject.h"
#include <string.h>
extern "C" {
#include "dw4/sony/sif.h"
#include "dw4/sony/sifdev.h"
#include "dw4/sony/libcdvd_calls.h"
#include "dw4/sony/libsdr.h"
}
#include <stdio.h>
#include "dw4/core/igDataLists.h"
#include "dw4/core/StringPool.h"
#include "dw4/core/igStringRef.h"
/* The CRI file-system parameters igAdx_SetupIop hands ADXPS2: the host root and the two file-info caches. */
extern "C" {
AdxHstFsPrm g_adxHostFsParams;
AdxFcachePrm g_adxHostFileCache;
AdxFcachePrm g_adxDvdFileCache;
int g_adxVblankHandlerId;
int g_adxMediaMode;
char g_adxModulePath[256];
char g_adxHostRootPath[256];
char g_adxUseFileInfoCache;
unsigned char g_adxIopReady;
char g_adxUnusedFlag;
}
#include "dw4/core/igPsx2File.h"
struct WaitResult { int code; };
class AdxThread {
public:
    virtual void d0(); virtual void d1(); virtual void d2(); virtual void d3(); virtual void d4(); virtual void d5();
    virtual void d6(); virtual void d7(); virtual void d8(); virtual void d9(); virtual void d10(); virtual void d11();
    virtual void d12(); virtual void d13(); virtual void d14(); virtual void d15(); virtual void d16(); virtual void d17();
    virtual void d18(); virtual void d19(); virtual void d20(); virtual void d21(); virtual void d22();
    virtual WaitResult sleep(int microseconds);
};
#include "dw4/core/igThread.h"
#include "dw4/support/emptyString.h"
#include "dw4/core/igNamedObject.h"
#include "dw4/cri/cri_adxf.h"
#include "dw4/support/list-services.h"
/* The scratch string, the per-partition file names and the AFS files, each released when the program exits. */
extern "C" {
igSmartPointer<igStringObj> g_adxScratchString(0, kRetainReference);
int g_adxPartitionCount;
void **g_adxPartitionBuffers;
igSmartPointer<Gap::Core::igStringRefList> g_adxPartitionNames;
igSmartPointer<Gap::igAdxAfsFileList> g_adxAfsFileList;
}

namespace Gap {

int igAdxAudio::initialize(int maxChannels, int type, int maxStreams, int maxFrequency) {
    if (!_bIsInitialized) {
        int samples, sectors, streamSize;
        _iMaxChannels = maxChannels;
        _iType = type;
        _iMaxStreams = maxStreams;
        _iMaxFrequency = maxFrequency;
        samples = _iMaxFrequency / 1000 * (_iMaxChannels * 25000) / 44;
        sectors = ((_iMaxStreams + 1) * samples + 0x800) / 0x800;
        streamSize = (sectors << 11) + 0x24;
        { int decodeSize = _iMaxChannels * 0x40C0; _iWorkSize = decodeSize + streamSize + 0x40; }
        _pWorkArea = (char *)Memory_AllocateAlignedWithAllocator(_iWorkSize, 16, getMemoryPool());
        if (_pWorkArea == 0) return 0;
        _bIsInitialized = true;
    }
    return 1;
}

struct AdxtObj *igAdxAudio::createHandle(int maxChannels, int type, int maxStreams, int maxFrequency, bool initializeNow) {
    if (!_bIsInitialized) {
        if (initializeNow) {
            initialize(maxChannels, type, maxStreams, maxFrequency);
            _bIsInitialized = true;
        } else {
            return 0;
        }
    }
    if (_adxt == 0) {
        _adxt = ADXT_Create(_iMaxChannels, _pWorkArea, _iWorkSize);
        if (_adxt == 0) {
            return 0;
        }
    }
    return _adxt;
}

int igAdxAudio::startMemory(void *data, int size) {
    if (_adxt == 0) {
        _adxt = createHandle(_iMaxChannels, _iType, _iMaxStreams,
                                               _iMaxFrequency, 0);
        if (_adxt == 0) {
            return 0;
        }
    }
    ADXT_StartMemIdx(_adxt, (AcxHeader *)data, size);
    return 1;
}

bool igAdxAudio::createHandleAndStartFile(const char *name, int maxChannels, int type, int maxStreams, int maxFrequency) {
    int index;
    igAdxAfsFile *file;

    _adxt = createHandle(maxChannels, type, maxStreams, maxFrequency, true);
    index = Gap::igAdx::findAfsFile(name);
    if (index != -1) {
        file = g_adxAfsFileList->get(index);
        ADXT_StartAfs(_adxt, file->_ptNumber, file->_fileNumber);
    } else {
        ADXT_StartFname(_adxt, (char *)name);
    }
    return true;
}

bool igAdxAudio::startFile(const char *name) {
    int index;
    igAdxAfsFile *file;

    if (_adxt != 0) {
        index = Gap::igAdx::findAfsFile(name);
        if (index != -1) {
            file = g_adxAfsFileList->get(index);
            ADXT_StartAfs(_adxt, file->_ptNumber, file->_fileNumber);
        } else {
            ADXT_StartFname(_adxt, (char *)name);
        }
        return true;
    }
    return createHandleAndStartFile(name, _iMaxChannels, _iType,
                                               _iMaxStreams, _iMaxFrequency);
}

void igAdxAudio::stop() {
    AdxtObj *adxt = _adxt;
    if (adxt != 0) {
        ADXT_Stop(adxt);
    }
}

void igAdxAudio::pause(int pause) {
    AdxtObj *adxt = _adxt;
    if (adxt != 0) {
        ADXT_Pause(adxt, pause);
    }
}

int igAdxAudio::getPauseState() {
    AdxtObj *adxt = _adxt;
    if (adxt == 0) {
        return -1;
    }
    return ADXT_GetStatPause(adxt);
}

void igAdxAudio::shutdown() {
    if (_adxt != 0) {
        ADXT_Destroy(_adxt);
    }
    if (_pWorkArea != 0) {
        Memory_FreeBufferWithAllocator(_pWorkArea, getMemoryPool());
    }
}

void igAdxAudio::setOutVolume(int volume) {
    AdxtObj *adxt = _adxt;
    if (adxt != 0) {
        ADXT_SetOutVol(adxt, volume);
    }
}

int igAdxAudio::getOutVolume() {
    AdxtObj *adxt = _adxt;
    if (adxt == 0) {
        return 0;
    }
    return ADXT_GetOutVol(adxt);
}

int igAdxAudio::getStatus() {
    AdxtObj *adxt = _adxt;
    if (adxt == 0) {
        return -1;
    }
    return ADXT_GetStat(adxt);
}

void igAdx::createScratchString() {
    igMemoryPoolView *pool = Memory_GetAllocatorByName("User0");
    g_adxScratchString.release();
    g_adxScratchString.p = (::igStringObj *)igStringObj_Create((int)pool);
}

void igAdx::shutdown() {
    igMemoryPoolView *allocator;

    setPartitionCount(0);
    g_adxAfsFileList.clear();
    g_adxScratchString.clear();
    mwPlyFinishSfdFx();
    SNDF_Finish();
    DisableIntc(2);
    RemoveIntcHandler(2, g_adxVblankHandlerId);
    allocator = Memory_GetAllocatorByName("User0");
    if (g_adxHostFileCache.buf != 0) {
        Memory_FreeBufferWithAllocator((void *)g_adxHostFileCache.buf, allocator);
        g_adxHostFileCache.buf = 0;
    }
    if (g_adxDvdFileCache.buf != 0) {
        Memory_FreeBufferWithAllocator((void *)g_adxDvdFileCache.buf, allocator);
        g_adxDvdFileCache.buf = 0;
    }
    ADXM_ShutdownThrd();
}

void igAdx::constructFields(int flags)
{
    Gap::Core::igObject::constructFields(flags);
}

void igAdx::resetFields(int flags) {
    Gap::Core::igObject::resetFields(flags);
    g_adxVblankHandlerId = 0;
    g_adxIopReady = 0;
    g_adxUnusedFlag = 0;
    g_adxMediaMode = 0;
    g_adxUseFileInfoCache = 0;
    memset(&g_adxHostRootPath[0], 0, 0x100);
    g_adxAfsFileList.clear();
    g_adxPartitionCount = 0;
}

void igAdx::userConstruct(int flag) {
    Gap::Core::igObject::userConstruct(flag);
    igMetaObject_CountInstances(getMeta(), 1);
}

void igAdx::destructFields()
{
}

void igAdx::userDestruct() {
    igMetaObject_CountInstances(getMeta(), 1);
    Gap::Core::igObject::userDestruct();
}

void igAdx::errorCallback(void *obj, char *msg) {

}

void igAdx::setModulePath(const char *path) {
    if (path != 0) {
        strcpy(&g_adxModulePath[0], path);
        return;
    }
    memset(&g_adxModulePath[0], 0, 0x100);
}

void igAdx::setHostRootPath(const char *path) {
    if (path != 0) {
        strcpy(&g_adxHostRootPath[0], path);
        return;
    }
    memset(&g_adxHostRootPath[0], 0, 0x100);
}

bool igAdx::setupIop() {
    char path[512];
    SndfInitParam sndfParam;
    igMemoryPoolView *allocator;

    if (g_adxIopReady != 0) {
        return true;
    }
    sceSifInitRpc(0);
    sceSifInitIopHeap();
    sceCdInit(0);
    switch (g_adxMediaMode) {
    case 1:
        sceCdMmode(1);
        break;
    case 2:
        sceCdMmode(2);
        break;
    }
    g_igPsx2_resetIopServices = 0;
    igPsx2_LoadIopModule("sdrdrv.irx", 1, 0, 0);
    sceSdRemoteInit();
    sceSdRemote(1, 0x8000, 0);
    sceSdRemote(1, 0x8010, 0x980, 0x3FFF);
    sceSdRemote(1, 0x8010, 0xA80, 0x3FFF);
    sceSdRemote(1, 0x8010, 0x981, 0x3FFF);
    sceSdRemote(1, 0x8010, 0xA81, 0x3FFF);
    if (g_adxModulePath[0] != 0) {
        sprintf(path, "%s/cri_adxi.irx", &g_adxModulePath[0]);
    } else if (strcmp("9.31s281", "9.18") == 0) {
        sprintf(path, "/cri/ps2/iop/modules/cri_adxi.irx");
    } else {
        sprintf(path, "/usr/local/cri/ps2/mwlib/iop/drv/cri_adxi.irx");
    }
    igPsx2_LoadIopModule(path, 0, 0x13, "sdinit=0\0spucore=1");
    if (g_adxModulePath[0] != 0) {
        sprintf(path, "%s/sndfi.irx", &g_adxModulePath[0]);
    } else {
        sprintf(path, "/cri/ps2/iop/modules/sndfi.irx");
    }
    igPsx2_LoadIopModule(path, 0, 0, 0);
    memset(&sndfParam, 0, sizeof(sndfParam));
    sndfParam.iopWorkSize = 0x30000;
    sndfParam.iopWork = 0;
    sndfParam.initSound = 0;
    sndfParam.dmaChannel = 0;
    SNDF_Init(&sndfParam);
    ADXPS2_SetupMemFs(0);
    if (g_adxHostRootPath[0] != 0) {
        memset(&g_adxHostFsParams, 0, 0x10);
        g_adxHostFsParams.rootdir = &g_adxHostRootPath[0];
        ADXPS2_SetupHostFs(&g_adxHostFsParams);
    } else {
        ADXPS2_SetupHostFs(0);
    }
    allocator = Memory_GetAllocatorByName("User0");
    if ((*(unsigned char *)&g_adxUseFileInfoCache) != 0) {
        memset(&g_adxHostFileCache, 0, 0x10);
        g_adxHostFileCache.flist = "cdvd.fic";
        g_adxHostFileCache.fnamelen = 0x20;
        g_adxHostFileCache.bufsize = ((g_adxHostFileCache.fnamelen + 1) * 0xD) + 0x68;
        g_adxHostFileCache.buf = (void *)Memory_AllocateAlignedWithAllocator(g_adxHostFileCache.bufsize, 0x10, allocator);
        ADXPS2_LoadFcacheHost(&g_adxHostFileCache);
    }
    if (g_adxMediaMode != 0) {
        ADXPS2_SetupDvdFs(0);
        if ((*(unsigned char *)&g_adxUseFileInfoCache) != 0) {
            memset(&g_adxDvdFileCache, 0, 0x10);
            g_adxDvdFileCache.flist = "cdvd.fic";
            g_adxDvdFileCache.fnamelen = 0x20;
            g_adxDvdFileCache.bufsize = ((g_adxDvdFileCache.fnamelen + 1) * 0xD) + 0x68;
            g_adxDvdFileCache.buf = (void *)Memory_AllocateAlignedWithAllocator(g_adxDvdFileCache.bufsize, 0x10, allocator);
            ADXPS2_LoadFcacheDvd(&g_adxDvdFileCache);
        }
    }
    DisableIntc(2);
    g_adxVblankHandlerId = AddIntcHandler(2, (int (*)(int))&ADXM_ExecVint, 0);
    EnableIntc(2);
    g_adxIopReady = 1;
    return true;
}

bool igAdx::setupOptional()
{
    return true;
}

bool igAdx::initialize(int optional) {
    bool ok;

    ok = setupIop();
    if (ok && optional != 0) {
        ok = setupOptional();
    }
    ADXM_SetupThrd(0);
    ADXM_SetCbErr(errorCallback, 0);
    ADXT_Init();
    SNDF_Start();
    return ok;
}

void igAdx::execVsync()
{
    ADXM_ExecVsyncFrame();
}

void igAdx::execServer( int) {
    ADXM_ExecMain();
    SNDF_ExecServer();
}

void igAdx::setPartitionCount(int count) {
    igMemoryPoolView *pool = Memory_GetAllocatorByName("User0");
    int i;
    if (g_adxPartitionBuffers != 0) {
        if (g_adxPartitionCount > 0) {
            for (i = 0; i < g_adxPartitionCount; i++) {
                if (g_adxPartitionBuffers[i] != 0) {
                    Memory_FreeBufferWithAllocator(g_adxPartitionBuffers[i], pool);
                }
            }
        }
        Memory_FreeBufferWithAllocator((void *)g_adxPartitionBuffers, pool);
    }
    g_adxPartitionCount = count;
    if (count > 0) {
        g_adxPartitionBuffers = (void **)Memory_AllocateAlignedWithAllocator(count * 4, 0x10, pool);
        for (i = 0; i < g_adxPartitionCount; i++) {
            g_adxPartitionBuffers[i] = 0;
        }
        g_adxPartitionNames = Gap::Core::igStringRefList::_instantiateRefFromPool(pool);
    }
}

void igAdx::addPartitionName(int partition, const char *name) {
    if (name != 0) {
        igStringRef token((char *)name);
        StringList_AppendRetained((::igStringRefList *)g_adxPartitionNames.p, &token.p);
    } else {
        g_adxPartitionNames->removeAll();
        g_adxPartitionNames->setCapacity(0);
        g_adxPartitionNames.clear();
        if (g_adxAfsFileList != 0) {
            g_adxAfsFileList->removeAll();
            g_adxAfsFileList->setCapacity(0);
            g_adxAfsFileList.clear();
        }
    }
}

void igAdx::setInsideFiles(igAdxAfsFileList *files) {
    if (files != 0) {
        g_adxAfsFileList = files;
    }
}

int igAdx::loadPartition(int stream, const char *path, int mode, int length)
{
    int size;
    char *name;
    bool waiting;

    if (!g_adxIopReady) return 0;
    size = ((length + 1) * 2 + 282) & ~3;
    if (size > 0) {
        g_adxPartitionBuffers[stream] = ((void *)Memory_AllocateAlignedWithAllocator(size, 16, Memory_GetAllocatorByName("User0")));
    }
    addPartitionName(stream, (char *)path);
    name = StringList_CopyRetained((::igStringRefList *)g_adxPartitionNames.p, stream).p;
    ADXF_LoadPartitionNw(stream, name, (void *)mode, (AdxfPtInfo *)g_adxPartitionBuffers[stream]);
    waiting = true;
    do {
        switch (ADXF_GetPtStatEx(stream)) {
        case 3:
            waiting = false;
            break;
        case 4:
            return 0;
        default:
            execServer(0);
            break;
        }
        ((igThreadView *)g_threadManager->_threadList->_data[0])->sleep(3333333);
    } while (waiting);
    return 1;
}

/* The index of `name` in the AFS file list, or -1. Entry 0 is the direct entry: a name
 * `[p,f]...` sets it to partition p, file f. */
int igAdx::findAfsFile(const char *name) {
    int partition;
    int fileNumber;
    char digits[16];
    char path[256];
    int close;
    unsigned int i;
    int k;
    int n;
    if (g_adxAfsFileList.p) {
        close = -1;
        if (name[0] == '[') {
            for (i = 1; i < strlen(name); i++) {
                if (name[i] == ']') {
                    close = i + 1;
                    break;
                }
            }
            if (close != -1 && close >= 3) {
                igAdxAfsFile *entry;
                memset(digits, 0, 16);
                strncpy(digits, name + 1, 1);
                igStringObj_Set(g_adxScratchString.p, digits);
                igStringObj_ToInt(g_adxScratchString.p, &partition);
                strncpy(digits, name + 3, close - 4);
                igStringObj_Set(g_adxScratchString.p, digits);
                igStringObj_ToInt(g_adxScratchString.p, &fileNumber);
                entry = g_adxAfsFileList->get(0);
                ((Gap::Core::igNamedObject *)entry)->setName(name);
                entry->_ptNumber = partition;
                entry->_fileNumber = fileNumber;
                return 0;
            }
        }
        n = g_adxAfsFileList->getCount();
        igStringObj_Set(g_adxScratchString.p, name);
        igStringObj_ToLower(g_adxScratchString.p);
        for (k = 1; k < n; k++) {
            g_adxAfsFileList->get(k)->getPath(path);
            const char *text = (const char *)g_adxScratchString.p->_buffer;
            text = (text == 0) ? g_stringObjEmptyText : text;
            if (strcmp(text, path) == 0) {
                return k;
            }
        }
    }
    return -1;
}

/* The file's path: its folders' names and its own, joined by '/'. */
void igAdxAfsFile::getPath(char *path) {
    int i;
    if (path != 0) {
        if (_pathList == 0) {
            strcpy(path, getName());
            return;
        }
        *path = 0;
        for (i = 0; i < _pathList->getCount(); i++) {
            strcat(path, _pathList->get(i)->getName());
            strcat(path, "/");
        }
        strcat(path, getName());
    }
}
}

void igAdxFile_StaticInitialize(void)
{
}

void igAdxFile_StaticFinalize(void)
{
}

#pragma pop
