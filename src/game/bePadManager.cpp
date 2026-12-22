#include "dw4/support/reflected.h"
#include "dw4/maths/igMath.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/core/igDataLists.h"
#include "dw4/game/beMemoryPool.h"
#include "dw4/core/igObject.h"


namespace Gap {
namespace Bec {

/* Hands the object to the insight core's helper igInsightCore_AddToScheduler, which asks the scheduler at +12 of
 * the insight object (_insight) whether it already has the object (scheduler slot 26) and, if not,
 * calls scheduler slot 24 with it. Same body as beMessenger slot 21. The second argument is
 * unused. */
void bePadManager::registerToInsight()
{
    _insight->schedule(this);
}

/* Counterpart of slot 21 through igInsightCore_RemoveFromScheduler, which calls scheduler slot 25 with the object only
 * when scheduler slot 26 reports it present. Same body as beMessenger slot 22. The second argument
 * is unused. */
void bePadManager::unRegisterFromInsight()
{
    _insight->unschedule(this);
}

void bePadManager::begin() {
    _system = (beSystem *)_insight->getManagerByType(beSystem::getClassMeta());
    for (int i = 0; i < 5; i++) {
        igSmartPointer<bePadData> padData = bePadData::_instantiateRefFromPool(poolFor(this, kIGMemoryPoolHandleUser0));
        _padList->append(padData);
    }
    igInsightCore *insight = _insight;
    igEventDispatcher *dispatcher = insight->_dispatcher;
    dispatcher->appendReceiverDependency(_kbReceiver, insight->_windowResizeReceiver);
    dispatcher->appendReceiver(_kbReceiver);
    igViewerSceneInfoManager *viewer = (igViewerSceneInfoManager *)_insight->getManagerByType(igViewerSceneInfoManager::getClassMeta());
    igHotKeyEventReceiver *hotKeys = viewer->_hotKeyReceiver;
    hotKeys->removeHotKey(igController::BUTTON_15);
    hotKeys->removeHotKey(igController::BUTTON_3);
    hotKeys->removeHotKey(igController::BUTTON_0);
    hotKeys->removeHotKey(igController::BUTTON_10);
    hotKeys->removeHotKey(igController::BUTTON_11);
    hotKeys->removeHotKey(igController::BUTTON_1);
    hotKeys->removeHotKey(igController::BUTTON_2);
    hotKeys->removeHotKey(igController::BUTTON_12);
    viewer->toggleGuiVisibility();
}

void bePadManager::end() {
    igInsightCore *insight = _insight;
    igEventDispatcher *dispatcher = insight->_dispatcher;
    dispatcher->removeReceiverDependency(_kbReceiver, insight->_windowResizeReceiver);
    dispatcher->removeReceiver(_kbReceiver);
}

bool bePadManager::appendInfo(igInfo *info) {
    return 0;
}

void bePadManager::removeAllInfos()
{
}

void bePadManager::update() {
    bool connected;
    bool keyboardTaken;
    int i;
    unsigned short id;
    igControllerList *list;
    igController *pad;
    bePadData *slot;
    igVec2f stick;
    if (_system->_isFrameSkip == 0) {
        keyboardTaken = false;
        list = _insight->_dispatcher->_controllerManager->_controllers;
        for (i = 0; i < list->getCount(); i++) {
            pad = list->get(i);
            id = pad->getId();
            connected = pad->getConnectionState();
            if (id == 2) {
                if (!connected) continue;
                keyboardTaken = true;
            }
            if (id == 1) {
                if (keyboardTaken) continue;
                keyboardTaken = true;
                id = 2;
            }
            if ((unsigned short)((unsigned)id >> 1) < 4) {
                bePadDataList *pads = _padList;
                slot = pads->get((unsigned short)((unsigned)id >> 1));
                slot->_isConnect = connected;
                if (connected) {
                    pad->getJoystick(0, &stick[0], &stick[1]);
                    slot->updateLeftStick(stick);
                    pad->getJoystick(1, &stick[0], &stick[1]);
                    slot->updateRightStick(stick);
                    slot->updateButtons(pad->getButtonsState());
                } else {
                    slot->updateLeftStick(igVec2f(0.0f, 0.0f));
                    slot->updateRightStick(igVec2f(0.0f, 0.0f));
                    slot->updateButtons(0);
                }
            }
        }
    }
}

/* The fifth record stands for a pad nobody holds. */
bePadData *bePadManager::getPadForPlayer(int player) {
    if (_isPadDisable != 0) {
        return _padList->get(4);
    }
    if (player < 4) {
        return _padList->get(player);
    }
    return _padList->get(4);
}
}
}
