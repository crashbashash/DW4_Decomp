#ifndef DW4_GAME_BEKEYBOARDRECEIVER_H
#define DW4_GAME_BEKEYBOARDRECEIVER_H

#include "dw4/gui/igEventReceiver.h"
#include "dw4/core/igBoolList.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/windowinput/igInputEnums.h"

namespace Gap {
namespace Bec {
/* 12 bytes */
class beKeyboardReceiver : public igEventReceiver {
public:
    igSmartPointer<igBoolList> _keyboard;          /* +8 */
    IG_OBJECT_DEFINE(beKeyboardReceiver)
    static igMetaField *k_keyboard;
    virtual void userInstantiate(bool fromPersistentObject);
    virtual void userRelease();
    virtual bool keyEvent(Display::igKey::KEY_VALUES key, bool status);
};
}
}

#endif
