#ifndef DW4_GUI_IGHOTKEYBINDING_H
#define DW4_GUI_IGHOTKEYBINDING_H

#include "dw4/core/igObject.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/gui/igAction.h"
#include "dw4/windowinput/igController.h"
#include "dw4/windowinput/igInputEnums.h"

namespace Gap {
namespace Gui {
/* A key or a button, and the action it is bound to. 20 bytes. */
class igHotKeyBinding : public igObject {
public:
    Display::igKey::KEY_VALUES _key;               /* +8 */
    igController::BUTTONS _button;                 /* +12 */
    igSmartPointer<igAction> _action;              /* +16 */
    IG_OBJECT_DEFINE(igHotKeyBinding)
    static igMetaField *k_key;
    static igMetaField *k_button;
    static igMetaField *k_action;
};
}
}

#endif
