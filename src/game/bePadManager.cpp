#include "dw4/support/reflected.h"
#include "dw4/maths/igMath.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/core/igobject_release.h"
#include "dw4/game/bePadManager.h"
#include "dw4/game/bePadData.h"
#include "dw4/game/beSystem.h"
#include "dw4/core/igDataLists.h"
#include "dw4/insight/igInsightCore.h"
#include "dw4/core/igMemoryPoolContext.h"
#include "dw4/core/igObject.h"
#include "dw4/viewer/igViewerSceneInfoManager.h"

extern "C" int bePadManager_AddInfo(void);
extern "C" void bePadManager_RemoveAllInfo(void);
extern "C" igMetaObject *bePadManager_GetMeta(void);
extern "C" void bePadManager_Activate(bePadManager *self, int unusedArg);
extern "C" void bePadManager_Deactivate(bePadManager *self, int unusedArg);
extern "C" void bePadManager_Start(bePadManager *self);
extern "C" void bePadManager_Stop(bePadManager *self);
extern "C" void bePadManager_Update(bePadManager *self);

/* Hands the object to the insight core's helper igInsightCore_AddToScheduler, which asks the scheduler at +12 of
 * the insight object (_insight) whether it already has the object (scheduler slot 26) and, if not,
 * calls scheduler slot 24 with it. Same body as beMessenger slot 21. The second argument is
 * unused. */
void bePadManager_Activate(bePadManager *self, int unusedArg)
{
    ((Gap::Insight::igInsightCore *)self->_insight)->schedule((Gap::Insight::igInfoManager *)self);
}

/* Counterpart of slot 21 through igInsightCore_RemoveFromScheduler, which calls scheduler slot 25 with the object only
 * when scheduler slot 26 reports it present. Same body as beMessenger slot 22. The second argument
 * is unused. */
void bePadManager_Deactivate(bePadManager *self, int unusedArg)
{
    ((Gap::Insight::igInsightCore *)self->_insight)->unschedule((Gap::Insight::igInfoManager *)self);
}

void bePadManager_Start(bePadManager *self) {
    igObject *system = (igObject *)((Gap::Insight::igInsightCore *)self->_insight)->getManagerByType(g_beSystem_metaObject);
    if (system != 0) system->_refCount = system->_refCount + 1;
    {
        igObject *old = (igObject *)self->_system;
        IG_OBJECT_RELEASE(old);
    }
    self->_system = (int)system;
    for (int i = 0; i < 5; i++) {
        igMemoryPoolView *ownerAllocator = (igMemoryPoolView *)((Gap::Core::igObject *)self)->getMemoryPool();
        igSmartPointer<igObject> padData((igObject *)Gap::Bec::bePadData::_instantiateFromPool(g_useOwnerAllocator != 0 ? ownerAllocator : Memory_GetAllocatorBySelector(kIGMemoryPoolHandleUser0)));
        ((Gap::Core::igObjectList *)self->_padList)->append((Gap::Core::igObject *)padData.p);
    }
    igInsightCore *insight = (igInsightCore *)self->_insight;
    int dispatcher = insight->_dispatcher;
    ((Gap::Gui::igEventDispatcher *)dispatcher)->appendReceiverDependency((Gap::Gui::igEventReceiver *)self->_kbReceiver, (Gap::Gui::igEventReceiver *)insight->_windowResizeReceiver);
    ((Gap::Gui::igEventDispatcher *)dispatcher)->appendReceiver((Gap::Gui::igEventReceiver *)self->_kbReceiver);
    igViewerSceneInfoManager *viewer = (igViewerSceneInfoManager *)((Gap::Insight::igInsightCore *)self->_insight)->getManagerByType(Gap::Viewer::igViewerSceneInfoManager::getClassMeta());
    int hotKeys = viewer->_hotKeyReceiver;
    ((Gap::Gui::igHotKeyEventReceiver *)hotKeys)->removeHotKey(Gap::Display::igController::BUTTON_15);
    ((Gap::Gui::igHotKeyEventReceiver *)hotKeys)->removeHotKey(Gap::Display::igController::BUTTON_3);
    ((Gap::Gui::igHotKeyEventReceiver *)hotKeys)->removeHotKey(Gap::Display::igController::BUTTON_0);
    ((Gap::Gui::igHotKeyEventReceiver *)hotKeys)->removeHotKey(Gap::Display::igController::BUTTON_10);
    ((Gap::Gui::igHotKeyEventReceiver *)hotKeys)->removeHotKey(Gap::Display::igController::BUTTON_11);
    ((Gap::Gui::igHotKeyEventReceiver *)hotKeys)->removeHotKey(Gap::Display::igController::BUTTON_1);
    ((Gap::Gui::igHotKeyEventReceiver *)hotKeys)->removeHotKey(Gap::Display::igController::BUTTON_2);
    ((Gap::Gui::igHotKeyEventReceiver *)hotKeys)->removeHotKey(Gap::Display::igController::BUTTON_12);
    ((Gap::Viewer::igViewerSceneInfoManager *)viewer)->toggleGuiVisibility();
}

void bePadManager_Stop(bePadManager *self) {
    igInsightCore *insight;
    int dispatcher;

    insight = (igInsightCore *)self->_insight;
    dispatcher = insight->_dispatcher;
    ((Gap::Gui::igEventDispatcher *)dispatcher)->removeReceiverDependency((Gap::Gui::igEventReceiver *)self->_kbReceiver, (Gap::Gui::igEventReceiver *)insight->_windowResizeReceiver);
    ((Gap::Gui::igEventDispatcher *)dispatcher)->removeReceiver((Gap::Gui::igEventReceiver *)self->_kbReceiver);
}

int bePadManager_AddInfo(void) {
    return 0;
}

void bePadManager_RemoveAllInfo(void)
{
}

void bePadManager_Update(bePadManager *self) {
    int connected;
    bool keyboardTaken;
    int i;
    unsigned short id;
    igControllerList *list;
    Gap::Display::igController *pad;
    bePadData *slot;
    igVec2f stick;
    if (((beSystem *)self->_system)->_isFrameSkip == 0) {
        keyboardTaken = false;
        list = (igControllerList *)((igControllerManager *)((igEventDispatcher *)((igInsightCore *)self->_insight)->_dispatcher)->_controllerManager)->_controllers;
        for (i = 0; i < list->_count; i++) {
            pad = ((Gap::Display::igController **)list->_data)[i];
            id = pad->getId();
            connected = (unsigned char)pad->getConnectionState();
            if (id == 2) {
                if (connected == 0) continue;
                keyboardTaken = true;
            }
            if (id == 1) {
                if (keyboardTaken) continue;
                keyboardTaken = true;
                id = 2;
            }
            if ((unsigned short)((unsigned)id >> 1) < 4) {
                bePadDataList *pads = (bePadDataList *)self->_padList;
                slot = ((bePadData **)pads->_data)[(unsigned short)((unsigned)id >> 1)];
                slot->_isConnect = connected;
                if (connected != 0) {
                    pad->getJoystick(0, &stick[0], &stick[1]);
                    bePadData_UpdateLeftStick(slot, stick);
                    pad->getJoystick(1, &stick[0], &stick[1]);
                    bePadData_UpdateRightStick(slot, stick);
                    bePadData_UpdateButtons(slot, pad->getButtonsState());
                } else {
                    bePadData_UpdateLeftStick(slot, igVec2f(0.0f, 0.0f));
                    bePadData_UpdateRightStick(slot, igVec2f(0.0f, 0.0f));
                    bePadData_UpdateButtons(slot, 0);
                }
            }
        }
    }
}

/* _padList is a bePadDataList whose backing array (_data) holds the pad record pointers */
bePadData *bePadManager_GetPadForPlayer(bePadManager *self, int player) {
    if (self->_isPadDisable != 0) {
        return *(bePadData **)(((bePadDataList *)self->_padList)->_data + 16);
    }
    if (player < 4) {
        return *(bePadData **)(((bePadDataList *)self->_padList)->_data + (player * 4));
    }
    return *(bePadData **)(((bePadDataList *)self->_padList)->_data + 16);
}

igMetaObject *bePadManager_GetMeta(void)
{
    return g_bePadManager_metaObject;
}
