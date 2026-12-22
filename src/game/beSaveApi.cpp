#include "dw4/support/reflected.h"
#include "dw4/core/igobject_release.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/core/igDataLists.h"
#include "dw4/core/igMemory.h"
#include "dw4/core/igMemoryPoolHandles.h"
#include "dw4/core/igMetaObject.h"
#include "dw4/core/igObject.h"
#include <stdio.h>
#include <string.h>
#include "dw4/sony/libmc.h"
#include "dw4/core/igPsx2File.h"
#include "dw4/sony/libmtap.h"
#include "dw4/game/beMemoryPool.h"

/* libmc request numbers: sceMcSync reports the number of the request that finished. */
enum SceMcFuncNo {
    SCE_MC_FUNC_GET_INFO = 1,
    SCE_MC_FUNC_OPEN = 2,
    SCE_MC_FUNC_CLOSE = 3,
    SCE_MC_FUNC_SEEK = 4,
    SCE_MC_FUNC_READ = 5,
    SCE_MC_FUNC_WRITE = 6,
    SCE_MC_FUNC_FLUSH = 10,
    SCE_MC_FUNC_MKDIR = 11,
    SCE_MC_FUNC_GET_DIR = 13,
    SCE_MC_FUNC_DELETE = 15,
    SCE_MC_FUNC_FORMAT = 16
};

/* Request state per libmc request number: 1 while issued, 2 once beSvConnectCheck::poll() stores its
 * result. */
enum { SV_MC_REQUEST_ISSUED = 1, SV_MC_REQUEST_DONE = 2 };

struct CardSlot { int port; int slot; };

static bool g_svCardBusy;
static int g_svMcRequestState[24];
static int g_svMcRequestResult[24];
static bool g_svConnectCheckPending;
static beSvPlatDataPS2 *g_svPlatformData[1];
static CardSlot g_svCardSlots[8] = {{0, 0}, {1, 0}, {0, 1}, {0, 2}, {0, 3}, {1, 1}, {1, 2}, {1, 3}};
static int g_svSaveFd[1];
static int g_svConnectMax[1] = {2};
static int g_svSaveVersion[1];
static signed char g_svMultitapState = -1;
static bool g_svMcModulesLoaded;
static char g_svMultitapChanged;
static int g_svSlotPresent[8];
static int g_svMultitapPollCount[1];
static int g_svMultitapPollSuspended[1];
static sceMcTblGetDir g_svDirEntries[7] __attribute__((aligned(64)));

namespace Gap {
namespace Bec {

void beSaveDataDeliver::allocateData(int size) {
    _size = size;
    _data = (char *)Gap::Core::igMemory::igMallocFromPool(size, userPool(this));
}

void beSaveDataDeliver::freeData() {
    if (_data != 0) {
        Gap::Core::igMemory::igFreeToPool(_data, userPool(this));
    }
    _data = 0;
    _size = 0;
}

void beSaveMemoryObj::allocate(int size, int alignment) {
    if (alignment == 0) {
        _mem = (char *)Gap::Core::igMemory::igMallocFromPool(size, userPool(this));
    } else {
        _mem = (char *)Gap::Core::igMemory::igMallocAlignedFromPool(size, alignment & 0xFFFF, userPool(this));
    }
    memset(_mem, 0, size);
}

void beSaveMemoryObj::free() {
    if (_mem != 0) {
        Gap::Core::igMemory::igFreeToPool(_mem, userPool(this));
    }
    _mem = 0;
}

void beSaveMemoryObj::userRelease() {
    free();
    getMeta()->getInstanceCount(true);
    igObject::userRelease();
}

inline void beSaveApi::userInstantiate(bool fromPersistentObject) {
    igObject::userInstantiate(fromPersistentObject);
    getMeta()->getInstanceCount(true);
}

/* Sums the words that follow the leading checksum word. */
int beSaveApi::checksum(int *data, int size) {
    int sum = 0;
    size = size - sizeof(int);
    int count = size / sizeof(int);
    data++;
    for (int i = 0; i < count; i++) {
        sum += *data++;
    }
    return sum;
}

/* Starts a save: builds the save image in a new beSaveMemoryObj of the platform's data size: the checksum word,
 * the save version, then the game data. */
void beSvFileMakeApi::start(beSvDeliver *deliver) {
    beSvPlatDataPS2 *platform = (beSvPlatDataPS2 *)deliver->_platformData.p;
    g_svPlatformData[0] = platform;
    _connect = deliver->_targetConnect;
    _isEnd = 0;
    _result = 1;
    _saveWork = beSaveMemoryObj::_instantiateRefFromPool(userPool(this));
    _saveWork->allocate(platform->_dataSize, 0);
    int *image = (int *)_saveWork->_mem;
    int *field = image;
    field++;
    *field++ = g_svSaveVersion[0];
    beSaveDataDeliver *gameData = deliver->_gameData;
    memcpy(field, gameData->_data, gameData->_size);
    image[0] = checksum(image, platform->_dataSize);
    _imagePass = 0;
    g_svCardBusy = 1;
}

static inline beSvPs2McImage128k *platformImage(beSvPlatDataPS2 *platform, int index) {
    return ((beSvPs2McImage128k **)platform->_image->_data)[index];
}

/* Steps to the next icon file; false once every icon has been written. */
static inline int moreIcons(beSvFileMakeApi *self, int count) {
    int next = ++self->_fileIndex;
    return next < count;
}

/* Memory-card save-creation state machine, polled once per frame. _st0 selects the phase, _st1
 * the step inside it, _st2 the sub-step of a step that issues two requests. Every request is issued,
 * then polled for its result and retried up to three times; a failure past that ends the machine with
 * _result = 3 (card unusable) or 12. Phases: 0 makes the save directory and deletes what a previous
 * save left in it, 1-4 create each icon file (open, write, close), 5-7 the save file (open, write both
 * passes, close), 8-11 icon.sys (open, build the record, write, close), 12 lists the directory to
 * confirm it (_result = 2). */
bool beSvFileMakeApi::update() {
    int i;
    int mcResult;

    if (_isEnd != 0) {
        return 1;
    }
    if (g_svConnectCheckPending == 1) {
        return 0;
    }
    beSvPlatDataPS2 *platform = g_svPlatformData[0];
    switch (getPhase()) {
    case 0:
        switch (_st1) {
        case 0:
            _retryCount = 0;
            nextStep();
            break;
        case 1:
            switch (_st2) {
            case 0: {
                char path[256];
                sprintf(path, "/%s", (const char *)platform->_dirName);
                if (sceMcMkdir(g_svCardSlots[_connect].port, g_svCardSlots[_connect].slot, path) >= 0) {
                    g_svMcRequestState[SCE_MC_FUNC_MKDIR] = SV_MC_REQUEST_ISSUED;
                    nextSubStep();
                }
                break;
            }
            case 1:
                if (g_svMcRequestState[SCE_MC_FUNC_MKDIR] == SV_MC_REQUEST_ISSUED) {
                    return 0;
                }
                mcResult = g_svMcRequestResult[SCE_MC_FUNC_MKDIR];
                if (mcResult >= 0) {
                    _retryCount = 0;
                    nextPhase();
                } else {
                    _retryCount++;
                    if (mayRetry() == true) {
                        setSubStep(0);
                    } else {
                        switch (mcResult) {
                        case -4:
                            nextStep();
                            break;
                        case -2:
                        case -3:
                        case -5:
                            finish(3);
                            break;
                        default:
                            finish(12);
                            break;
                        }
                    }
                }
                break;
            }
            break;
        case 2:
            _retryCount = 0;
            nextStep();
            break;
        case 3:
            switch (_st2) {
            case 0: {
                char path[256];
                sprintf(path, "/%s/*", (const char *)platform->_dirName);
                if (sceMcGetDir(g_svCardSlots[_connect].port, g_svCardSlots[_connect].slot, path, 0, 7, g_svDirEntries) >= 0) {
                    g_svMcRequestState[SCE_MC_FUNC_GET_DIR] = SV_MC_REQUEST_ISSUED;
                    nextSubStep();
                }
                break;
            }
            case 1:
                if (g_svMcRequestState[SCE_MC_FUNC_GET_DIR] == SV_MC_REQUEST_ISSUED) {
                    return 0;
                }
                mcResult = g_svMcRequestResult[SCE_MC_FUNC_GET_DIR];
                if (mcResult >= 0) {
                    _entryCount = mcResult;
                    if (_entryCount > 2) {    /* more than "." and ".." */
                        nextStep();
                    } else {
                        nextPhase();
                    }
                } else {
                    _retryCount++;
                    if (mayRetry() == true) {
                        setSubStep(0);
                    } else {
                        switch (mcResult) {
                        case -2:
                        case -4:
                        case -5:
                        case -6:
                            finish(3);
                            break;
                        default:
                            finish(12);
                            break;
                        }
                    }
                }
                break;
            }
            break;
        case 4:
            _fileIndex = 2;
            nextStep();
            /* fall through */
        case 5:
            _retryCount = 0;
            nextStep();
            break;
        case 6:
            switch (_st2) {
            case 0: {
                char path[256];
                sprintf(path, "/%s/%s", (const char *)platform->_dirName, g_svDirEntries[_fileIndex].EntryName);
                if (sceMcDelete(g_svCardSlots[_connect].port, g_svCardSlots[_connect].slot, path) >= 0) {
                    g_svMcRequestState[SCE_MC_FUNC_DELETE] = SV_MC_REQUEST_ISSUED;
                    nextSubStep();
                }
                break;
            }
            case 1:
                if (g_svMcRequestState[SCE_MC_FUNC_DELETE] == SV_MC_REQUEST_ISSUED) {
                    return 0;
                }
                mcResult = g_svMcRequestResult[SCE_MC_FUNC_DELETE];
                if (mcResult >= 0) {
                    if (++(_fileIndex) < _entryCount) {
                        _st1 = getStep() - 1;
                        _st3 = 0;
                        _st2 = 0;
                    } else {
                        _st0 = 1;
                        firstStep();
                    }
                } else {
                    _retryCount++;
                    if (mayRetry() == true) {
                        setSubStep(0);
                    } else {
                        switch (mcResult) {
                        case 0:
                        case -2:
                        case -4:
                        case -5:
                        case -6:
                            finish(3);
                            break;
                        default:
                            finish(12);
                            break;
                        }
                    }
                }
                break;
            }
            break;
        }
        break;
    case 1:
        _fileIndex = 0;
        nextPhase();
        /* fall through */
    case 2:
        switch (_st1) {
        case 0:
            _retryCount = 0;
            nextStep();
            break;
        case 1: {
            char path[256];
            const char *name;
            switch (_fileIndex) {
            default:
                name = (const char *)platform->_fnameIcon0;
                break;
            case 1:
                name = (const char *)platform->_fnameIcon1;
                break;
            case 2:
                name = (const char *)platform->_fnameIcon2;
                break;
            }
            sprintf(path, "/%s/%s", (const char *)platform->_dirName, name);
            if (sceMcOpen(g_svCardSlots[_connect].port, g_svCardSlots[_connect].slot, path, 514) >= 0) {
                g_svMcRequestState[SCE_MC_FUNC_OPEN] = SV_MC_REQUEST_ISSUED;
                nextStep();
            }
            break;
        }
        case 2:
            if (g_svMcRequestState[SCE_MC_FUNC_OPEN] == SV_MC_REQUEST_ISSUED) {
                return 0;
            }
            mcResult = g_svMcRequestResult[SCE_MC_FUNC_OPEN];
            if (mcResult >= 0) {
                g_svSaveFd[0] = mcResult;
                nextPhase();
                _retryCount = 0;
            } else {
                _retryCount++;
                if (mayRetry() == true) {
                    setStep(1);
                } else {
                    switch (mcResult) {
                    case -2:
                    case -3:
                    case -4:
                    case -5:
                    case -7:
                        finish(3);
                        break;
                    default:
                        finish(12);
                        break;
                    }
                }
            }
            break;
        }
        break;
    case 3:
        switch (_st1) {
        case 0:
            _retryCount = 0;
            nextStep();
            break;
        case 1:
            if (sceMcWrite(g_svSaveFd[0], platformImage(platform, _fileIndex)->_data, platformImage(platform, _fileIndex)->_dataSize) >= 0) {
                g_svMcRequestState[SCE_MC_FUNC_WRITE] = SV_MC_REQUEST_ISSUED;
                nextStep();
            }
            break;
        case 2:
            if (g_svMcRequestState[SCE_MC_FUNC_WRITE] == SV_MC_REQUEST_ISSUED) {
                return 0;
            }
            mcResult = g_svMcRequestResult[SCE_MC_FUNC_WRITE];
            if (mcResult >= 0) {
                nextPhase();
            } else {
                _retryCount++;
                if (mayRetry() == true) {
                    setStep(1);
                } else {
                    switch (mcResult) {
                    case -2:
                    case -3:
                    case -4:
                    case -5:
                    case -7:
                        finish(3);
                        break;
                    default:
                        finish(12);
                        break;
                    }
                }
            }
            break;
        }
        break;
    case 4:
        switch (_st1) {
        case 0:
            _retryCount = 0;
            nextStep();
            break;
        case 1:
            if (sceMcClose(g_svSaveFd[0]) >= 0) {
                g_svMcRequestState[SCE_MC_FUNC_CLOSE] = SV_MC_REQUEST_ISSUED;
                nextStep();
            }
            break;
        case 2:
            if (g_svMcRequestState[SCE_MC_FUNC_CLOSE] == SV_MC_REQUEST_ISSUED) {
                return 0;
            }
            mcResult = g_svMcRequestResult[SCE_MC_FUNC_CLOSE];
            if (mcResult >= 0) {
                if (!moreIcons(this, platform->_iconCount)) {
                    nextPhase();
                } else {
                    _st0 = 2;
                    firstStep();
                }
            } else {
                _retryCount++;
                if (mayRetry() == true) {
                    setStep(1);
                } else {
                    switch (mcResult) {
                    case 0:
                    case -2:
                    case -4:
                    case -5:
                        finish(3);
                        break;
                    default:
                        finish(12);
                        break;
                    }
                }
            }
            break;
        }
        break;
    case 5:
        switch (_st1) {
        case 0:
            _retryCount = 0;
            nextStep();
            break;
        case 1: {
            char path[256];
            sprintf(path, "/%s/%s", (const char *)platform->_dirName, (const char *)platform->_dirName);
            if (sceMcOpen(g_svCardSlots[_connect].port, g_svCardSlots[_connect].slot, path, 514) >= 0) {
                g_svMcRequestState[SCE_MC_FUNC_OPEN] = SV_MC_REQUEST_ISSUED;
                nextStep();
            }
            break;
        }
        case 2:
            if (g_svMcRequestState[SCE_MC_FUNC_OPEN] == SV_MC_REQUEST_ISSUED) {
                return 0;
            }
            mcResult = g_svMcRequestResult[SCE_MC_FUNC_OPEN];
            if (mcResult >= 0) {
                g_svSaveFd[0] = mcResult;
                nextPhase();
            } else {
                _retryCount++;
                if (mayRetry() == true) {
                    setStep(1);
                } else {
                    switch (mcResult) {
                    case -2:
                    case -3:
                    case -4:
                    case -5:
                    case -7:
                        finish(3);
                        break;
                    default:
                        finish(12);
                        break;
                    }
                }
            }
            break;
        }
        break;
    case 6:
        switch (_st1) {
        case 0:
            switch (_st2) {
            case 0:
                _retryCount = 0;
                nextSubStep();
                break;
            case 1:
                if (sceMcSeek(g_svSaveFd[0], platform->_dataOffSet[_imagePass], 0) >= 0) {
                    g_svMcRequestState[SCE_MC_FUNC_SEEK] = SV_MC_REQUEST_ISSUED;
                    nextSubStep();
                }
                break;
            case 2:
                if (g_svMcRequestState[SCE_MC_FUNC_SEEK] == SV_MC_REQUEST_ISSUED) {
                    return 0;
                }
                mcResult = g_svMcRequestResult[SCE_MC_FUNC_SEEK];
                if (mcResult >= 0) {
                    nextStep();
                } else {
                    _retryCount++;
                    if (mayRetry() == true) {
                        setSubStep(1);
                    } else {
                        switch (mcResult) {
                        case -2:
                        case -4:
                        case -5:
                            finish(3);
                            break;
                        default:
                            finish(12);
                            break;
                        }
                    }
                }
                break;
            }
            break;
        case 1:
            switch (_st2) {
            case 0:
                _retryCount = 0;
                nextSubStep();
                break;
            case 1:
                if (sceMcWrite(g_svSaveFd[0], _saveWork->_mem, platform->_dataSize) >= 0) {
                    g_svMcRequestState[SCE_MC_FUNC_WRITE] = SV_MC_REQUEST_ISSUED;
                    nextSubStep();
                }
                break;
            case 2:
                if (g_svMcRequestState[SCE_MC_FUNC_WRITE] == SV_MC_REQUEST_ISSUED) {
                    return 0;
                }
                mcResult = g_svMcRequestResult[SCE_MC_FUNC_WRITE];
                if (mcResult >= 0) {
                    if (_imagePass == 0) {
                        _imagePass = 1;
                        _st1 = 0;
                        _st3 = 0;
                        _st2 = 0;
                    } else {
                        nextPhase();
                    }
                } else {
                    _retryCount++;
                    if (mayRetry() == true) {
                        setSubStep(1);
                    } else {
                        switch (mcResult) {
                        case -2:
                        case -4:
                        case -5:
                        case -8:
                            finish(3);
                            break;
                        default:
                            finish(12);
                            break;
                        }
                    }
                }
                break;
            }
            break;
        }
        break;
    case 7:
        switch (_st1) {
        case 0:
            _retryCount = 0;
            nextStep();
            break;
        case 1:
            if (sceMcClose(g_svSaveFd[0]) >= 0) {
                g_svMcRequestState[SCE_MC_FUNC_CLOSE] = SV_MC_REQUEST_ISSUED;
                nextStep();
            }
            break;
        case 2:
            if (g_svMcRequestState[SCE_MC_FUNC_CLOSE] == SV_MC_REQUEST_ISSUED) {
                return 0;
            }
            mcResult = g_svMcRequestResult[SCE_MC_FUNC_CLOSE];
            if (mcResult >= 0) {
                nextPhase();
            } else {
                _retryCount++;
                if (mayRetry() == true) {
                    setStep(1);
                } else {
                    switch (mcResult) {
                    case -2:
                    case -4:
                    case -5:
                    case -8:
                        finish(3);
                        break;
                    default:
                        finish(12);
                        break;
                    }
                }
            }
            break;
        }
        break;
    case 8:
        switch (_st1) {
        case 0:
            _retryCount = 0;
            nextStep();
            break;
        case 1: {
            char path[256];
            sprintf(path, "/%s/icon.sys", (const char *)platform->_dirName);
            if (sceMcOpen(g_svCardSlots[_connect].port, g_svCardSlots[_connect].slot, path, 514) >= 0) {
                g_svMcRequestState[SCE_MC_FUNC_OPEN] = SV_MC_REQUEST_ISSUED;
                nextStep();
            }
            break;
        }
        case 2:
            if (g_svMcRequestState[SCE_MC_FUNC_OPEN] == SV_MC_REQUEST_ISSUED) {
                return 0;
            }
            mcResult = g_svMcRequestResult[SCE_MC_FUNC_OPEN];
            if (mcResult >= 0) {
                g_svSaveFd[0] = mcResult;
                nextPhase();
            } else {
                _retryCount++;
                if (mayRetry() == true) {
                    setStep(1);
                } else {
                    switch (mcResult) {
                    case -2:
                    case -3:
                    case -4:
                    case -5:
                    case -7:
                        finish(3);
                        break;
                    default:
                        finish(12);
                        break;
                    }
                }
            }
            break;
        }
        break;
    case 9:
        _iconSys.Head[0] = 'P';
        _iconSys.Head[1] = 'S';
        _iconSys.Head[2] = '2';
        _iconSys.Head[3] = 'D';
        _iconSys.Reserv1 = 0;
        _iconSys.OffsLF = platform->_offsLF;
        _iconSys.Reserv2 = 0;
        _iconSys.TransRate = platform->_transRate;
        for (i = 0; i < 4; i++) {
            _iconSys.BgColor[0][i] = platform->_bgColor0[i];
        }
        for (i = 0; i < 4; i++) {
            _iconSys.BgColor[1][i] = platform->_bgColor1[i];
        }
        for (i = 0; i < 4; i++) {
            _iconSys.BgColor[2][i] = platform->_bgColor2[i];
        }
        for (i = 0; i < 4; i++) {
            _iconSys.BgColor[3][i] = platform->_bgColor3[i];
        }
        for (i = 0; i < 3; i++) {
            _iconSys.LightDir[0][i] = platform->_lightDir0[i];
        }
        for (i = 0; i < 3; i++) {
            _iconSys.LightDir[1][i] = platform->_lightDir1[i];
        }
        for (i = 0; i < 3; i++) {
            _iconSys.LightDir[2][i] = platform->_lightDir2[i];
        }
        for (i = 0; i < 3; i++) {
            _iconSys.LightColor[0][i] = platform->_lightColor0[i];
        }
        for (i = 0; i < 3; i++) {
            _iconSys.LightColor[1][i] = platform->_lightColor1[i];
        }
        for (i = 0; i < 3; i++) {
            _iconSys.LightColor[2][i] = platform->_lightColor2[i];
        }
        for (i = 0; i < 3; i++) {
            _iconSys.Ambient[i] = platform->_ambient[i];
        }
        strcpy(_iconSys.TitleName, (const char *)platform->_title);
        strcpy(_iconSys.FnameView, (const char *)platform->_fnameIcon0);
        strcpy(_iconSys.FnameCopy, (const char *)platform->_fnameIcon1);
        strcpy(_iconSys.FnameDel, (const char *)platform->_fnameIcon2);
        memset(_iconSys.Reserve3, 0, sizeof(_iconSys.Reserve3));
        nextPhase();
        /* fall through */
    case 10:
        switch (_st1) {
        case 0:
            _retryCount = 0;
            nextStep();
            break;
        case 1:
            if (sceMcWrite(g_svSaveFd[0], &_iconSys, sizeof(sceMcIconSys)) >= 0) {
                g_svMcRequestState[SCE_MC_FUNC_WRITE] = SV_MC_REQUEST_ISSUED;
                nextStep();
            }
            break;
        case 2:
            if (g_svMcRequestState[SCE_MC_FUNC_WRITE] == SV_MC_REQUEST_ISSUED) {
                return 0;
            }
            mcResult = g_svMcRequestResult[SCE_MC_FUNC_WRITE];
            if (mcResult >= 0) {
                char buffer[256];
                /* Shift-JIS "Icon Sys he no kakikomi %d baito": "wrote %d bytes to icon.sys" */
                sprintf(buffer, "Icon Sys \x82\xd6\x82\xcc\x8f\x91\x82\xab\x8d\x9e\x82\xdd %d \x83o\x83" "C\x83g\n", mcResult);
                nextPhase();
            } else {
                _retryCount++;
                if (mayRetry() == true) {
                    setStep(1);
                } else {
                    switch (mcResult) {
                    case -2:
                    case -3:
                    case -4:
                    case -5:
                    case -8:
                        finish(3);
                        break;
                    default:
                        finish(12);
                        break;
                    }
                }
            }
            break;
        }
        break;
    case 11:
        switch (_st1) {
        case 0:
            _retryCount = 0;
            nextStep();
            break;
        case 1:
            if (sceMcClose(g_svSaveFd[0]) >= 0) {
                g_svMcRequestState[SCE_MC_FUNC_CLOSE] = SV_MC_REQUEST_ISSUED;
                nextStep();
            }
            break;
        case 2:
            if (g_svMcRequestState[SCE_MC_FUNC_CLOSE] == SV_MC_REQUEST_ISSUED) {
                return 0;
            }
            mcResult = g_svMcRequestResult[SCE_MC_FUNC_CLOSE];
            if (mcResult >= 0) {
                nextPhase();
            } else {
                _retryCount++;
                if (mayRetry() == true) {
                    setStep(1);
                } else {
                    switch (mcResult) {
                    case -2:
                    case -4:
                    case -5:
                    case -8:
                        finish(3);
                        break;
                    default:
                        finish(12);
                        break;
                    }
                }
            }
            break;
        }
        break;
    case 12:
        switch (_st1) {
        case 0:
            _retryCount = 0;
            nextStep();
            break;
        case 1: {
            char path[256];
            sprintf(path, "/%s/*", (const char *)platform->_dirName);
            if (sceMcGetDir(g_svCardSlots[_connect].port, g_svCardSlots[_connect].slot, path, 0, 7, g_svDirEntries) >= 0) {
                g_svMcRequestState[SCE_MC_FUNC_GET_DIR] = SV_MC_REQUEST_ISSUED;
                nextStep();
            }
            break;
        }
        case 2:
            if (g_svMcRequestState[SCE_MC_FUNC_GET_DIR] == SV_MC_REQUEST_ISSUED) {
                return 0;
            }
            mcResult = g_svMcRequestResult[SCE_MC_FUNC_GET_DIR];
            if (mcResult >= 0) {
                finish(2);
            } else {
                _retryCount++;
                if (mayRetry() == true) {
                    setStep(1);
                } else {
                    switch (mcResult) {
                    case -2:
                    case -4:
                    case -5:
                    case -6:
                        finish(3);
                        break;
                    default:
                        finish(12);
                        break;
                    }
                }
            }
            break;
        }
        break;
    }
    if (_isEnd != 0) {
        _saveWork->free();
        g_svCardBusy = 0;
    }
    return _isEnd;
}

void beSvFileMakeApi::report(beSvDeliver *deliver) {
    deliver->_result = _result;
    deliver->_isEndOperat = 1;
}

void beSvFileFindApi::start(beSvDeliver *deliver) {

    int target = deliver->_targetConnect;
    if (target == -1) {
        _connect = 0;
        _isConAllChk = 1;
    } else {
        _connect = target;
        _isConAllChk = 0;
    }
    _isEnd = 0;
    _result = 1;
    g_svPlatformData[0] = (beSvPlatDataPS2 *)deliver->_platformData.p;
    _st0 = 0;
    firstStep();
    g_svCardBusy = 1;
    _retryCount = 0;
}

/* Looks for the save on the card in slot _connect: lists the save directory and checks that icon.sys,
 * the icon files and the save file are all in it, one listing per file (_stage). A listing that fails
 * three times ends the search with _result = 4 (not found) for the codes below, or 12 otherwise; a
 * missing file is _result = 4, the save file present is _result = 2. When every card is being searched
 * (_isConAllChk) a miss restarts the search on the next slot (up to 2, or 5 with a multitap). */
bool beSvFileFindApi::update() {
    char path[256];
    beSvPlatDataPS2 *platform;
    int mcResult;
    bool found;

    if (_isEnd != 0) {
        return 1;
    }
    if (g_svConnectCheckPending == 1) {
        return 0;
    }
    platform = g_svPlatformData[0];
    switch (getPhase()) {
    case 0:
        _stage = 0;
        nextPhase();
        /* fall through */
    case 1:
        switch (_st1) {
        case 0:
            _retryCount = 0;
            nextStep();
            break;
        case 1:
            switch (_stage) {
            default:
                sprintf(path, "/%s/icon.sys", (const char *)platform->_dirName);
                break;
            case 1:
                sprintf(path, "/%s/%s", (const char *)platform->_dirName, (const char *)platform->_fnameIcon0);
                break;
            case 2:
                sprintf(path, "/%s/%s", (const char *)platform->_dirName, (const char *)platform->_fnameIcon1);
                break;
            case 3:
                sprintf(path, "/%s/%s", (const char *)platform->_dirName, (const char *)platform->_fnameIcon2);
                break;
            case 4:
                sprintf(path, "/%s/%s", (const char *)platform->_dirName, (const char *)platform->_dirName);
                break;
            }
            if (sceMcGetDir(g_svCardSlots[_connect].port, g_svCardSlots[_connect].slot, path, 0, 7, g_svDirEntries) >= 0) {
                g_svMcRequestState[SCE_MC_FUNC_GET_DIR] = SV_MC_REQUEST_ISSUED;
                nextStep();
            }
            break;
        case 2:
            if (g_svMcRequestState[SCE_MC_FUNC_GET_DIR] == SV_MC_REQUEST_ISSUED) {
                return 0;
            }
            mcResult = g_svMcRequestResult[SCE_MC_FUNC_GET_DIR];
            if (mcResult >= 0) {
                if (mcResult < 8) {
                    found = 0;
                    for (int i = 0; i < mcResult; i++) {
                        switch (_stage) {
                        case 0:
                            if (strcmp("icon.sys", (const char *)g_svDirEntries[i].EntryName) == 0) {
                                _stage = 1;
                                setStep(1);
                                found = 1;
                            }
                            break;
                        case 1:
                            if (strcmp((const char *)platform->_fnameIcon0, (const char *)g_svDirEntries[i].EntryName) == 0) {
                                if (platform->_iconCount >= 3) {
                                    _stage = 2;
                                    setStep(1);
                                } else {
                                    _stage = 4;
                                    setStep(1);
                                }
                                found = 1;
                            }
                            break;
                        case 2:
                            if (strcmp((const char *)platform->_fnameIcon1, (const char *)g_svDirEntries[i].EntryName) == 0) {
                                _stage = 3;
                                found = 1;
                                setStep(1);
                            }
                            break;
                        case 3:
                            if (strcmp((const char *)platform->_fnameIcon2, (const char *)g_svDirEntries[i].EntryName) == 0) {
                                _stage = 4;
                                found = 1;
                                setStep(1);
                            }
                            break;
                        case 4:
                            if (strcmp((const char *)platform->_dirName, (const char *)g_svDirEntries[i].EntryName) == 0) {
                                _result = 2;
                                found = 1;
                                _isEnd = 1;
                            }
                            break;
                        }
                    }
                    if (!found) {
                        finish(4);
                    }
                }
            } else {
                _retryCount++;
                if (mayRetry() == true) {
                    setStep(1);
                } else {
                    switch (mcResult) {
                    case -6:
                    case -4:
                        finish(4);
                        break;
                    case -5:
                    default:
                        finish(12);
                        break;
                    }
                }
            }
            break;
        }
        break;
    }
    if (_isConAllChk != 0 && _isEnd != 0 && _result != 2) {
        int connectMax = g_svMultitapState == 1 ? 5 : 2;
        _connect++;
        if (_connect < connectMax) {
            _isEnd = 0;
            _result = 1;
            _st0 = 0;
            firstStep();
        }
    }
    if (_isEnd != 0) {
        g_svCardBusy = 0;
    }
    return _isEnd;
}

void beSvFileFindApi::report(beSvDeliver *deliver) {
    deliver->_result = _result;
    deliver->_isEndOperat = 1;
}

void beSvFormatApi::start(beSvDeliver *deliver) {
    _isEnd = 0;
    _connect = deliver->_targetConnect;
    _result = 1;
    _st0 = 0;
    firstStep();
    g_svCardBusy = 1;
    _retryCount = 0;
}

bool beSvFormatApi::update() {
    int connect;
    int mcResult;
    if (_isEnd != 0) return 1;
    if (g_svConnectCheckPending == 1) return 0;
    switch (_st0) {
    case 0:
        _retryCount = 0;
        nextPhase();
        break;
    case 1:
        connect = _connect;
        if (sceMcFormat(g_svCardSlots[connect].port, g_svCardSlots[connect].slot) >= 0) {
            g_svMcRequestState[SCE_MC_FUNC_FORMAT] = SV_MC_REQUEST_ISSUED;
            nextPhase();
        }
        break;
    case 2:
        if (g_svMcRequestState[SCE_MC_FUNC_FORMAT] == SV_MC_REQUEST_ISSUED) return 0;
        mcResult = g_svMcRequestResult[SCE_MC_FUNC_FORMAT];
        if (mcResult >= 0) {
            _isEnd = 1;
            _result = 2;
        } else {
            _retryCount++;
            if (mayRetry() == true) {
                _st0 = 1;
                firstStep();
            } else {
                switch (mcResult) {
                case -5:
                    finish(12);
                    break;
                default:
                    finish(12);
                    break;
                }
            }
        }
        break;
    default:
        break;
    }
    if (_isEnd != 0) g_svCardBusy = 0;
    return _isEnd;
}

void beSvFormatApi::report(beSvDeliver *deliver) {
    deliver->_result = _result;
    deliver->_isEndOperat = 1;
}

void beSvUseCheckApi::start(beSvDeliver *deliver) {
    _connect = deliver->_targetConnect;
    _isEnd = 0;
    _result = 1;
    _st0 = 0;
    firstStep();
    g_svCardBusy = 1;
    _retryCount = 0;
}

bool beSvUseCheckApi::update() {
    int connect;
    int mcResult;
    if (_isEnd != 0) return 1;
    if (g_svConnectCheckPending == 1) return 0;
    switch (_st0) {
    case 0:
        _retryCount = 0;
        nextPhase();
        break;
    case 1:
        connect = _connect;
        if (sceMcGetInfo(g_svCardSlots[connect].port, g_svCardSlots[connect].slot, &_cardType, 0, &_format) >= 0) {
            g_svMcRequestState[SCE_MC_FUNC_GET_INFO] = SV_MC_REQUEST_ISSUED;
            nextPhase();
        }
        break;
    case 2:
        if (g_svMcRequestState[SCE_MC_FUNC_GET_INFO] == SV_MC_REQUEST_ISSUED) return 0;
        mcResult = g_svMcRequestResult[SCE_MC_FUNC_GET_INFO];
        if (mcResult >= 0) {
            switch (_cardType) {
            case 2:
                if (_format == 1) {
                    _result = 2;
                } else {
                    _result = 7;
                }
                break;
            case 0:
            case 1:
            case 3:
                _result = 12;
                break;
            }
            _isEnd = 1;
        } else {
            _retryCount++;
            if (mayRetry() == true) {
                _st0 = 1;
                firstStep();
            } else {
                switch (mcResult) {
                case -5:
                    _result = 5;
                    break;
                case -1:
                case -2:
                default:
                    _result = 12;
                    break;
                }
                _isEnd = 1;
            }
        }
        break;
    default:
        break;
    }
    if (_isEnd != 0) g_svCardBusy = 0;
    return _isEnd;
}

void beSvUseCheckApi::report(beSvDeliver *deliver) {
    deliver->_result = _result;
    deliver->_isEndOperat = 1;
}

/* Starts a read: keeps the game data to fill and queues two save-sized buffers for the passes. */
void beSvReadMediaApi::start(beSvDeliver *deliver) {

    beSvPlatDataPS2 *platform = (beSvPlatDataPS2 *)deliver->_platformData.p;
    _connect = deliver->_targetConnect;
    _lodeData = deliver->_gameData;
    _gameData = deliver->_gameData;
    _isEnd = 0;
    _result = 1;
    g_svPlatformData[0] = (beSvPlatDataPS2 *)deliver->_platformData.p;
    for (int i = 0; i < 2; i++) {
        igSmartPointer<beSaveMemoryObj> buffer = beSaveMemoryObj::_instantiateRefFromPool(userPool(this));
        buffer->allocate(platform->_dataSize, 0);
        _loadWorkList->append(buffer);
    }
    _st0 = 0;
    firstStep();
    g_svCardBusy = 1;
    _retryCount = 0;
}

static inline beSaveMemoryObj *loadBuffer(beSvReadMediaApi *self, int index) {
    return (beSaveMemoryObj *)self->_loadWorkList->get(index);
}

/* Memory-card read state machine, the mirror of beSvWriteMediaApi's: phase 0 opens the save file
 * read-only, 1 resets the pass, 2 seeks to the pass's data offset, 3 reads the save-sized buffer,
 * 4 closes, and 5 checks both copies against their checksum and copies the first intact one into
 * the game data (_result = 2; 8 when neither is intact). A request that fails three times ends the
 * machine with _result = 4 (no save file) or 3 (card unusable) for the codes listed per phase, or
 * 12 for any other. */
bool beSvReadMediaApi::update() {
    char path[256];
    int mcResult;

    if (_isEnd != 0) {
        return 1;
    }
    if (g_svConnectCheckPending == 1) {
        return 0;
    }
    beSvPlatDataPS2 *platform = g_svPlatformData[0];
    switch (getPhase()) {
    case 0:
        switch (_st1) {
        case 0:
            _retryCount = 0;
            nextStep();
            break;
        case 1:
            sprintf(path, "/%s/%s", (const char *)platform->_dirName, (const char *)platform->_dirName);
            if (sceMcOpen(g_svCardSlots[_connect].port, g_svCardSlots[_connect].slot, path, 1) >= 0) {
                g_svMcRequestState[SCE_MC_FUNC_OPEN] = SV_MC_REQUEST_ISSUED;
                nextStep();
            }
            break;
        case 2:
            if (g_svMcRequestState[SCE_MC_FUNC_OPEN] == SV_MC_REQUEST_ISSUED) {
                return 0;
            }
            mcResult = g_svMcRequestResult[SCE_MC_FUNC_OPEN];
            if (mcResult >= 0) {
                g_svSaveFd[0] = mcResult;
                nextPhase();
            } else {
                _retryCount++;
                if (mayRetry() == true) {
                    setStep(1);
                } else {
                    switch (mcResult) {
                    case -2:
                    case -3:
                    case -4:
                    case -5:
                    case -7:
                        finish(4);
                        break;
                    default:
                        finish(12);
                        break;
                    }
                }
            }
            break;
        }
        break;
    case 1:
        _readPass = 0;
        nextPhase();
        /* fall through */
    case 2:
        switch (_st1) {
        case 0:
            _retryCount = 0;
            nextStep();
            break;
        case 1:
            if (sceMcSeek(g_svSaveFd[0], platform->_dataOffSet[_readPass], 0) >= 0) {
                g_svMcRequestState[SCE_MC_FUNC_SEEK] = SV_MC_REQUEST_ISSUED;
                nextStep();
            }
            break;
        case 2:
            if (g_svMcRequestState[SCE_MC_FUNC_SEEK] == SV_MC_REQUEST_ISSUED) {
                return 0;
            }
            mcResult = g_svMcRequestResult[SCE_MC_FUNC_SEEK];
            if (mcResult >= 0) {
                nextPhase();
            } else {
                _retryCount++;
                if (mayRetry() == true) {
                    setStep(1);
                } else {
                    switch (mcResult) {
                    case -2:
                    case -4:
                    case -5:
                        finish(3);
                        break;
                    default:
                        finish(12);
                        break;
                    }
                }
            }
            break;
        }
        break;
    case 3:
        switch (_st1) {
        case 0:
            _retryCount = 0;
            nextStep();
            break;
        case 1:
            if (sceMcRead(g_svSaveFd[0], loadBuffer(this, _readPass)->_mem, platform->_dataSize) >= 0) {
                g_svMcRequestState[SCE_MC_FUNC_READ] = SV_MC_REQUEST_ISSUED;
                nextStep();
            }
            break;
        case 2:
            if (g_svMcRequestState[SCE_MC_FUNC_READ] == SV_MC_REQUEST_ISSUED) {
                return 0;
            }
            mcResult = g_svMcRequestResult[SCE_MC_FUNC_READ];
            if (mcResult >= 0) {
                if (_readPass == 0) {
                    _readPass = 1;
                    _st0 = 2;
                    firstStep();
                } else {
                    nextPhase();
                }
            } else {
                _retryCount++;
                if (mayRetry() == true) {
                    setStep(1);
                } else {
                    switch (mcResult) {
                    case -2:
                    case -3:
                    case -4:
                    case -5:
                        finish(3);
                        break;
                    default:
                        finish(12);
                        break;
                    }
                }
            }
            break;
        }
        break;
    case 4:
        switch (_st1) {
        case 0:
            _retryCount = 0;
            nextStep();
            break;
        case 1:
            if (sceMcClose(g_svSaveFd[0]) >= 0) {
                g_svMcRequestState[SCE_MC_FUNC_CLOSE] = SV_MC_REQUEST_ISSUED;
                nextStep();
            }
            break;
        case 2:
            if (g_svMcRequestState[SCE_MC_FUNC_CLOSE] == SV_MC_REQUEST_ISSUED) {
                return 0;
            }
            mcResult = g_svMcRequestResult[SCE_MC_FUNC_CLOSE];
            if (mcResult >= 0) {
                nextPhase();
            } else {
                _retryCount++;
                if (mayRetry() == true) {
                    setStep(1);
                } else {
                    switch (mcResult) {
                    case -2:
                    case -4:
                    case -5:
                    case -8:
                        finish(3);
                        break;
                    default:
                        finish(12);
                        break;
                    }
                }
            }
            break;
        }
        break;
    case 5: {
        int stored;
        int i;
        int *image;
        bool intact;
        beSaveDataDeliver *gameData;
        int j;
        intact = false;
        for (i = 0; i < 2; i++) {
            int actual;
            image = (int *)loadBuffer(this, i)->_mem;
            stored = image[0];
            image[1] = g_svSaveVersion[0];
            actual = checksum(image, platform->_dataSize);
            if (actual == stored) {
                gameData = _gameData;
                image++;    /* past the checksum */
                image++;    /* past the save version */
                memcpy(gameData->_data, image, gameData->_size);
                _result = 2;
                intact = true;
                break;
            }
        }
        for (j = 0; j < 2; j++) {
            checksum((int *)loadBuffer(this, j)->_mem, platform->_dataSize);
        }
        if (!intact) {
            _result = 8;
        }
        _isEnd = 1;
        break;
    }
    }
    if (_isEnd != 0) {
        int i;
        for (i = 0; i < 2; i++) {
            loadBuffer(this, i)->free();
        }
        g_svCardBusy = 0;
    }
    return _isEnd;
}

void beSvReadMediaApi::report(beSvDeliver *deliver) {
    deliver->_result = _result;
    deliver->_isEndOperat = 1;
}

/* Starts a write: builds the save image like beSvFileMakeApi::start(), in a 32-byte aligned buffer, and
 * resets the passes. */
void beSvWriteMediaApi::start(beSvDeliver *deliver) {
    beSvPlatDataPS2 *platform = (beSvPlatDataPS2 *)deliver->_platformData.p;
    _connect = deliver->_targetConnect;
    _isEnd = 0;
    _result = 1;
    g_svPlatformData[0] = (beSvPlatDataPS2 *)deliver->_platformData.p;
    _imagePass = 0;
    _saveWork = beSaveMemoryObj::_instantiateRefFromPool(userPool(this));
    _saveWork->allocate(platform->_dataSize, 32);
    int *image = (int *)_saveWork->_mem;
    int *field = image;
    field++;
    *field++ = g_svSaveVersion[0];
    beSaveDataDeliver *gameData = deliver->_gameData;
    memcpy(field, gameData->_data, gameData->_size);
    image[0] = checksum(image, platform->_dataSize);
    _st0 = 0;
    firstStep();
    g_svCardBusy = 1;
    _retryCount = 0;
}

/* Memory-card write state machine, polled once per frame by the save-data pipeline. _st0
 * selects the phase and _st1 the step inside it. Every phase runs three steps: 0 clears
 * the retry counter, 1 issues one asynchronous memory-card request and raises its in-flight flag,
 * 2 polls the flag (returning 0 while it is set) and reads the result code. A failed request is
 * retried up to three times, then the machine ends with _isEnd = 1 and _result = 3 for the card-
 * unusable codes (-2, -4, -5, ...) or 12 for anything else. Phases: 0 opens /<dir>/<dir>, 1
 * resets the image pass, 2 seeks to the pass's data offset, 3 writes the save buffer and flushes
 * it (then repeats phases 2-3 for the second pass), 4 closes the file (_result = 2, saved).
 * Returns 1 when already finished, 0 while a request is pending, else _isEnd. */
bool beSvWriteMediaApi::update()
{
    char path[256];
    int mcResult;

    if (_isEnd != 0) {
        return 1;
    }
    if (g_svConnectCheckPending == 1) {
        return 0;
    }
    beSvPlatDataPS2 *platform = g_svPlatformData[0];
    switch (getPhase()) {
    case 0:
        switch (_st1) {
        case 0:
            _retryCount = 0;
            nextStep();
            break;
        case 1:
            sprintf(path, "/%s/%s", (const char *)platform->_dirName, (const char *)platform->_dirName);
            if (sceMcOpen(g_svCardSlots[_connect].port, g_svCardSlots[_connect].slot, path, 3) >= 0) {
                g_svMcRequestState[SCE_MC_FUNC_OPEN] = SV_MC_REQUEST_ISSUED;
                nextStep();
            }
            break;
        case 2:
            if (g_svMcRequestState[SCE_MC_FUNC_OPEN] == SV_MC_REQUEST_ISSUED) {
                return 0;
            }
            mcResult = g_svMcRequestResult[SCE_MC_FUNC_OPEN];
            if (mcResult >= 0) {
                g_svSaveFd[0] = mcResult;
                nextPhase();
            } else {
                _retryCount++;
                if (mayRetry() == true) {
                    setStep(1);
                } else {
                    switch (mcResult) {
                    case -2:
                    case -3:
                    case -4:
                    case -5:
                    case -7:
                        finish(3);
                        break;
                    default:
                        finish(12);
                        break;
                    }
                }
            }
            break;
        }
        break;
    case 1:
        _imagePass = 0;
        nextPhase();
        /* fall through */
    case 2:
        switch (_st1) {
        case 0:
            _retryCount = 0;
            nextStep();
            break;
        case 1:
            if (sceMcSeek(g_svSaveFd[0], platform->_dataOffSet[_imagePass], 0) >= 0) {
                g_svMcRequestState[SCE_MC_FUNC_SEEK] = SV_MC_REQUEST_ISSUED;
                nextStep();
            }
            break;
        case 2:
            if (g_svMcRequestState[SCE_MC_FUNC_SEEK] == SV_MC_REQUEST_ISSUED) {
                return 0;
            }
            mcResult = g_svMcRequestResult[SCE_MC_FUNC_SEEK];
            if (mcResult >= 0) {
                nextPhase();
            } else {
                _retryCount++;
                if (mayRetry() == true) {
                    setStep(1);
                } else {
                    switch (mcResult) {
                    case -2:
                    case -4:
                    case -5:
                        finish(3);
                        break;
                    default:
                        finish(12);
                        break;
                    }
                }
            }
            break;
        }
        break;
    case 3:
        switch (_st1) {
        case 0:
            _retryCount = 0;
            nextStep();
            break;
        case 1:
            if (sceMcWrite(g_svSaveFd[0], _saveWork->_mem, platform->_dataSize) >= 0) {
                g_svMcRequestState[SCE_MC_FUNC_WRITE] = SV_MC_REQUEST_ISSUED;
                nextStep();
            }
            break;
        case 2:
            if (g_svMcRequestState[SCE_MC_FUNC_WRITE] == SV_MC_REQUEST_ISSUED) {
                return 0;
            }
            mcResult = g_svMcRequestResult[SCE_MC_FUNC_WRITE];
            if (mcResult >= 0) {
                nextStep();
            } else {
                _retryCount++;
                if (mayRetry() == true) {
                    setStep(1);
                } else {
                    switch (mcResult) {
                    case -2:
                    case -4:
                    case -5:
                    case -8:
                        finish(3);
                        break;
                    default:
                        finish(12);
                        break;
                    }
                }
            }
            break;
        case 3:
            _retryCount = 0;
            nextStep();
            break;
        case 4:
            if (sceMcFlush(g_svSaveFd[0]) >= 0) {
                g_svMcRequestState[SCE_MC_FUNC_FLUSH] = SV_MC_REQUEST_ISSUED;
                nextStep();
            }
            break;
        case 5:
            if (g_svMcRequestState[SCE_MC_FUNC_FLUSH] == SV_MC_REQUEST_ISSUED) {
                return 0;
            }
            mcResult = g_svMcRequestResult[SCE_MC_FUNC_FLUSH];
            if (mcResult >= 0) {
                if (_imagePass == 0) {
                    _imagePass = 1;
                    _st0--;
                    firstStep();
                } else {
                    nextPhase();
                }
            } else {
                _retryCount++;
                if (mayRetry() == true) {
                    setStep(1);
                } else switch (mcResult) {
                case -2:
                    finish(3);
                    break;
                default:
                    finish(12);
                    break;
                }
            }
            break;
        }
        break;
    case 4:
        switch (_st1) {
        case 0:
            _retryCount = 0;
            nextStep();
            break;
        case 1:
            if (sceMcClose(g_svSaveFd[0]) >= 0) {
                g_svMcRequestState[SCE_MC_FUNC_CLOSE] = SV_MC_REQUEST_ISSUED;
                nextStep();
            }
            break;
        case 2:
            if (g_svMcRequestState[SCE_MC_FUNC_CLOSE] == SV_MC_REQUEST_ISSUED) {
                return 0;
            }
            mcResult = g_svMcRequestResult[SCE_MC_FUNC_CLOSE];
            if (mcResult >= 0) {
                _isEnd = 1;
                _result = 2;
                nextPhase();
            } else {
                _retryCount++;
                if (mayRetry() == true) {
                    setStep(1);
                } else {
                    switch (mcResult) {
                    case -2:
                    case -4:
                    case -5:
                    case -8:
                        finish(3);
                        break;
                    default:
                        finish(12);
                        break;
                    }
                }
            }
            break;
        }
        break;
    case 5:
        break;
    }
    if (_isEnd != 0) {
        _saveWork->free();
        g_svCardBusy = 0;
    }
    return _isEnd;
}

void beSvWriteMediaApi::report(beSvDeliver *deliver) {
    deliver->_result = _result;
    deliver->_isEndOperat = 1;
}

void beSvGetFreeSizeApi::start(beSvDeliver *deliver) {
    _connect = deliver->_targetConnect;
    _isEnd = 0;
    _result = 1;
    g_svPlatformData[0] = (beSvPlatDataPS2 *)deliver->_platformData.p;
    _st0 = 0;
    firstStep();
    g_svCardBusy = 1;
    _retryCount = 0;
}

bool beSvGetFreeSizeApi::update() {
    int connect;
    int mcResult;

    if (_isEnd != 0) {
        return 1;
    }
    if (g_svConnectCheckPending == 1) {
        return 0;
    }
    beSvPlatDataPS2 *platform = g_svPlatformData[0];
    switch (_st0) {
    case 0:
        _retryCount = 0;
        nextPhase();
        break;
    case 1:
        connect = _connect;
        if (sceMcGetInfo(g_svCardSlots[connect].port, g_svCardSlots[connect].slot, &_cardType, &_freeKb, &_format) >= 0) {
            g_svMcRequestState[SCE_MC_FUNC_GET_INFO] = SV_MC_REQUEST_ISSUED;
            nextPhase();
        }
        break;
    case 2:
        if (g_svMcRequestState[SCE_MC_FUNC_GET_INFO] == SV_MC_REQUEST_ISSUED) {
            return 0;
        }
        mcResult = g_svMcRequestResult[SCE_MC_FUNC_GET_INFO];
        if (mcResult >= 0) {
            switch (_cardType) {
            case 2:
                _result = 2;
                _fileCapa = 128;
                _isEnd = 1;
                switch (_format) {
                case 0:
                    _memCapa = 0x04E00000;
                    break;
                case 1:
                    _memCapa = _freeKb * 1024;
                    break;
                }
                if (platform->_memNeed <= (unsigned int)_memCapa) {
                    _result = 2;
                } else {
                    _result = 9;
                }
                break;
            case 0:
            case 3:
            case 1:
                _result = 12;
                break;
            }
            _isEnd = 1;
            break;
        }
        _retryCount++;
        if (mayRetry() == true) {
            _st0 = 1;
            firstStep();
        } else {
            switch (mcResult) {
            case -2:
                _memCapa = 0x04E00000;
                _fileCapa = 128;
                finish(2);
                break;
            case -5:
                finish(5);
                break;
            default:
            case -1:
                finish(12);
                break;
            }
        }
        break;
    }
    if (_isEnd == 1) {
        g_svCardBusy = 0;
    }
    return _isEnd;
}

void beSvGetFreeSizeApi::report(beSvDeliver *deliver) {
    beSvPlatDataPS2 *platform = g_svPlatformData[0];

    deliver->_result = _result;
    deliver->_isEndOperat = 1;
    if (_format == 1) {
        deliver->_memCapa = _memCapa;
    } else {
        deliver->_memCapa = 0x04E00000;
    }
    deliver->_fileCapa = _fileCapa;
    if (platform->_memNeed <= (unsigned int)_memCapa) {
        deliver->_isMemCapaOK = 1;
    } else {
        deliver->_isMemCapaOK = 0;
    }
    deliver->_isfileCapaOK = 1;
}

void beSvStartApi::start(beSvDeliver *deliver) {
    _isEnd = 0;
    if (g_svMcModulesLoaded == 0) {
        igPsx2_LoadIopModule("mcman.irx", 1, 0, 0);
        igPsx2_LoadIopModule("mcserv.irx", 1, 0, 0);
        sceMcInit();
        g_svMcModulesLoaded = 1;
    }
    sceMtapPortOpen(2);
    g_svConnectMax[0] = 5;
    g_svSaveVersion[0] = deliver->_saveVer;
    if (sceMtapGetConnection(2) == 1) {
        g_svMultitapState = 1;
        g_svMultitapChanged = 0;
    } else {
        g_svMultitapChanged = 0;
        g_svMultitapState = -1;
    }
    g_svCardBusy = 0;
    g_svConnectCheckPending = 0;
    _retryCount = 0;
    _result = 1;
    _st0 = 0;
    firstStep();
}

bool beSvStartApi::update() {
    if (_isEnd != 0) {
        return 1;
    }
    _isEnd = 1;
    return 1;
}

void beSvStartApi::report(beSvDeliver *deliver) {
    deliver->_result = _result;
    deliver->_isEndOperat = 1;
}

void beSvEndApi::start(beSvDeliver *deliver) {
    _isEnd = 0;
    _result = 1;
    sceMtapPortClose(2);
    _st0 = 0;
    firstStep();
}

bool beSvEndApi::update() {
    if (_isEnd != 0) {
        return 1;
    }
    _isEnd = 1;
    _result = 2;
    return 1;
}

void beSvEndApi::report(beSvDeliver *deliver) {
    deliver->_result = _result;
    deliver->_isEndOperat = 1;
}

bool beSvConnectCheck::probeSlot(int slot) {

    int cardType = 0;
    sceMcGetInfo(g_svCardSlots[slot].port, g_svCardSlots[slot].slot, &cardType, 0, 0);
    sceMcSync(0, 0, 0);
    if (cardType == 2) {
        g_svSlotPresent[slot] = 1;
        return 1;
    }
    g_svSlotPresent[slot] = 0;
    return 0;
}

int beSvConnectCheck::probeSlots(int onlyPresent) {
    int count;
    int i;
    count = 5;
    if (g_svMultitapState == -1)
        count = 2;
    else if (g_svMultitapState == 1)
        count = 5;
    for (i = 0; i < count; i++) {
        if (!onlyPresent || g_svSlotPresent[i] == 1)
            probeSlot(i);
    }
    for (i = count; i < 8; i++)
        g_svSlotPresent[i] = 0;
    return count;
}

void beSvConnectCheck::pollMultitap(beSvDeliver *deliver) {
    if (g_svMultitapPollSuspended[0] == 0 || g_svMultitapPollCount[0] > 0) {
        if (sceMtapGetConnection(2) == 1) {
            if (g_svMultitapState == 1) {
                g_svMultitapChanged = 0;
                g_svMultitapPollCount[0] = 0;
            } else {
                g_svMultitapPollCount[0] += 1;
                if (g_svMultitapPollCount[0] >= 3) {
                    g_svMultitapPollCount[0] = 0;
                    g_svMultitapChanged = 1;
                    g_svMultitapState = 1;
                }
            }
        } else if (g_svMultitapState == -1) {
            g_svMultitapChanged = 0;
            g_svMultitapPollCount[0] = 0;
        } else {
            g_svMultitapPollCount[0] += 1;
            if (g_svMultitapPollCount[0] >= 3) {
                g_svMultitapPollCount[0] = 0;
                g_svMultitapChanged = -1;
                g_svMultitapState = -1;
            }
        }
        deliver->_useMtap = g_svMultitapState;
        deliver->_chgUseMtap = g_svMultitapChanged;
    }
}

void beSvConnectCheck::poll() {
    if (g_svConnectCheckPending == 1) {
        int result;
        int cmd;
        result = 0;
        cmd = 0;
        int done = sceMcSync(1, &cmd, &result);
        if (done != 0 && done == 1) {
            switch (result) {
            case 0:
            case -2:
            case -1:
                g_svSlotPresent[_slot] = 1;
                _freeSizes[_slot] = _free;
                _formats[_slot] = _format;
                break;
            default:
                g_svSlotPresent[_slot] = 0;
                break;
            }
            g_svConnectCheckPending = 0;
            if (!g_svCardBusy) {
                int count = probeSlots(1);
                bool found = false;
                int tries;
                for (tries = 1; tries < count + 1; tries++) {
                    int candidate = (_slot + tries) % count;
                    if (g_svSlotPresent[candidate] == 0) {
                        _slot = candidate;
                        found = true;
                        break;
                    }
                }
                if (found == true) {
                    sceMcGetInfo(g_svCardSlots[_slot].port, g_svCardSlots[_slot].slot, 0, &_free, &_format);
                    g_svConnectCheckPending = 1;
                }
            }
        }
    } else if (g_svCardBusy == 1) {
        int result;
        int cmd;
        result = 0;
        cmd = 0;
        int done = sceMcSync(1, &cmd, &result);
        if (done != 0 && done == 1) {
            if (cmd > 0 && cmd < 22 && g_svMcRequestState[cmd] == SV_MC_REQUEST_ISSUED) {
                g_svMcRequestResult[cmd] = result;
                g_svMcRequestState[cmd] = SV_MC_REQUEST_DONE;
            }
        }
    } else {
        int count = probeSlots(0);
        _slot = 0;
        bool found = false;
        int slot;
        for (slot = 0; slot < count; slot++) {
            if (g_svSlotPresent[slot] == 0) {
                _slot = slot;
                found = true;
                break;
            }
        }
        if (found == true) {
            sceMcGetInfo(g_svCardSlots[_slot].port, g_svCardSlots[_slot].slot, 0, &_free, &_format);
            g_svConnectCheckPending = 1;
        }
    }
}

int beSvConnectCheck::fillDeliver(beSvDeliver *deliver) {
    igIntList *connected = deliver->_actConnect;
    igIntList *freeSizes = deliver->_freeSizeList;
    igIntList *formats = deliver->_formatList;
    int found = 0;
    if (g_svMultitapPollCount[0] == 0) {
        deliver->_useMtap = g_svMultitapState;
    }
    connected->setAll(0);
    for (int i = 0; i < connected->getCount(); i++) {
        connected->set(i, g_svSlotPresent[i]);
        if (g_svSlotPresent[i] == 1) {
            freeSizes->set(i, _freeSizes[i]);
            formats->set(i, _formats[i]);
            found++;
        }
    }
    return found;
}

void beSvConnectCheck::start(beSvDeliver *deliver)
{
}

bool beSvConnectCheck::update() {
    return 0;
}

void beSvConnectCheck::report(beSvDeliver *deliver)
{
}

void beSvConnectCheck::userInstantiate(bool fromPersistentObject) {
    beSaveApi::userInstantiate(fromPersistentObject);
    getMeta()->getInstanceCount(true);
}

void beSvConnectCheck::userRelease() {
    igObject::userRelease();
}

void beSvEndApi::userInstantiate(bool fromPersistentObject) {
    beSaveApi::userInstantiate(fromPersistentObject);
    getMeta()->getInstanceCount(true);
}

void beSvEndApi::userRelease() {
    igObject::userRelease();
}

void beSvStartApi::userInstantiate(bool fromPersistentObject) {
    beSaveApi::userInstantiate(fromPersistentObject);
    getMeta()->getInstanceCount(true);
}

void beSvStartApi::userRelease() {
    igObject::userRelease();
}

void beSvGetFreeSizeApi::userInstantiate(bool fromPersistentObject) {
    beSaveApi::userInstantiate(fromPersistentObject);
    getMeta()->getInstanceCount(true);
}

void beSvGetFreeSizeApi::userRelease() {
    igObject::userRelease();
}

void beSvWriteMediaApi::userInstantiate(bool fromPersistentObject) {
    beSaveApi::userInstantiate(fromPersistentObject);
    getMeta()->getInstanceCount(true);
}

void beSvWriteMediaApi::userRelease() {
    if (_saveWork != 0) _saveWork = 0;
    igObject::userRelease();
}

void beSvReadMediaApi::userInstantiate(bool fromPersistentObject) {
    beSaveApi::userInstantiate(fromPersistentObject);
    getMeta()->getInstanceCount(true);
}

void beSvReadMediaApi::userRelease() {
    if (_loadWorkList->getCount() != 0) _loadWorkList->removeAll();
    igObject::userRelease();
}

void beSvUseCheckApi::userRelease() {
    igObject::userRelease();
}

void beSvFormatApi::userRelease() {
    igObject::userRelease();
}

void beSvFileFindApi::userRelease() {
    igObject::userRelease();
}

void beSvFileMakeApi::userInstantiate(bool fromPersistentObject) {
    beSaveApi::userInstantiate(fromPersistentObject);
    getMeta()->getInstanceCount(true);
}

void beSvFileMakeApi::userRelease() {
    if (_saveWork != 0) _saveWork = 0;
    igObject::userRelease();
}

void beSaveApi::userRelease() {
    igObject::userRelease();
}

void beSaveMemoryObj::userInstantiate(bool fromPersistentObject) {
    igObject::userInstantiate(fromPersistentObject);
    getMeta()->getInstanceCount(true);
}
}
}
