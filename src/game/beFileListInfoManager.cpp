#include "dw4/core/igNamedObjectInfo.h"
#include "dw4/core/igResource.h"
#include "dw4/game/beFileChkObj.h"
#include "dw4/game/beFileListInfo.h"
#include "dw4/game/beFileListInfoManager.h"
#include "dw4/game/beFont.h"
#include "dw4/game/beLoadingNode.h"
#include "dw4/game/beLua.h"
#include "dw4/game/beLuaInfo.h"
#include "dw4/game/beMessenger.h"
#include "dw4/game/beSystem.h"
#include "dw4/insight/igInsightCore.h"
#include "dw4/scenegraph/igSceneInfo.h"
#include "dw4/viewer/igViewerSceneInfoManager.h"
#include "dw4/core/igDataLists.h"
#include "dw4/game/beMemoryPool.h"
#include "dw4/game/country.h"
#include "dw4/core/igObject.h"
#include "dw4/core/igArkCore.h"
#include "dw4/support/emptyString.h"
#include <stdio.h>

/* beFileListInfoManager::_proc: the step of loading a stage. */
enum LoadProc {
    PROC_IDLE = -1,
    PROC_START = 0,
    PROC_LOADING_SCENE = 1,
    PROC_FILES = 2,
    PROC_BOOT_LUA = 3,
    PROC_READ_FILES = 4,
    PROC_ADD_INFOS = 5,
    PROC_ORDER_LAYERS = 6,
    PROC_START_LUA = 7,
    PROC_ACTIVATE = 8,
    PROC_FIRST_LUA = 9,
    PROC_WAIT_1 = 20,
    PROC_WAIT_2 = 21,
    PROC_SOUND_BANKS = 100,
    PROC_SOUND_TRANSFER = 101,
    PROC_FILE_NAMES = 102
};

namespace Gap {
namespace Bec {

bool beFileChkObj::fileExists(const char *fileName) {
    if (_fd->fopen(fileName, "rb") != 0) {
        _fd->fclose();
        return 1;
    }
    return 0;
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
    _sceneInfoManager = (igViewerSceneInfoManager *)_insight->getManagerByType(igViewerSceneInfoManager::getClassMeta());
}

void beFileListInfoManager::end() {
}

/* Takes a file list, ahead of the ones waiting, and hands font images to the font manager. */
bool beFileListInfoManager::appendInfo(igInfo *info) {
    if (beFileListInfo::getClassMeta() == info->getMeta()) {
        igInfoList *list = _infoList;
        if (list->getCount() > 0) {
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
        font->addFontImages((igNamedObjectInfo *)info);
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

/* Loads a stage, a step each frame. A new file list names the stage and shows its loading scene; then the sound
 * banks and the stage's files load behind it, the stage's func.lua and boot.lua run, and once the loading scene may
 * end the important scenes, the read infos and the plain scenes go to the insight core, each scene into the layer of
 * its name. start.lua and first.lua run last. */
void beFileListInfoManager::update() {
    beSystem *system = _system;
    if (system->_execDvdErr > 0) return;
    switch (_proc) {
    default:
        _proc = PROC_IDLE;
        break;
    case PROC_IDLE:
        break;
    case PROC_START: {
        if (_infoList->getCount() <= 0) {
            _proc = PROC_IDLE;
            break;
        }
        system->_isActive = 0;
        beFileListInfo *info = (beFileListInfo *)_infoList->get(0);
        if (info->getName() != 0) {
            _system->setStageName(info->getName());
        } else {
            _system->setStageName("notDefined");
        }
        igIGBResource->enableAsynchronousLoading();
        {
            igSmartPointer<igStringObj> path(_system->_globalStrObj);
            path->set(_system->_stageName);
            path->removeSub(0, 2);
            path->prepend("ld");
            path->append(".igb");
            switch (g_country) {
            default:
            case COUNTRY_JAPAN: path->prepend("loading/"); break;
            case COUNTRY_USA: path->prepend("loadingUSA/"); break;
            case COUNTRY_ENGLAND: path->prepend("loadingENG/"); break;
            case COUNTRY_FRANCE: path->prepend("loadingFRA/"); break;
            case COUNTRY_GERMANY: path->prepend("loadingGER/"); break;
            case COUNTRY_ITALY: path->prepend("loadingITA/"); break;
            case COUNTRY_SPAIN: path->prepend("loadingSPN/"); break;
            }
            _dirList->append(igIGBResource->load(path->getBuffer()));
        }
        _proc = PROC_LOADING_SCENE;
        break;
    }
    case PROC_LOADING_SCENE: {
        igDirectory *directory = _dirList->get(0);
        if (igIGBResource->isLoadFinished(directory) == 0) {
            break;
        }
        igInfoList *infos = directory->_infoList;
        for (int k = 0; k < infos->getCount(); k++) {
            _insight->appendInfo(infos->get(k));
        }
        igIGBResource->unload(directory->_name);
        _dirList->removeAll();
        igNamedObjectList *files = ((beFileListInfo *)_infoList->get(0))->_fnames;
        if (!_isReadOnetime) {
            igStringRef text("BecText.igb");
            _fnames->append(text);
            igStringRef sounds("_common/sbiallse.igb");
            _fnames->append(sounds);
            _isReadOnetime = 1;
            _onetimeCount = 2;
        }
        igSmartPointer<igStringObj> path(_system->_globalStrObj);
        bool found = false;
        for (int i = 0; i < files->getCount(); i++) {
            igStringRef name(files->get(i)->getName());
            int slash = -1;
            path->set(name);
            for (int j = 0; (unsigned int)j < path->getLength(); j++) {
                if (path->getBuffer()[j] == '/') {
                    slash = j;
                    break;
                }
            }
            if (slash == -1) {
                slash = 0;
            }
            if (name[slash + 1] == 's') {
                _fnames->append(name);
                found = true;
                files->remove(i);
                i--;
            }
        }
        if (found) {
            _proc = PROC_SOUND_BANKS;
        } else {
            _proc = PROC_FILE_NAMES;
        }
        break;
    }
    case PROC_SOUND_BANKS:
        if (!loadNextFile(_fnames)) {
            break;
        }
        addReadInfos();
        _readInfoList->removeAll();
        _loaded = 0;
        _fnames->removeAll();
        _messenger->sendGroup("SOUND", "SEARCH");
        if (_messenger->getBool(0)) {
            _proc = PROC_SOUND_TRANSFER;
            _messenger->sendGroup("SOUND", "MAKEBINLIST");
            break;
        }
        _proc = PROC_FILE_NAMES;
        break;
    case PROC_SOUND_TRANSFER:
        _messenger->sendGroup("SOUND", "ISDONETRANS");
        if (_messenger->getBool(0) == 1) {
            _proc = PROC_FILE_NAMES;
        }
        break;
    case PROC_FILE_NAMES: {
        igNamedObjectList *files = ((beFileListInfo *)_infoList->get(0))->_fnames;
        for (int i = 0; i < files->getCount(); i++) {
            igStringRef name(files->get(i)->getName());
            _fnames->append(name);
        }
        _proc = PROC_FILES;
        break;
    }
    case PROC_FILES:
        if (loadNextFile(_fnames)) {
            _loaded = 0;
            _proc = PROC_BOOT_LUA;
        }
        break;
    case PROC_BOOT_LUA: {
        char directory[32];
        beLua *lua = (beLua *)_insight->getManagerByType(beLua::getClassMeta());
        if (lua != 0) {
            sprintf(directory, "%s/lua", _system->_stageName.p);
            lua->resetLuaState();
            lua->runNamedChunk("func.lua", directory);
            lua->runNamedChunk("boot.lua", directory);
        }
        _proc = PROC_READ_FILES;
        break;
    }
    case PROC_READ_FILES: {
        igStringRefList *readFiles = system->_readFileList;
        igGroup *root = _sceneInfoManager->_parameters->_scene;
        beLoadingNode *loading = 0;
        bool mayEnd;
        if (root->getChildCount() > 0) {
            loading = beLoadingNode::dynamicCast(root->getChild(0));
            if (loading != 0) {
                mayEnd = loading->isPastPlayLimit();
            } else {
                mayEnd = true;
            }
        } else {
            mayEnd = true;
        }
        int done = loadNextFile(readFiles);
        if (mayEnd && done) {
            _loaded = 0;
            _proc = PROC_WAIT_1;
            if (loading != 0) {
                loading->lock();
            }
            while (_importantInfoList->getCount() > 0) {
                _readInfoList->append(_importantInfoList->get(0));
                _importantInfoList->remove(0);
            }
            igIGBResource->disableAsynchronousLoading();
        }
        break;
    }
    case PROC_WAIT_1:
        _proc = PROC_WAIT_2;
        break;
    case PROC_WAIT_2:
        _proc = PROC_ADD_INFOS;
        break;
    case PROC_ADD_INFOS:
        if (addReadInfos()) {
            _readInfoList->removeAll();
            _proc = PROC_ORDER_LAYERS;
        }
        break;
    case PROC_ORDER_LAYERS:
        _messenger->sendGroup("LAYERCTL", "ORDER");
        if (_messenger->getBoolCount() > 0) {
            _messenger->selectGroup("LAYERCTL");
            _messenger->appendString("LOADING");
            _messenger->appendString("SET");
            _messenger->dispatchSelected("SWITCH");
            if (_infoList->getCount() > 1) {
                for (int i = 1; i < _infoList->getCount(); i++) {
                    igSceneInfo *scene = (igSceneInfo *)_infoList->get(i);
                    if (igSceneInfo::getClassMeta() == scene->getMeta()) {
                        igNode *graph = scene->_sceneGraph;
                        _messenger->selectGroup("LAYERCTL");
                        _messenger->appendString(graph->getName());
                        _messenger->dispatchSelected("GETLAYERNODE");
                        if (_messenger->getObjectCount() > 0) {
                            ((igGroup *)_messenger->getObject(0))->appendChild(graph);
                        }
                    }
                }
            }
        }
        _proc = PROC_START_LUA;
        break;
    case PROC_START_LUA: {
        char directory[32];
        _messenger->sendGroup("TEXTCTL", "INITIALIZE");
        beLua *lua = (beLua *)_insight->getManagerByType(beLua::getClassMeta());
        if (lua != 0) {
            sprintf(directory, "%s/lua", _system->_stageName.p);
            lua->runNamedChunk("start.lua", directory);
        }
        _proc = PROC_ACTIVATE;
        break;
    }
    case PROC_ACTIVATE:
        system->_isActive = 1;
        _proc = PROC_FIRST_LUA;
        break;
    case PROC_FIRST_LUA: {
        char directory[32];
        beLua *lua = (beLua *)_insight->getManagerByType(beLua::getClassMeta());
        if (lua != 0) {
            sprintf(directory, "%s/lua", _system->_stageName.p);
            lua->runNamedChunk("first.lua", directory);
        }
        _proc = PROC_IDLE;
        igStringRef noReset1("stagIS08");
        igStringRef noReset2("stagIS09");
        igStringRef noReset3("stagIS10");
        igStringRef noReset4("stagIS12");
        igStringRef stage(_system->_stageName.p);
        if (stage != noReset1 && stage != noReset2 && stage != noReset3 && stage != noReset4) {
            _system->_isSResetEnable = 1;
        }
        break;
    }
    }
}

/* One step of loading the file list, called each frame until it returns 1 (every file loaded).
 * With no directory pending it starts loading the next file, the first times switching the global
 * context's pools to the ndmw allocator and then to the default one. Once that directory is loaded
 * it sorts its infos: a Lua info goes straight to the insight core, a scene with cameras or whose
 * scene graph is named ROOTATTR is important, any other scene is a plain info, and every other
 * info is a read info. */
bool beFileListInfoManager::loadNextFile(igStringRefList *fileNames) {
    int fileCount = fileNames->getCount();
    if (_loaded >= fileCount) return 1;
    if (_dirList->getCount() != 0) {
        igDirectory *directory = _dirList->get(0);
        if (igIGBResource->isLoadFinished(directory)) {
            igStringRef rootAttr("ROOTATTR");
            igInfoList *infos = directory->_infoList;
            for (int i = 0; i < infos->getCount(); i++) {
                igInfo *info = infos->get(i);
                if (beLuaInfo::getClassMeta() == info->getMeta()) {
                    _insight->appendInfo(info);
                } else if (igSceneInfo::getClassMeta() == info->getMeta()) {
                    igSceneInfo *scene = igSceneInfo::dynamicCast(info);
                    if (scene->_cameras != 0 && scene->_cameras->getCount() > 0) {
                        _importantInfoList->append(info);
                    } else if (scene->_sceneGraph->getName() == rootAttr) {
                        _importantInfoList->append(info);
                    } else {
                        _infoList->append(info);
                    }
                } else {
                    /* A bug of the original: the test reads the new info's own type, not the list's, so it never holds here. */
                    int readIndex = -1;
                    for (int j = 0; j < _readInfoList->getCount(); j++) {
                        if (igSceneInfo::getClassMeta() == info->getMeta()) {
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
            igIGBResource->unload(directory->getName());
            _dirList->removeAll();
            _loaded++;
        }
    } else {
        int remaining = _onetimeCount;
        if (remaining > -1) {
            if (remaining == 2) {
                igIGBResource->setObjectMemoryPool(poolFor(this, kIGMemoryPoolHandleUser0));
                igIGBResource->setDataMemoryPool(poolFor(this, kIGMemoryPoolHandleUser0));
            } else if (remaining == 0) {
                igIGBResource->setObjectMemoryPool(userPool(this));
                igIGBResource->setDataMemoryPool(userPool(this));
            }
            _onetimeCount--;
        }
        _dirList->append(igIGBResource->load(fileNames->get(_loaded)));
    }
    return 0;
}

/* Hands the infos read so far to the insight core. */
bool beFileListInfoManager::addReadInfos() {
    for (int i = 0; i < _readInfoList->getCount(); i++) {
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
