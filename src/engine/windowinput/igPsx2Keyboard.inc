/* What igUKbd.irx answers: the oldest of the reports it keeps, or an empty one. */
struct KeyboardReport {
    char locks;     /* the lamps: 1 num lock, 2 caps lock, 4 scroll lock */
    char keyCount;  /* the size of the USB report, 0 without a new one */
    char modifiers; /* a bit for each modifier key that is down */
    char keys[13];  /* the USB report's reserved byte, then the usage of each key that is down, 0 for the rest */
};

/* The keys of a USB keyboard (HID usage page 7). */
enum KeyUsage {
    USAGE_A = 4, USAGE_1 = 30, USAGE_9 = 38, USAGE_0 = 39, USAGE_RETURN = 40, USAGE_ESCAPE = 41, USAGE_BACKSPACE = 42,
    USAGE_TAB = 43, USAGE_SPACE = 44, USAGE_MINUS = 45, USAGE_EQUAL = 46, USAGE_LEFT_BRACKET = 47,
    USAGE_RIGHT_BRACKET = 48, USAGE_BACKSLASH = 49, USAGE_SEMICOLON = 51, USAGE_APOSTROPHE = 52, USAGE_TILDE = 53,
    USAGE_COMMA = 54, USAGE_PERIOD = 55, USAGE_SLASH = 56, USAGE_CAPS_LOCK = 57, USAGE_F1 = 58, USAGE_F12 = 69,
    USAGE_PRINT_SCREEN = 70, USAGE_SCROLL_LOCK = 71, USAGE_PAUSE = 72, USAGE_INSERT = 73, USAGE_HOME = 74,
    USAGE_PAGE_UP = 75, USAGE_DELETE = 76, USAGE_END = 77, USAGE_PAGE_DOWN = 78, USAGE_RIGHT_ARROW = 79,
    USAGE_LEFT_ARROW = 80, USAGE_DOWN_ARROW = 81, USAGE_UP_ARROW = 82, USAGE_NUM_LOCK = 83, USAGE_KEYPAD_DIVIDE = 84,
    USAGE_KEYPAD_MULTIPLY = 85, USAGE_KEYPAD_SUBTRACT = 86, USAGE_KEYPAD_ADD = 87, USAGE_KEYPAD_ENTER = 88,
    USAGE_KEYPAD_1 = 89, USAGE_KEYPAD_9 = 97, USAGE_KEYPAD_0 = 98, USAGE_KEYPAD_DECIMAL = 99, USAGE_APPLICATION = 101
};

/* The bits of the report's modifiers. */
enum ModifierBit {
    USB_LEFT_CTRL = 0x01,
    USB_LEFT_SHIFT = 0x02,
    USB_LEFT_ALT = 0x04,
    USB_LEFT_GUI = 0x08,
    USB_RIGHT_CTRL = 0x10,
    USB_RIGHT_SHIFT = 0x20,
    USB_RIGHT_ALT = 0x40,
    USB_RIGHT_GUI = 0x80
};

/* The module's RPC server, and the SIF command it sends when a keyboard comes or goes. */
enum { kKeyboardRpcId = 0x12113, kKeyboardConnectionCommand = 2, kKeyboardBufferSize = 16 };

namespace Gap {
namespace Display {

bool igPsx2Keyboard::_loadIRXs = true;
bool igPsx2Keyboard::_connected;

void igPsx2Keyboard::initDefaults()
{
    if (_loadIRXs) {
        if (igPsx2_LoadIopModule("usbd.irx", kIopModuleSony, 0, 0) != g_resultSuccess) {
            _irxGood = false;
            return;
        }
        if (igPsx2_LoadIopModule("igUKbd.irx", kIopModuleIntrinsic, 0, 0) != g_resultSuccess) {
            _irxGood = false;
            return;
        }
        _loadIRXs = false;
        DIntr();
        sceSifAddCmdHandler(kKeyboardConnectionCommand, connectionChanged, 0);
        EIntr();
    }
    if (_irxGood) {
        if (_connection->bind(kKeyboardRpcId) != g_resultSuccess) {
            _irxGood = false;
            return;
        }
    }
    _recvData = (char *)mallocAligned(kKeyboardBufferSize, 64);
    for (int i = 0; i < 4; i++)
        _keysDown[i] = 0;
    _modifiers = 0;
}

void igPsx2Keyboard::connectionChanged(void *packet, void *data)
{
    _connected = ((sceSifCmdHdr *)packet)->opt == 1;
}

/* Compares the keys of this report with those of the last and sends an event for each that changed. */
void igPsx2Keyboard::getEvents(igInterfaceManager *manager)
{
    if (!_irxGood || !_connected)
        return;
    ((KeyboardReport *)_recvData)->keyCount = 0;
    _connection->call(0, 0, 0, _recvData, kKeyboardBufferSize, false);
    KeyboardReport *report = (KeyboardReport *)_recvData;
    if (report->keyCount != 0) {
        int keysDown[4];
        for (int i = 0; i < 4; i++)
            keysDown[i] = 0;
        for (int i = 0; i < report->keyCount; i++) {
            int key = report->keys[i];
            if (key >= 0) {
                int word = key >> 5;
                keysDown[word] |= 1 << (key - (word << 5));
            }
        }
        /* matching construct: declared ahead, in this order; declared in the loops 22 words differ */
        int changed;
        int mask;
        int bit;
        int word;
        for (word = 0; word < 4; word++) {
            changed = _keysDown[word] ^ keysDown[word];
            if (changed != 0) {
                mask = 1;
                for (bit = 0; bit < 32 && changed != 0; bit++) {
                    if (changed & mask) {
                        if (mask & keysDown[word])
                            manager->keyDown(_attachedWindow, getKeyValue(report->modifiers, (word << 5) + bit, report->locks));
                        else
                            manager->keyUp(_attachedWindow, getKeyValue(report->modifiers, (word << 5) + bit, report->locks));
                        changed &= ~mask;
                    }
                    mask <<= 1;
                }
            }
        }
        char modifiersChanged = _modifiers ^ report->modifiers;
        if (modifiersChanged != 0) {
            sendModifierEvent(USB_LEFT_CTRL, modifiersChanged, report->modifiers, igKey::LEFT_CTRL, manager);
            sendModifierEvent(USB_LEFT_SHIFT, modifiersChanged, report->modifiers, igKey::LEFT_SHIFT, manager);
            sendModifierEvent(USB_LEFT_ALT, modifiersChanged, report->modifiers, igKey::LEFT_ALT, manager);
            sendModifierEvent(USB_LEFT_GUI, modifiersChanged, report->modifiers, igKey::LEFT_WINDOWSKEY, manager);
            sendModifierEvent(USB_RIGHT_CTRL, modifiersChanged, report->modifiers, igKey::RIGHT_CTRL, manager);
            sendModifierEvent(USB_RIGHT_SHIFT, modifiersChanged, report->modifiers, igKey::RIGHT_SHIFT, manager);
            sendModifierEvent(USB_RIGHT_ALT, modifiersChanged, report->modifiers, igKey::RIGHT_ALT, manager);
            sendModifierEvent((char)USB_RIGHT_GUI, modifiersChanged, report->modifiers, igKey::RIGHT_WINDOWSKEY, manager);
        }
        for (int i = 0; i < 4; i++)
            _keysDown[i] = keysDown[i];
        _modifiers = report->modifiers;
    }
}

void igPsx2Keyboard::sendModifierEvent(char modifier, char changed, char modifiers, igKey::KEY_VALUES key, igInterfaceManager *manager)
{
    if (changed & modifier) {
        if (modifiers & modifier)
            manager->keyDown(_attachedWindow, key);
        else
            manager->keyUp(_attachedWindow, key);
    }
}

/* The engine's code of a USB key. The modifiers and locks make no difference to it. */
igKey::KEY_VALUES igPsx2Keyboard::getKeyValue(char modifiers, char key, char locks)
{
    switch (key) {
    case USAGE_RETURN: return igKey::RETURN;
    case USAGE_ESCAPE: return igKey::ESCAPE;
    case USAGE_BACKSPACE: return igKey::BACKSPACE;
    case USAGE_TAB: return igKey::TAB;
    case USAGE_SPACE: return igKey::SPACE;
    case USAGE_MINUS: return igKey::MINUS;
    case USAGE_EQUAL: return igKey::EQUAL;
    case USAGE_LEFT_BRACKET: return igKey::LEFT_BRACKET;
    case USAGE_RIGHT_BRACKET: return igKey::RIGHT_BRACKET;
    case USAGE_BACKSLASH: return igKey::BACKSLASH;
    case USAGE_SEMICOLON: return igKey::SEMICOLON;
    case USAGE_TILDE: return igKey::TILDE;
    case USAGE_APOSTROPHE: return igKey::APOSTROPHE;
    case USAGE_COMMA: return igKey::COMMA;
    case USAGE_PERIOD: return igKey::DECIMAL;
    case USAGE_SLASH: return igKey::SLASH;
    case USAGE_CAPS_LOCK: return igKey::CAPS_LOCK;
    case USAGE_PRINT_SCREEN: return igKey::PRINT_SCREEN;
    case USAGE_SCROLL_LOCK: return igKey::SCROLL_LOCK;
    case USAGE_PAUSE: return igKey::BREAK;
    case USAGE_INSERT: return igKey::INSERT;
    case USAGE_HOME: return igKey::HOME;
    case USAGE_PAGE_UP: return igKey::PAGE_UP;
    case USAGE_DELETE: return igKey::DELETE_KEY;
    case USAGE_END: return igKey::END;
    case USAGE_PAGE_DOWN: return igKey::PAGE_DOWN;
    case USAGE_RIGHT_ARROW: return igKey::RIGHT_ARROW;
    case USAGE_LEFT_ARROW: return igKey::LEFT_ARROW;
    case USAGE_DOWN_ARROW: return igKey::DOWN_ARROW;
    case USAGE_UP_ARROW: return igKey::UP_ARROW;
    case USAGE_NUM_LOCK: return igKey::NUM_LOCK;
    case USAGE_KEYPAD_DIVIDE: return igKey::KEYPAD_DIVIDE;
    case USAGE_KEYPAD_MULTIPLY: return igKey::KEYPAD_MULTIPLY;
    case USAGE_KEYPAD_SUBTRACT: return igKey::KEYPAD_SUBTRACT;
    case USAGE_KEYPAD_ADD: return igKey::KEYPAD_ADD;
    case USAGE_KEYPAD_ENTER: return igKey::KEYPAD_ENTER;
    case USAGE_KEYPAD_DECIMAL: return igKey::KEYPAD_DECIMAL;
    case USAGE_APPLICATION: return igKey::CONTEXTMENU_WINDOWSKEY;
    }
    if (key < USAGE_1)
        return (igKey::KEY_VALUES)(key - USAGE_A + igKey::A);
    if (key < USAGE_0)
        return (igKey::KEY_VALUES)(key - USAGE_1 + igKey::KEYBOARD_1);
    if (key == USAGE_0)
        return igKey::KEYBOARD_0;
    if (key < USAGE_PRINT_SCREEN)
        return (igKey::KEY_VALUES)(key - USAGE_F1 + igKey::F1);
    if (key < USAGE_KEYPAD_0)
        return (igKey::KEY_VALUES)(key - USAGE_KEYPAD_1 + igKey::KEYPAD_1);
    if (key == USAGE_KEYPAD_0)
        return igKey::KEYPAD_0;
    return igKey::UNKNOWN;
}
}
}
