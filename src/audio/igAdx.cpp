#include <stdio.h>
#include <string.h>
#include "dw4/audio/igAdxAfsFileList.h"
#include "dw4/audio/igAdxAudio.h"
#include "dw4/core/igNonRefCountedThreadList.h"
#include "dw4/core/igStringRefList.h"
#include "dw4/core/igThreadManager.h"
#include "dw4/audio/igAdx.h"
#include "dw4/core/igMemory.h"
#include "dw4/core/igMemoryPoolHandles.h"
#include "dw4/core/igMetaObject.h"
#include "dw4/core/igObject.h"
#include "dw4/core/igPsx2File.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/core/igStringObj.h"
#include "dw4/cri/adx_ps2.h"
#include "dw4/cri/cri_adxf.h"
#include "dw4/cri/cri_mwsfd.h"
#include "dw4/cri/cri_sndf.h"
#include "dw4/sony/libkernl.h"
#include "dw4/support/eekernel.h"
extern "C" {
#include "dw4/cri/cri_adxt.h"
#include "dw4/sony/sif.h"
#include "dw4/sony/sifdev.h"
#include "dw4/sony/libcdvd_calls.h"
#include "dw4/sony/libsdr.h"
#include "dw4/support/version.h"
}

/* The CRI file-system parameters igAdx::setupIop hands ADXPS2: the host root and the two file-info caches. */
extern "C" {
AdxHstFsPrm g_adxHostFsParams;
AdxFcachePrm g_adxHostFileCache;
AdxFcachePrm g_adxDvdFileCache;
int g_adxVblankHandlerId;
int g_adxMediaMode;
char g_adxModulePath[256];
char g_adxHostRootPath[256];
bool g_adxUseFileInfoCache;
bool g_adxIopReady;
char g_adxUnusedFlag;
}

/* The scratch string, the per-partition file names and the AFS files, each released when the program exits. */
extern "C" {
igSmartPointer<igStringObj> g_adxScratchString(0);
int g_adxPartitionCount;
void **g_adxPartitionBuffers;
igSmartPointer<igStringRefList> g_adxPartitionNames;
igSmartPointer<igAdxAfsFileList> g_adxAfsFileList;
}

namespace Gap {

/* A second of ADX: about 25,000 bytes a channel at 44 kHz, as 32 samples make 18 bytes. */
enum { kAdxBytesPerSecond = 25000, kAdxKiloHertz = 44, kWorkAlign = 64 };

/* Notes how much the voice can have to play and makes CRI's work area for it: an input buffer that holds a second for every
 * stream and one more, in whole sectors, and the output buffers of the channels. */
int igAdxAudio::initialize(int maxChannels, int type, int maxStreams, int maxFrequency) {
    if (!_bIsInitialized) {
        _iMaxChannels = maxChannels;
        _iType = type;
        _iMaxStreams = maxStreams;
        _iMaxFrequency = maxFrequency;
        int streamBytes = _iMaxFrequency / 1000 * (_iMaxChannels * kAdxBytesPerSecond) / kAdxKiloHertz;
        int sectors = ((_iMaxStreams + 1) * streamBytes + ADXT_SCT_LEN) / ADXT_SCT_LEN;
        int inputSize = sectors * ADXT_SCT_LEN + ADXT_IBUF_XLEN;
        int outputSize = _iMaxChannels * ADXT_CH_WORK;
        _iWorkSize = outputSize + inputSize + kWorkAlign; /* ADXT_Create aligns the work area */
        _pWorkArea = (char *)Core::igMemory::igMallocAlignedFromPool(_iWorkSize, 16, getMemoryPool());
        if (_pWorkArea == 0) {
            return 0;
        }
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
        _adxt = createHandle(_iMaxChannels, _iType, _iMaxStreams, _iMaxFrequency, false);
        if (_adxt == 0) {
            return 0;
        }
    }
    ADXT_StartMemIdx(_adxt, (AcxHeader *)data, size);
    return 1;
}

/* Plays a file: the one of an AFS archive that has the name, else a file of its own. */
static inline void startByName(AdxtObj *const &adxt, const char *name) {
    int index = igAdx::findAfsFile(name);
    if (index != -1) {
        igAdxAfsFile *file = g_adxAfsFileList->get(index);
        ADXT_StartAfs(adxt, file->_ptNumber, file->_fileNumber);
    } else {
        ADXT_StartFname(adxt, (char *)name);
    }
}

bool igAdxAudio::createHandleAndStartFile(const char *name, int maxChannels, int type, int maxStreams, int maxFrequency) {
    _adxt = createHandle(maxChannels, type, maxStreams, maxFrequency, true);
    startByName(_adxt, name);
    return true;
}

bool igAdxAudio::startFile(const char *name) {
    if (_adxt != 0) {
        startByName(_adxt, name);
        return true;
    }
    return createHandleAndStartFile(name, _iMaxChannels, _iType, _iMaxStreams, _iMaxFrequency);
}

void igAdxAudio::stop() {
    if (_adxt != 0) {
        ADXT_Stop(_adxt);
    }
}

void igAdxAudio::pause(int pause) {
    if (_adxt != 0) {
        ADXT_Pause(_adxt, pause);
    }
}

int igAdxAudio::getPauseState() {
    if (_adxt == 0) {
        return -1;
    }
    return ADXT_GetStatPause(_adxt);
}

void igAdxAudio::shutdown() {
    if (_adxt != 0) {
        ADXT_Destroy(_adxt);
    }
    if (_pWorkArea != 0) {
        Core::igMemory::igFreeToPool(_pWorkArea, getMemoryPool());
    }
}

void igAdxAudio::setOutVolume(int volume) {
    if (_adxt != 0) {
        ADXT_SetOutVol(_adxt, volume);
    }
}

int igAdxAudio::getOutVolume() {
    if (_adxt == 0) {
        return 0;
    }
    return ADXT_GetOutVol(_adxt);
}

int igAdxAudio::getStatus() {
    if (_adxt == 0) {
        return -1;
    }
    return ADXT_GetStat(_adxt);
}

void igAdx::createScratchString() {
    igMemoryPool *pool = igGetMemoryPool("User0");
    g_adxScratchString = igStringObj::_instantiateRefFromPool(pool);
}

void igAdx::shutdown() {
    setPartitionCount(0);
    g_adxAfsFileList.clear();
    g_adxScratchString.clear();
    mwPlyFinishSfdFx();
    SNDF_Finish();
    DisableIntc(INTC_VBLANK_S);
    RemoveIntcHandler(INTC_VBLANK_S, g_adxVblankHandlerId);
    igMemoryPool *allocator = igGetMemoryPool("User0");
    if (g_adxHostFileCache.buf != 0) {
        Core::igMemory::igFreeToPool(g_adxHostFileCache.buf, allocator);
        g_adxHostFileCache.buf = 0;
    }
    if (g_adxDvdFileCache.buf != 0) {
        Core::igMemory::igFreeToPool(g_adxDvdFileCache.buf, allocator);
        g_adxDvdFileCache.buf = 0;
    }
    ADXM_ShutdownThrd();
}

void igAdx::userAllocateFields(bool allocatePersistentFields)
{
    igObject::userAllocateFields(allocatePersistentFields);
}

void igAdx::userResetFields(bool resetPersistent) {
    igObject::userResetFields(resetPersistent);
    g_adxVblankHandlerId = 0;
    g_adxIopReady = false;
    g_adxUnusedFlag = 0;
    g_adxMediaMode = kAdxNoDisc;
    g_adxUseFileInfoCache = false;
    memset(g_adxHostRootPath, 0, sizeof(g_adxHostRootPath));
    g_adxAfsFileList.clear();
    g_adxPartitionCount = 0;
}

/* These two ask how many objects of the class there are and do nothing with the answer, as in igAdxFile and the
 * classes of beSaveApi.cpp. In the engine's shaders the same question, in the same two places, finds the
 * first and the last object, with which what they share is made and dropped. */
void igAdx::userInstantiate(bool fromPersistentObject) {
    igObject::userInstantiate(fromPersistentObject);
    getMeta()->getInstanceCount(true);
}

void igAdx::userDeallocateFields()
{
}

void igAdx::userRelease() {
    getMeta()->getInstanceCount(true);
    igObject::userRelease();
}

void igAdx::errorCallback(void *obj, char *msg)
{
}

void igAdx::setModulePath(const char *path) {
    if (path != 0) {
        strcpy(g_adxModulePath, path);
        return;
    }
    memset(g_adxModulePath, 0, sizeof(g_adxModulePath));
}

void igAdx::setHostRootPath(const char *path) {
    if (path != 0) {
        strcpy(g_adxHostRootPath, path);
        return;
    }
    memset(g_adxHostRootPath, 0, sizeof(g_adxHostRootPath));
}

/* CRI's version of the library, which the module's place depends on. */
#define ADX_VERSION "9.31s281"

/* The sound chip's full volume, and the IOP memory for the sound banks' player. */
enum { SPU2_FULL_VOLUME = 0x3FFF, SNDF_IOP_WORK_SIZE = 0x30000 };

/* The file lists read in advance: this many files, for each its name and the eight bytes that say where it is. */
enum { kFileCacheFiles = 13, kFileCacheNameLength = 32, kFileCachePlaceSize = 8 };

/* Makes the memory for a file list read in advance. */
static inline void prepareFileCache(AdxFcachePrm *cache, igMemoryPool *pool)
{
    memset(cache, 0, sizeof(*cache));
    cache->flist = "cdvd.fic";
    cache->fnamelen = kFileCacheNameLength;
    cache->bufsize = (cache->fnamelen + 1) * kFileCacheFiles + kFileCacheFiles * kFileCachePlaceSize;
    cache->buf = Core::igMemory::igMallocAlignedFromPool(cache->bufsize, 16, pool);
}

/* Starts the sound side once: the IOP services and the drive, the sound chip at full volume, CRI's two IOP modules (ADX for
 * streams, SNDF for the sound banks), the file systems of the development host and the disc, and at last CRI's work at
 * every vertical blank. */
bool igAdx::setupIop() {
    char path[512];

    if (g_adxIopReady) {
        return true;
    }
    sceSifInitRpc(0);
    sceSifInitIopHeap();
    sceCdInit(0);
    switch (g_adxMediaMode) {
    case kAdxCd:
        sceCdMmode(SCECdCD);
        break;
    case kAdxDvd:
        sceCdMmode(SCECdDVD);
        break;
    }
    g_igPsx2_resetIopServices = 0;
    igPsx2_LoadIopModule("sdrdrv.irx", kIopModuleSony, 0, 0);
    sceSdRemoteInit();
    sceSdRemote(1, rSdInit, 0);
    sceSdRemote(1, rSdSetParam, SD_P_MVOLL | SD_CORE_0, SPU2_FULL_VOLUME);
    sceSdRemote(1, rSdSetParam, SD_P_MVOLR | SD_CORE_0, SPU2_FULL_VOLUME);
    sceSdRemote(1, rSdSetParam, SD_P_MVOLL | SD_CORE_1, SPU2_FULL_VOLUME);
    sceSdRemote(1, rSdSetParam, SD_P_MVOLR | SD_CORE_1, SPU2_FULL_VOLUME);
    if (g_adxModulePath[0] != 0) {
        sprintf(path, "%s/cri_adxi.irx", g_adxModulePath);
    } else if (strcmp(ADX_VERSION, "9.18") == 0) {
        sprintf(path, "/cri/ps2/iop/modules/cri_adxi.irx");
    } else {
        sprintf(path, "/usr/local/cri/ps2/mwlib/iop/drv/cri_adxi.irx");
    }
    igPsx2_LoadIopModule(path, kIopModulePath, sizeof("sdinit=0\0spucore=1"), "sdinit=0\0spucore=1");
    if (g_adxModulePath[0] != 0) {
        sprintf(path, "%s/sndfi.irx", g_adxModulePath);
    } else {
        sprintf(path, "/cri/ps2/iop/modules/sndfi.irx");
    }
    igPsx2_LoadIopModule(path, kIopModulePath, 0, 0);
    SndfInitParam sndfParam;
    memset(&sndfParam, 0, sizeof(sndfParam));
    sndfParam.iopWorkSize = SNDF_IOP_WORK_SIZE;
    sndfParam.iopWork = 0;
    sndfParam.initSound = 0;
    sndfParam.dmaChannel = 0;
    SNDF_Init(&sndfParam);
    ADXPS2_SetupMemFs(0);
    if (g_adxHostRootPath[0] != 0) {
        memset(&g_adxHostFsParams, 0, sizeof(g_adxHostFsParams));
        g_adxHostFsParams.rootdir = g_adxHostRootPath;
        ADXPS2_SetupHostFs(&g_adxHostFsParams);
    } else {
        ADXPS2_SetupHostFs(0);
    }
    igMemoryPool *allocator = igGetMemoryPool("User0");
    if (g_adxUseFileInfoCache) {
        prepareFileCache(&g_adxHostFileCache, allocator);
        ADXPS2_LoadFcacheHost(&g_adxHostFileCache);
    }
    if (g_adxMediaMode != kAdxNoDisc) {
        ADXPS2_SetupDvdFs(0);
        if (g_adxUseFileInfoCache) {
            prepareFileCache(&g_adxDvdFileCache, allocator);
            ADXPS2_LoadFcacheDvd(&g_adxDvdFileCache);
        }
    }
    DisableIntc(INTC_VBLANK_S);
    g_adxVblankHandlerId = AddIntcHandler(INTC_VBLANK_S, &ADXM_ExecVint, 0);
    EnableIntc(INTC_VBLANK_S);
    g_adxIopReady = true;
    return true;
}

bool igAdx::setupOptional()
{
    return true;
}

bool igAdx::initialize(int optional) {
    bool ok = setupIop();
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

void igAdx::execServer(int count) {
    ADXM_ExecMain();
#if VERSION >= VERSION_EUR
    if (count == 0) return;
#endif
    SNDF_ExecServer();
}

void igAdx::setPartitionCount(int count) {
    igMemoryPool *pool = igGetMemoryPool("User0");
    int i;
    if (g_adxPartitionBuffers != 0) {
        if (g_adxPartitionCount > 0) {
            for (i = 0; i < g_adxPartitionCount; i++) {
                if (g_adxPartitionBuffers[i] != 0) {
                    Core::igMemory::igFreeToPool(g_adxPartitionBuffers[i], pool);
                }
            }
        }
        Core::igMemory::igFreeToPool((void *)g_adxPartitionBuffers, pool);
    }
    g_adxPartitionCount = count;
    if (count > 0) {
        g_adxPartitionBuffers = (void **)Core::igMemory::igMallocAlignedFromPool(count * sizeof(void *), 16, pool);
        for (i = 0; i < g_adxPartitionCount; i++) {
            g_adxPartitionBuffers[i] = 0;
        }
        g_adxPartitionNames = igStringRefList::_instantiateRefFromPool(pool);
    }
}

/* Adds the path of an archive to be loaded. loadPartition finds it again by the partition's number, so the archives have to
 * come in the order of their numbers; `partition` itself is not looked at. Without a name, all paths are forgotten, and the
 * list of the files inside the archives as well. */
void igAdx::addPartitionName(int partition, const char *name) {
    if (name != 0) {
        g_adxPartitionNames->append((char *)name);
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

/* How long loadPartition sleeps between two looks, in nanoseconds: a fifth of a picture. */
enum { kPollInterval = 3333333 };

/* Loads the file table of an AFS archive as `partition` and waits for it, false when that fails: CRI's header of a table
 * and two bytes a file. CRI takes `directory` as the archive's directory record; the game has none, 0. */
int igAdx::loadPartition(int partition, const char *path, int directory, int fileCount)
{
    if (!g_adxIopReady) {
        return 0;
    }
    int size = ((fileCount + 1) * sizeof(short) + ADXF_PTINFO_HEAD_LEN + 2) & ~3; /* in whole words */
    if (size > 0) {
        g_adxPartitionBuffers[partition] = Core::igMemory::igMallocAlignedFromPool(size, 16, igGetMemoryPool("User0"));
    }
    addPartitionName(partition, (char *)path);
    char *name = g_adxPartitionNames->get(partition).p;
    ADXF_LoadPartitionNw(partition, name, (void *)directory, (AdxfPtInfo *)g_adxPartitionBuffers[partition]);
    bool waiting = true;
    do {
        switch (ADXF_GetPtStatEx(partition)) {
        case ADXF_STAT_READEND:
            waiting = false;
            break;
        case ADXF_STAT_ERROR:
            return 0;
        default:
            execServer(0);
            break;
        }
        igThreadManager::getThreadManager()->_threadList->get(0)->internalSleep(kPollInterval);
    } while (waiting);
    return 1;
}

/* The index of `name` in the AFS file list, or -1. Entry 0 is the direct entry: a name
 * `[p,f]...` sets it to partition p, file f. */
int igAdx::findAfsFile(const char *name) {
    char digits[16];
    char path[256];
    if (g_adxAfsFileList != 0) {
        int close = -1;
        if (name[0] == '[') {
            for (unsigned int i = 1; i < strlen(name); i++) {
                if (name[i] == ']') {
                    close = i + 1;
                    break;
                }
            }
            /* name[1] is the partition, one digit, and the file number begins at name[3]; close is behind the ']' */
            if (close != -1 && close >= 3) {
                memset(digits, 0, sizeof(digits));
                strncpy(digits, name + 1, 1);
                g_adxScratchString->set(digits);
                int partition;
                g_adxScratchString->asInt(partition);
                strncpy(digits, name + 3, close - 4);
                g_adxScratchString->set(digits);
                int fileNumber;
                g_adxScratchString->asInt(fileNumber);
                igAdxAfsFile *entry = g_adxAfsFileList->get(0);
                entry->setName(name);
                entry->_ptNumber = partition;
                entry->_fileNumber = fileNumber;
                return 0;
            }
        }
        int count = g_adxAfsFileList->getCount();
        g_adxScratchString->set(name);
        g_adxScratchString->toLower();
        for (int index = 1; index < count; index++) {
            g_adxAfsFileList->get(index)->getPath(path);
            const char *text = g_adxScratchString->getBuffer();
            if (strcmp(text, path) == 0) {
                return index;
            }
        }
    }
    return -1;
}

/* The file's path: its folders' names and its own, joined by '/'. */
void igAdxAfsFile::getPath(char *path) {
    if (path != 0) {
        if (_pathList == 0) {
            strcpy(path, getName());
            return;
        }
        *path = 0;
        for (int i = 0; i < _pathList->getCount(); i++) {
            strcat(path, _pathList->get(i)->getName());
            strcat(path, "/");
        }
        strcat(path, getName());
    }
}
}
