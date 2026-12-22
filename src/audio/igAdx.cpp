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
extern "C" void igAdx_ErrorCallback(void *obj, char *msg);
#include <string.h>
extern "C" {
#include "dw4/sony/sif.h"
#include "dw4/sony/sifdev.h"
#include "dw4/sony/libcdvd_calls.h"
#include "dw4/sony/libsdr.h"
}
#include <stdio.h>
extern "C" int igAdx_SetupIop(void);
extern "C" int igAdx_SetupOptional(void);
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
igSmartPointer<igStringRefList> g_adxPartitionNames;
igSmartPointer<Gap::igAdxAfsFileList> g_adxAfsFileList;
}

namespace Gap {

int igAdxAudio::initialize(int maxChannels, int type, int maxStreams, int maxFrequency) {
    if (_bIsInitialized == 0) {
        int samples, sectors, streamSize;
        _iMaxChannels = maxChannels;
        _iType = type;
        _iMaxStreams = maxStreams;
        _iMaxFrequency = maxFrequency;
        samples = _iMaxFrequency / 1000 * (_iMaxChannels * 25000) / 44;
        sectors = ((_iMaxStreams + 1) * samples + 0x800) / 0x800;
        streamSize = (sectors << 11) + 0x24;
        { int decodeSize = _iMaxChannels * 0x40C0; _iWorkSize = decodeSize + streamSize + 0x40; }
        _pWorkArea = (int)Memory_AllocateAlignedWithAllocator(_iWorkSize, 16, ((Gap::Core::igObject *)this)->getMemoryPool());
        if (_pWorkArea == 0) return 0;
        _bIsInitialized = 1;
    }
    return 1;
}

int igAdxAudio::createHandle(int maxChannels, int type, int maxStreams, int maxFrequency, int initializeNow) {
    if (_bIsInitialized == 0) {
        if (initializeNow != 0) {
            initialize(maxChannels, type, maxStreams, maxFrequency);
            _bIsInitialized = 1;
        } else {
            return 0;
        }
    }
    if (_adxt == 0) {
        _adxt = (int)ADXT_Create(_iMaxChannels, (char *)_pWorkArea, _iWorkSize);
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
    ADXT_StartMemIdx((AdxtObj *)_adxt, (AcxHeader *)data, size);
    return 1;
}

unsigned char igAdxAudio::createHandleAndStartFile(const char *name, int maxChannels, int type, int maxStreams, int maxFrequency) {
    int index;
    igAdxAfsFile *file;

    _adxt = createHandle(maxChannels, type, maxStreams, maxFrequency, 1);
    index = Gap::igAdx::findAfsFile(name);
    if (index != -1) {
        file = g_adxAfsFileList.p->get(index);
        ADXT_StartAfs((AdxtObj *)_adxt, file->_ptNumber, file->_fileNumber);
    } else {
        ADXT_StartFname((AdxtObj *)_adxt, (char *)name);
    }
    return 1;
}

unsigned char igAdxAudio::startFile(const char *name) {
    int index;
    igAdxAfsFile *file;

    if (_adxt != 0) {
        index = Gap::igAdx::findAfsFile(name);
        if (index != -1) {
            file = g_adxAfsFileList.p->get(index);
            ADXT_StartAfs((AdxtObj *)_adxt, file->_ptNumber, file->_fileNumber);
        } else {
            ADXT_StartFname((AdxtObj *)_adxt, (char *)name);
        }
        return 1;
    }
    return createHandleAndStartFile(name, _iMaxChannels, _iType,
                                               _iMaxStreams, _iMaxFrequency);
}

void igAdxAudio::stop() {
    int adxt;

    adxt = _adxt;
    if (adxt != 0) {
        ADXT_Stop((AdxtObj *)adxt);
    }
}

void igAdxAudio::pause(int pause) {
    int adxt = _adxt;
    if (adxt != 0) {
        ADXT_Pause((AdxtObj *)adxt, pause);
    }
}

int igAdxAudio::getPauseState() {
    int adxt;

    adxt = _adxt;
    if (adxt == 0) {
        return -1;
    }
    return ADXT_GetStatPause((AdxtObj *)adxt);
}

void igAdxAudio::shutdown() {
    if (_adxt != 0) {
        ADXT_Destroy((AdxtObj *)_adxt);
    }
    if (_pWorkArea != 0) {
        Memory_FreeBufferWithAllocator((void *)_pWorkArea, ((Gap::Core::igObject *)this)->getMemoryPool());
    }
}

void igAdxAudio::setOutVolume(int volume) {
    int adxt;

    adxt = _adxt;
    if (adxt != 0) {
        ADXT_SetOutVol((AdxtObj *)adxt, volume);
    }
}

int igAdxAudio::getOutVolume() {
    int adxt;

    adxt = _adxt;
    if (adxt == 0) {
        return 0;
    }
    return ADXT_GetOutVol((AdxtObj *)adxt);
}

int igAdxAudio::getStatus() {
    int adxt;

    adxt = _adxt;
    if (adxt == 0) {
        return -1;
    }
    return ADXT_GetStat((AdxtObj *)adxt);
}

void igAdx::createScratchString() {
    igMemoryPoolView *allocator;
    ::igObject *old;

    allocator = Memory_GetAllocatorByName("User0");
    old = g_adxScratchString.p;
    igObject::release((Gap::Core::igObject *)old);
    g_adxScratchString.p = (igStringObj *)(igStringObj_Create((int)allocator));
}

void igAdx::shutdown() {
    igMemoryPoolView *allocator;
    ::igObject *object;

    setPartitionCount(0);
    object = (::igObject *)g_adxAfsFileList.p;
    igObject::release((Gap::Core::igObject *)object);
    g_adxAfsFileList.p = 0;
    object = g_adxScratchString.p;
    igObject::release((Gap::Core::igObject *)object);
    g_adxScratchString.p = 0;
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
    igAdxAfsFileList *files;
    Gap::Core::igObject::resetFields(flags);
    g_adxVblankHandlerId = 0;
    g_adxIopReady = 0;
    g_adxUnusedFlag = 0;
    g_adxMediaMode = 0;
    g_adxUseFileInfoCache = 0;
    memset(&g_adxHostRootPath[0], 0, 0x100);
    files = g_adxAfsFileList.p;
    igObject::release(files);
    g_adxAfsFileList.p = 0;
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
}

void igAdx_ErrorCallback(void *obj, char *msg) {

}

namespace Gap {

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
}

int igAdx_SetupIop(void) {
    char path[512];
    SndfInitParam sndfParam;
    igMemoryPoolView *allocator;

    if (g_adxIopReady != 0) {
        return 1;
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
    return 1;
}

int igAdx_SetupOptional(void)
{
    return 1;
}

namespace Gap {

int igAdx::initialize(int setupOptional) {
    int ok;

    ok = igAdx_SetupIop() & 0xFF;
    if ((ok != 0) && (setupOptional != 0)) {
        ok = igAdx_SetupOptional() & 0xFF;
    }
    ADXM_SetupThrd(0);
    ADXM_SetCbErr(igAdx_ErrorCallback, 0);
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

/* `0 < n` on the inner guards, `n > 0` on the outer, and the reference is released through a local
 * object pointer. */
void igAdx::setPartitionCount(int count) {
    int buffer;
    igMemoryPoolView *allocator;
    int clearOffset;
    int freed;
    int freeOffset;
    int cleared;
    ::igObject *object;

    allocator = Memory_GetAllocatorByName("User0");
    if (g_adxPartitionBuffers != 0) {
        if (g_adxPartitionCount > 0) {
            freed = 0;
            if (0 < g_adxPartitionCount) {
                freeOffset = 0;
                do {
                    buffer = *(int *)((int)g_adxPartitionBuffers + freeOffset);
                    if (buffer != 0) {
                        Memory_FreeBufferWithAllocator((void *)buffer, allocator);
                    }
                    freed += 1;
                    freeOffset += 4;
                } while (freed < g_adxPartitionCount);
            }
        }
        Memory_FreeBufferWithAllocator((void *)g_adxPartitionBuffers, allocator);
    }
    g_adxPartitionCount = count;
    if (count > 0) {
        g_adxPartitionBuffers = (void **)Memory_AllocateAlignedWithAllocator(count * 4, 0x10, allocator);
        cleared = 0;
        if (0 < g_adxPartitionCount) {
            clearOffset = 0;
            do {
                cleared += 1;
                *(int *)((int)g_adxPartitionBuffers + clearOffset) = 0;
                clearOffset += 4;
            } while (cleared < g_adxPartitionCount);
        }
        object = g_adxPartitionNames.p;
        igObject::release((Gap::Core::igObject *)object);
        g_adxPartitionNames.p = (::igStringRefList *)Gap::Core::igStringRefList::_instantiateFromPool(allocator);
    }
}

void igAdx::addPartitionName(int partition, const char *name) {
    int pool;
    int empty;
    if (name != 0) {
        igStringRef token((char *)name);
        StringList_AppendRetained(g_adxPartitionNames.p, &token.p);
    } else {
        ::igStringRefList *names;
        int n;
        int i;
        int *old;
        int **slot;
        int *blank;
        names = g_adxPartitionNames.p;
        n = names->_count;
        i = 0;
        if (0 < n) {
            do {
                slot = &((int **)names->_data)[i];
                if (g_stringPool == 0) {
                    pool = (int)StringPool_Allocate(16);
                    if (pool != 0) pool = (int)StringPool_Construct((StringPool *)pool);
                    g_stringPool = (StringPool *)pool;
                }
                blank = (int *)StringPool_Intern(g_stringPool, 0);
                old = *slot;
                if (old != 0) {
                    int *header = old - 2;
                    pool = old[-1] - 1;
                    old[-1] = pool;
                    if (pool == 0) StringChunk_ReleaseHeader((StringChunk *)*header, (StringTokenHeader *)header);
                }
                i++;
                *slot = blank;
            } while (i < n);
        }
        names->_count = 0;
        empty = g_adxPartitionNames.p->_count > 0;
        if (empty == 0) ((Gap::Core::igDataList *)g_adxPartitionNames.p)->setCapacity(0, 4);
        g_adxPartitionNames.clear();
        {
            igAdxAfsFileList *files = g_adxAfsFileList.p;
            if (files != 0) {
                int fileCount = files->_count;
                int f;
                int m, j;
                for (f = 0; f < fileCount; f++) {
                    igAdxAfsFile *file = files->get(f);
                    igObject::release(file);
                }
                m = files->_count;
                for (j = 0; j < m; j++) ((igAdxAfsFile **)files->_data)[j] = 0;
                files->_count = 0;
                empty = g_adxAfsFileList.p->_count > 0;
                if (empty == 0) ((Gap::Core::igDataList *)g_adxAfsFileList.p)->setCapacity(0, 4);
                g_adxAfsFileList.clear();
            }
        }
    }
}

void igAdx::setInsideFiles(igAdxAfsFileList *files) {
    igAdxAfsFileList *old;
    if (files != 0) {
        igObject::ref(files);
        old = g_adxAfsFileList.p;
        igObject::release((Gap::Core::igObject *)old);
        g_adxAfsFileList.p = files;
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
    name = StringList_CopyRetained(g_adxPartitionNames.p, stream).p;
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
        ((AdxThread *)g_threadManager->_threadList->_data[0])->sleep(3333333);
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
                entry = g_adxAfsFileList.p->get(0);
                ((Gap::Core::igNamedObject *)entry)->setName(name);
                entry->_ptNumber = partition;
                entry->_fileNumber = fileNumber;
                return 0;
            }
        }
        n = g_adxAfsFileList.p->_count;
        igStringObj_Set(g_adxScratchString.p, name);
        igStringObj_ToLower(g_adxScratchString.p);
        for (k = 1; k < n; k++) {
            ((igAdxAfsFile *)(g_adxAfsFileList.p->get(k)))->getPath(path);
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
    int offset;
    if (path != 0) {
        if (_pathList == 0) {
            strcpy(path, getName());
            return;
        }
        *path = 0;
        i = 0;
        if (0 < ((igNamedObjectList *)_pathList)->_count) {
            offset = 0;
            do {
                Gap::Core::igNamedObject *folder = *(Gap::Core::igNamedObject **)((char *)((igNamedObjectList *)_pathList)->_data + offset);
                strcat(path, folder->getName());
                strcat(path, "/");
                i += 1;
                offset += 4;
            } while (i < ((igNamedObjectList *)_pathList)->_count);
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
