#ifndef DW4_GUI_IGHOTKEYEVENTRECEIVER_H
#define DW4_GUI_IGHOTKEYEVENTRECEIVER_H

#include "dw4/gui/igEventReceiver.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/gui/igHotKeyBindingList.h"
#include "dw4/windowinput/igController.h"
#include "dw4/windowinput/igInputEnums.h"

namespace Gap {
namespace Gui {
/* Does the action of a key or a button that is pressed. 12 bytes. */
class igHotKeyEventReceiver : public igEventReceiver {
public:
    igSmartPointer<igHotKeyBindingList> _hotKeyList; /* +8 */
    IG_OBJECT_DEFINE(igHotKeyEventReceiver)
private:
    static igMetaField *k_hotKeyList;
public:
    void appendHotKey(Display::igKey::KEY_VALUES key, igAction *action);
    void appendHotKey(Display::igController::BUTTONS button, igAction *action);
    void appendHotKey(Display::igKey::KEY_VALUES key, Display::igController::BUTTONS button, igAction *action);
    void removeHotKey(Display::igController::BUTTONS button);
    virtual bool keyEvent(Display::igKey::KEY_VALUES key, bool status);
    virtual bool controllerButtonEvent(int controllerNum, Display::igController::BUTTONS button, bool status);
};
}
}

#endif
