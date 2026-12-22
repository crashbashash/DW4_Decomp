#include "dw4/game/bePadManager.h"
#include "dw4/insight/igInsightCore.h"
#include "dw4/viewer/igViewerSceneInfoManager.h"
#include "dw4/maths/igMath.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/game/beMemoryPool.h"
#include "dw4/game/gameLimits.h"


namespace Gap {
namespace Bec {

void bePadManager::registerToInsight()
{
    _insight->schedule(this);
}

void bePadManager::unRegisterFromInsight()
{
    _insight->unschedule(this);
}

/* Makes the players' records and listens to the keyboard; the viewer gives up the buttons it had functions for, and its menus are hidden. */
void bePadManager::begin() {
    _system = (beSystem *)_insight->getManagerByType(beSystem::getClassMeta());
    for (int i = 0; i < MAX_PLAYERS + 1; i++) { /* the last stands for a pad nobody holds */
        igSmartPointer<bePadData> padData = bePadData::_instantiateRefFromPool(poolFor(this, kIGMemoryPoolHandleUser0));
        _padList->append(padData);
    }
    igInsightCore *insight = _insight;
    igEventDispatcher *dispatcher = insight->_dispatcher;
    dispatcher->appendReceiverDependency(_kbReceiver, insight->_windowResizeReceiver);
    dispatcher->appendReceiver(_kbReceiver);
    igViewerSceneInfoManager *viewer = (igViewerSceneInfoManager *)_insight->getManagerByType(igViewerSceneInfoManager::getClassMeta());
    igHotKeyEventReceiver *hotKeys = viewer->_hotKeyReceiver;
    hotKeys->removeHotKey(igController::RIGHT_PAD_LEFT_BUTTON);
    hotKeys->removeHotKey(igController::START_BUTTON);
    hotKeys->removeHotKey(igController::SELECT_BUTTON);
    hotKeys->removeHotKey(igController::UPPER_LEFT_TRIGGER);
    hotKeys->removeHotKey(igController::UPPER_RIGHT_TRIGGER);
    hotKeys->removeHotKey(igController::LEFT_JOYSTICK_BUTTON);
    hotKeys->removeHotKey(igController::RIGHT_JOYSTICK_BUTTON);
    hotKeys->removeHotKey(igController::RIGHT_PAD_UP_BUTTON);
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

/* A controller's number holds its port in the lowest bit and its socket on the multitap above it: 0, 2, 4 and 6 are the four of a multitap
 * in port 1, 1 is a controller in port 2. */
enum { MULTITAP_SECOND = 2, SECOND_PORT = 1 };

/* Copies each controller's state into its player's record. Player 2 is the second controller of a multitap; the one in port 2 only takes
 * his place while none is connected there. A lost second controller is also marked through port 2's entry: its own is passed over. */
void bePadManager::update() {
    if (!_system->_isFrameSkip) {
        bool isSecondTaken = false;
        igControllerList *list = _insight->_dispatcher->_controllerManager->_controllers;
        for (int i = 0; i < list->getCount(); i++) {
            igController *pad = list->get(i);
            unsigned short id = pad->getId();
            bool connected = pad->getConnectionState();
            if (id == MULTITAP_SECOND) {
                if (!connected) continue;
                isSecondTaken = true;
            }
            if (id == SECOND_PORT) {
                if (isSecondTaken) continue;
                isSecondTaken = true;
                id = MULTITAP_SECOND;
            }
            if ((unsigned short)((unsigned)id >> 1) < MAX_PLAYERS) {
                bePadData *slot = _padList->get((unsigned short)((unsigned)id >> 1));
                slot->_isConnect = connected;
                if (connected) {
                    igVec2f stick;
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
    if (_isPadDisable) {
        return _padList->get(4);
    }
    if (player < 4) {
        return _padList->get(player);
    }
    return _padList->get(4);
}
}
}
