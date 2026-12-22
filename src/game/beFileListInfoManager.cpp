#include "dw4/support/reflected.h"
#include "dw4/game/beFileChkObj.h"
#include "dw4/game/beFileListInfoManager.h"
#include "dw4/core/StringPool.h"
#include "dw4/core/igStringRef.h"
#include "dw4/game/beFileListInfo.h"
#include "dw4/game/beFont.h"
#include "dw4/game/beLuaInfo.h"
#include "dw4/game/beMessenger.h"
#include "dw4/game/beSystem.h"
#include "dw4/core/igDataLists.h"
#include "dw4/core/igMemoryPoolContext.h"
#include "dw4/core/igObject.h"
#include "dw4/core/igResource.h"
#include "dw4/support/emptyString.h"
extern "C" char ROOTATTR_2[];

int beFileChkObj_FileExists(beFileChkObj *checker, const char *fileName) {
    if (((Gap::Core::igFile *)checker->_fd)->fopen(fileName, "rb") != 0) {
        ((Gap::Core::igFile *)checker->_fd)->fclose();
        return 1;
    }
    return 0;
}

namespace Gap {
namespace Bec {

/* The memory pool for an object `owner` creates: its own, or the one behind `handle`. */
static inline igMemoryPoolView *poolFor(igObject *owner, const igMemoryPoolHandle &handle) {
    igMemoryPoolView *pool = owner->getMemoryPool();
    return g_useOwnerAllocator ? pool : Memory_GetAllocatorBySelector(handle);
}

void beFileListInfoManager::registerToInsight() {
    _insight->schedule(this);
}

void beFileListInfoManager::unRegisterFromInsight() {
    _insight->unschedule(this);
}

void beFileListInfoManager::begin() {
    _system = (beSystem *)_insight->getManagerByType(beSystem::getClassMeta());
    _messenger = (beMessenger *)_insight->getManagerByType(beMessenger::getClassMeta());
    _sceneInfoManager = (igViewerSceneInfoManager *)_insight->getManagerByType(Gap::Viewer::igViewerSceneInfoManager::getClassMeta());
}

void beFileListInfoManager::end() {
}

/* Takes a file list, ahead of the ones waiting, and hands font images to the font manager. */
bool beFileListInfoManager::appendInfo(igInfo *info) {
    if (beFileListInfo::getClassMeta() == info->getMeta()) {
        igInfoList *list = _infoList;
        if (list->_count > 0) {
            list->insert(0, info);
        } else {
            list->append(info);
        }
        _proc = 0;
        _system->_isSResetEnable = 0;
        return 1;
    }
    if (igNamedObjectInfo::getClassMeta() == info->getMeta()) {
        beFont *font = (beFont *)_insight->getManagerByType(beFont::getClassMeta());
        if (font == 0) return 0;
        beFont_AddFontImages((::beFont *)font, (::igNamedObjectInfo *)info);
        return 1;
    }
    return 0;
}

void beFileListInfoManager::removeAllInfos() {
    _infoList->removeAll();
    _dirList->removeAll();
    _fnames->removeAll();
    _importantInfoList->removeAll();
    _readInfoList->removeAll();
    _infoList->setCapacity(0);
    _dirList->setCapacity(0);
    _importantInfoList->setCapacity(0);
    _readInfoList->setCapacity(0);
    _loaded = 0;
}

/* One step of loading the file list, called each frame until it returns 1 (every file loaded).
 * With no directory pending it starts loading the next file, the first times switching the global
 * context's pools to the ndmw allocator and then to the default one. Once that directory is loaded
 * it sorts its infos: a Lua info goes straight to the insight core, a scene with cameras or whose
 * scene graph is named ROOTATTR is important, any other scene is a plain info, and every other
 * info is a read info. */
unsigned char beFileListInfoManager::loadNextFile(igStringRefList *fileNames) {
    int fileCount = fileNames->_count;
    if (_loaded >= fileCount) return 1;
    if (_dirList->_count != 0) {
        igDirectory *directory = _dirList->get(0);
        if (g_globalContext->isLoadFinished(directory)) {
            igStringRef rootAttr(ROOTATTR_2);
            igInfoList *infos = directory->_infoList;
            for (int i = 0; i < infos->_count; i++) {
                igInfo *info = infos->get(i);
                if (beLuaInfo::getClassMeta() == info->getMeta()) {
                    _insight->appendInfo(info);
                } else if (Gap::Sg::igSceneInfo::getClassMeta() == info->getMeta()) {
                    Gap::Sg::igSceneInfo *scene = Gap::Sg::igSceneInfo::dynamicCast(info);
                    if (scene->_cameras != 0 && scene->_cameras->_count > 0) {
                        _importantInfoList->append(info);
                    } else if (scene->_sceneGraph->getName() == rootAttr.p) {
                        _importantInfoList->append(info);
                    } else {
                        _infoList->append(info);
                    }
                } else {
                    /* the test reads the new info's own type, so it never holds here */
                    int readIndex = -1;
                    for (int j = 0; j < _readInfoList->_count; j++) {
                        if (Gap::Sg::igSceneInfo::getClassMeta() == info->getMeta()) {
                            readIndex = j;
                            break;
                        }
                    }
                    if (readIndex == -1) {
                        _readInfoList->append(info);
                    } else {
                        _readInfoList->insert(readIndex, info);
                    }
                }
            }
            g_globalContext->unload(directory->getName());
            _dirList->removeAll();
            _loaded = _loaded + 1;
        }
    } else {
        int remaining = _onetimeCount;
        if (remaining > -1) {
            if (remaining == 2) {
                g_globalContext->setObjectMemoryPool((::igMemoryPool *)poolFor(this, kIGMemoryPoolHandleUser0));
                g_globalContext->setDataMemoryPool((::igMemoryPool *)poolFor(this, kIGMemoryPoolHandleUser0));
            } else if (remaining == 0) {
                g_globalContext->setObjectMemoryPool((::igMemoryPool *)poolFor(this, kIGMemoryPoolHandleUser1));
                g_globalContext->setDataMemoryPool((::igMemoryPool *)poolFor(this, kIGMemoryPoolHandleUser1));
            }
            _onetimeCount = _onetimeCount - 1;
        }
        _dirList->append(g_globalContext->load(fileNames->get(_loaded)));
    }
    return 0;
}

/* Hands the infos read so far to the insight core. */
int beFileListInfoManager::addReadInfos() {
    for (int i = 0; i < _readInfoList->_count; i++) {
        igInfo *info = _readInfoList->get(i);
        if (info != 0) {
            _insight->appendInfo(info);
        }
    }
    _readInfoList->removeAll();
    return 1;
}
}
}

extern "C" igMetaObject *beFileListInfoManager_GetMeta(void) {
    return Gap::Bec::beFileListInfoManager::getClassMeta();
}
