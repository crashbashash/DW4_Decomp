namespace Gap {
namespace Gui {

void igHotKeyEventReceiver::appendHotKey(Display::igKey::KEY_VALUES key, igAction *action)
{
    appendHotKey(key, Display::igController::MAX_BUTTONS, action);
}

void igHotKeyEventReceiver::appendHotKey(Display::igController::BUTTONS button, igAction *action)
{
    appendHotKey(Display::igKey::UNKNOWN, button, action);
}

void igHotKeyEventReceiver::appendHotKey(Display::igKey::KEY_VALUES key, Display::igController::BUTTONS button, igAction *action)
{
    igSmartPointer<igHotKeyBinding> binding = igHotKeyBinding::_instantiateRefFromPool(getMemoryPool());
    binding->_key = key;
    binding->_button = button;
    binding->_action = action;
    _hotKeyList->append(binding);
}

void igHotKeyEventReceiver::removeHotKey(Display::igController::BUTTONS button)
{
    for (int i = _hotKeyList->getCount() - 1; i >= 0; i--) {
        igHotKeyBinding *binding = _hotKeyList->get(i);
        if (binding->_button == button) {
            if (binding->_key == Display::igKey::UNKNOWN)
                _hotKeyList->remove(i);
            else
                binding->_button = Display::igController::MAX_BUTTONS;
        }
    }
}

bool igHotKeyEventReceiver::keyEvent(Display::igKey::KEY_VALUES key, bool status)
{
    if (!status)
        return false;
    int count = _hotKeyList->getCount();
    for (int i = 0; i < count; i++) {
        igHotKeyBinding *binding = _hotKeyList->get(i);
        if (binding->_key == key) {
            binding->_action->doIt();
            return true;
        }
    }
    return false;
}

bool igHotKeyEventReceiver::controllerButtonEvent(int controllerNum, Display::igController::BUTTONS button, bool status)
{
    if (!status)
        return false;
    int count = _hotKeyList->getCount();
    for (int i = 0; i < count; i++) {
        igHotKeyBinding *binding = _hotKeyList->get(i);
        if (binding->_button == button) {
            binding->_action->doIt();
            return true;
        }
    }
    return false;
}
}
}
