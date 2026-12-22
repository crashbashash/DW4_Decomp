#include "dw4/support/reflected.h"

namespace Gap {
namespace Bec {

void beKeyboardReceiver::userConstruct(int flag)
{
    igObject::userConstruct(flag);
}

void beKeyboardReceiver::userDestruct()
{
    igObject::userDestruct();
}

bool beKeyboardReceiver::keyEvent(Display::igKey::KEY_VALUES key, bool status)
{
    return false;
}
}
}
