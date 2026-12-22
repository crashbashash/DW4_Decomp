#include "dw4/support/reflected.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/game/beBaseInfoManagerDispatchView.h"
#include "dw4/game/beDemoManager.h"
#include "dw4/core/StringPool.h"
#include "dw4/game/be.h"
#include "dw4/game/beDemoKeepMes.h"
#include "dw4/game/beDemoManagerWork.h"
#include "dw4/game/beLua.h"
#include "dw4/game/beMessenger.h"
#include "dw4/core/igDataLists.h"
#include "dw4/core/igMemoryPoolContext.h"
#include "dw4/core/igObject.h"

namespace Gap {
namespace Bec {

/* The memory pool for an object `owner` creates: its own, or the default one. */
static inline igMemoryPoolView *poolFor(igObject *owner) {
    igMemoryPoolView *pool = owner->getMemoryPool();
    return g_useOwnerAllocator ? pool : Memory_GetAllocatorBySelector(kIGMemoryPoolHandleUser1);
}

/* Points a keep-message string at the pooled copy of `text`. */
static inline void setText(beDemoKeepMes *mes, igStringRef beDemoKeepMes::*field, const char *text) {
    char *token = StringPool_Intern(InternedStrings::get(), text);
    releaseString((mes->*field).p);
    (mes->*field).p = token;
}

/* Creates the build data the DM* calls append keep-messages to, if there is none yet. */
static inline void ensureBuildData(beDemoManager *manager) {
    if (manager->_buildData == 0) {
        manager->_buildData = beDemoManagerWork::_instantiateRefFromPool(poolFor(manager));
        manager->_turningOK = 0;
    }
}

/* The build data, created on first use. */
static inline beDemoManagerWork *buildData(beDemoManager *manager) {
    ensureBuildData(manager);
    return manager->_buildData;
}

/* Opens a switch: the message is sent at play time and its int reply picks the case. Switches do
 * not nest. */
void beDemoManager::switchSD(const char *group, const char *infoName, int ramNo, const char *message, const char *param) {
    if (_turningOK == 0) {
        _turningOK = 1;
    } else {
        return;
    }
    addKeepMes(DEMO_MES_SWITCH, group, infoName, ramNo, message, param, 0);
}

void beDemoManager::switchEnd() {
    if (_buildData != 0) {
        if (_turningOK == 1) {
            _turningOK = 0;
        } else {
            return;
        }
        beDemoManagerWork *work = _buildData;
        igSmartPointer<beDemoKeepMes> mes(beDemoKeepMes::_instantiateFromPool(poolFor(this)));
        mes->_kind = DEMO_MES_SWITCH_END;
        work->_keepMesList->append(mes);
    }
}

void beDemoManager::Case(int ramNo) {
    beDemoManagerWork *work = _buildData;
    if ((work != 0) && (_turningOK != 0)) {
        igSmartPointer<beDemoKeepMes> mes(beDemoKeepMes::_instantiateFromPool(poolFor(this)));
        mes->_kind = DEMO_MES_CASE;
        mes->_ramNo = ramNo;
        work->_keepMesList->append(mes);
    }
}

void beDemoManager::addKeepMes(int kind, const char *group, const char *infoName, int ramNo, const char *message, const char *param, long long sendTime) {
    beDemoManagerWork *work = buildData(this);
    igSmartPointer<beDemoKeepMes> mes(beDemoKeepMes::_instantiateFromPool(poolFor(this)));
    mes->_kind = kind;
    mes->_sendTime = sendTime;
    setText(mes, &beDemoKeepMes::_groupName, group);
    setText(mes, &beDemoKeepMes::_infoName, infoName);
    mes->_ramNo = ramNo;
    setText(mes, &beDemoKeepMes::_message, message);
    setText(mes, &beDemoKeepMes::_mesParam, param);
    work->_keepMesList->append(mes);
}

void beDemoManager::setLua(const char *chunk) {
    ensureBuildData(this);
    beDemoManagerWork *work = _buildData.p;
    igSmartPointer<beDemoKeepMes> mes(beDemoKeepMes::_instantiateFromPool(poolFor(this)));
    mes->_kind = DEMO_MES_LUA;
    setText(mes.p, &beDemoKeepMes::_mesParam, chunk);
    work->_keepMesList->append(mes);
}

void beDemoManager::msgBox(const char *text, int ramNo) {
    beDemoManagerWork *work = buildData(this);
    igSmartPointer<beDemoKeepMes> mes(beDemoKeepMes::_instantiateFromPool(poolFor(this)));
    mes->_kind = DEMO_MES_MSGBOX;
    setText(mes, &beDemoKeepMes::_mesParam, text);
    mes->_ramNo = ramNo;
    work->_keepMesList->append(mes);
}

/* Hands the build data over to play, unless a switch is still open. */
void beDemoManager::run() {
    beDemoManagerWork *work = _buildData;
    if ((work != 0) && (_turningOK != 1)) {
        _activeDataList->append(work);
        _buildData = 0;
        _turningOK = 0;
    }
}

void beDemoManager::registerToInsight() {
    _insight->schedule(this);
}

void beDemoManager::unRegisterFromInsight() {
    _insight->unschedule(this);
}

void beDemoManager::begin() {
    _messenger = (beMessenger *)_insight->getManagerByType(beMessenger::getClassMeta());
    _lua = (beLua *)_insight->getManagerByType(g_beLua_metaObject);
}

void beDemoManager::end() {
}

bool beDemoManager::appendInfo(igInfo *info) {
    return 0;
}

/* Drops every playing and building demo. Called while an update plays, it waits for the update's end. */
void beDemoManager::removeAllInfos() {
    if (_disableRemoveAll == 1) {
        _calledRemoveAll = 1;
        return;
    }
    _activeDataList->removeAll();
    _activeDataList->setCapacity(0);
    _buildData = 0;
    _turningOK = 0;
    _calledRemoveAll = 0;
}

/* Plays each active demo from where it stopped until a wait holds it, then drops the finished ones. */
void beDemoManager::update() {
    _disableRemoveAll = 1;
    int count = _activeDataList->_count;
    for (int i = count - 1; i >= 0; i--) {
        int index = _activeDataList->get(i)->_advancec;
        int end = _activeDataList->get(i)->_keepMesList->_count;
        unsigned char held = 0;
        for (; index < end; index++) {
            beDemoKeepMes *mes = _activeDataList->get(i)->_keepMesList->get(index);
            switch (mes->_kind) {
            case DEMO_MES_SEND:
            case DEMO_MES_SEND_UNTIL_TRUE:
            case DEMO_MES_SEND_UNTIL_FALSE:
            case DEMO_MES_SWITCH: {
                long long delay = mes->_sendTime;
                if (delay <= 0) {
                    _messenger->selectReceivers(mes->_groupName, mes->_infoName, mes->_ramNo);
                    if (mes->_mesParam.p != 0) Lua_sd_OptionalArg(mes->_mesParam);
                    _messenger->dispatchSelected(mes->_message);
                } else {
                    _messenger->prepareDelayedSelection(mes->_groupName, mes->_infoName, mes->_ramNo);
                    if (mes->_mesParam.p != 0) Lua_sd_OptionalArg(mes->_mesParam);
                    _messenger->enqueueSelected(mes->_message, delay);
                }
                switch (mes->_kind) {
                case DEMO_MES_SEND_UNTIL_TRUE:
                    if (_messenger->getBoolCount() == 0) held = 1;
                    else if (_messenger->getBool(0) != 1) held = 1;
                    break;
                case DEMO_MES_SEND_UNTIL_FALSE:
                    if (_messenger->getBoolCount() == 0) held = 1;
                    else if (_messenger->getBool(0) != 0) held = 1;
                    break;
                case DEMO_MES_SWITCH:
                    if (_messenger->getIntCount() != 0) {
                        while (index < end) {
                            index++;
                            beDemoKeepMes *branch = _activeDataList->get(i)->_keepMesList->get(index);
                            if (index >= end) break;
                            if (branch->_kind == DEMO_MES_CASE) {
                                int label = branch->_ramNo;
                                if (label == _messenger->getInt(0)) break;
                            } else if (branch->_kind == DEMO_MES_SWITCH_END) break;
                        }
                    }
                    break;
                }
                break;
            }
            case DEMO_MES_CASE:
                while (index < end) {
                    index++;
                    beDemoKeepMes *next = _activeDataList->get(i)->_keepMesList->get(index);
                    if (index >= end) break;
                    if (next->_kind == DEMO_MES_SWITCH_END) break;
                }
                break;
            case DEMO_MES_LUA:
                g_mdlEntity = 0;
                beLua__RunNamedChunk((::beLua *)_lua, mes->_mesParam, 0);
                break;
            }
            if (held) break;
        }
        _activeDataList->get(i)->_advancec = index;
    }
    for (int i = count - 1; i >= 0; i--) {
        beDemoManagerWork *work = _activeDataList->get(i);
        if (work->_advancec < work->_keepMesList->_count) continue;
        _activeDataList->remove(i);
    }
    _disableRemoveAll = 0;
    if (_calledRemoveAll != 0) removeAllInfos();
}
}
}
