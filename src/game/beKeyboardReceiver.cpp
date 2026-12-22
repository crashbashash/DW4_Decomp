#include "dw4/game/beKeyboardReceiver.h"

namespace Gap {
namespace Bec {

void beKeyboardReceiver::userInstantiate(bool fromPersistentObject)
{
    igObject::userInstantiate(fromPersistentObject);
}

void beKeyboardReceiver::userRelease()
{
    igObject::userRelease();
}

bool beKeyboardReceiver::keyEvent(Display::igKey::KEY_VALUES key, bool status)
{
    return false;
}
}
}
