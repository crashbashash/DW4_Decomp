static const char *g_igInterfaceManager_keyValuesNames[] = {
    "UNKNOWN", "BACKSPACE", "TAB", "RETURN",
    "CAPS_LOCK", "ESCAPE", "SPACE", "APOSTROPHE",
    "TILDE", "COMMA", "MINUS", "DECIMAL",
    "SLASH", "SEMICOLON", "EQUAL", "LEFT_BRACKET",
    "BACKSLASH", "RIGHT_BRACKET", "KEYBOARD_0", "KEYBOARD_1",
    "KEYBOARD_2", "KEYBOARD_3", "KEYBOARD_4", "KEYBOARD_5",
    "KEYBOARD_6", "KEYBOARD_7", "KEYBOARD_8", "KEYBOARD_9",
    "A", "B", "C", "D",
    "E", "F", "G", "H",
    "I", "J", "K", "L",
    "M", "N", "O", "P",
    "Q", "R", "S", "T",
    "U", "V", "W", "X",
    "Y", "Z", "LEFT_ARROW", "UP_ARROW",
    "RIGHT_ARROW", "DOWN_ARROW", "INSERT", "DELETE_KEY",
    "HOME", "END", "PAGE_UP", "PAGE_DOWN",
    "KEYPAD_0", "KEYPAD_1", "KEYPAD_2", "KEYPAD_3",
    "KEYPAD_4", "KEYPAD_5", "KEYPAD_6", "KEYPAD_7",
    "KEYPAD_8", "KEYPAD_9", "KEYPAD_DECIMAL", "KEYPAD_ENTER",
    "KEYPAD_ADD", "KEYPAD_SUBTRACT", "KEYPAD_MULTIPLY", "KEYPAD_DIVIDE",
    "F1", "F2", "F3", "F4",
    "F5", "F6", "F7", "F8",
    "F9", "F10", "F11", "F12",
    "NUM_LOCK", "PRINT_SCREEN", "SCROLL_LOCK", "BREAK",
    "LEFT_ALT", "RIGHT_ALT", "LEFT_SHIFT", "RIGHT_SHIFT",
    "LEFT_CTRL", "RIGHT_CTRL", "LEFT_WINDOWSKEY", "RIGHT_WINDOWSKEY",
    "CONTEXTMENU_WINDOWSKEY",
};

static int g_igInterfaceManager_keyValuesValues[] = {
    0, 8, 9, 0xd, 0x14, 0x1b, ' ', '\'',
    '`', ',', '-', '.', '/', ';', '=', '[',
    '\\', ']', '0', '1', '2', '3', '4', '5',
    '6', '7', '8', '9', 'A', 'B', 'C', 'D',
    'E', 'F', 'G', 'H', 'I', 'J', 'K', 'L',
    'M', 'N', 'O', 'P', 'Q', 'R', 'S', 'T',
    'U', 'V', 'W', 'X', 'Y', 'Z', 0x80, 0x81,
    0x82, 0x83, 0x84, 0x85, 0x86, 0x87, 0x88, 0x89,
    0x90, 0x91, 0x92, 0x93, 0x94, 0x95, 0x96, 0x97,
    0x98, 0x99, 0x9a, 0x9b, 0x9c, 0x9d, 0x9e, 0x9f,
    0xac, 0xad, 0xae, 0xaf, 0xb0, 0xb1, 0xb2, 0xb3,
    0xb4, 0xb5, 0xb6, 0xb7, 0xb8, 0xb9, 0xba, 0xbb,
    0xc8, 0xc9, 0xca, 0xcb, 0xcc, 0xcd, 0xce, 0xcf,
    0xd0,
};

Gap::Core::igMetaEnum *g_igInterfaceManager_keyValuesMetaEnum;

namespace Gap {
namespace Display {

igMetaEnum *igInterfaceManager::getKEY_VALUESMetaEnum()
{
    if (g_igInterfaceManager_keyValuesMetaEnum == 0) {
        g_igInterfaceManager_keyValuesMetaEnum = Gap::Core::igMetaEnum::createMetaEnum("KEY_VALUES",
            g_igInterfaceManager_keyValuesNames, g_igInterfaceManager_keyValuesValues, 105);
    }
    return g_igInterfaceManager_keyValuesMetaEnum;
}

igMetaObject *igInterfaceManager::_Meta;
igMetaField *igInterfaceManager::k_devices;

igMetaObject *igInterfaceManager::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void igInterfaceManager::arkRegister()
{
    igMetaObject_RunStaticInit(arkRegisterInternal);
}

CallbackArray *igInterfaceManager::arkRegisterInternal()
{
    static igMetaObjectCallback regFunctions[] = { Gap::Display::igEventProducerList::arkRegister, 0 };

    WindowInputLibrary_MarkRegistered();
    return igMetaObject_RegisterClass(
        true,
        &_Meta,
        Gap::Core::igObject::arkRegisterInternal,
        Gap::Core::igObject::getClassMeta,
        (igMetaObjectCallback)getClassMetaSafe,
        "igInterfaceManager",
        sizeof(igInterfaceManager),
        0,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void igInterfaceManager::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool };
    static const char *names[] = { "_devices" };
    static igMetaField **enumStorage[] = { &k_devices };
    static int offsets[] = { 8 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = igMetaObject_GetFieldCount(metaObject);

    igMetaObject_CreateFields(metaObject, instFuncs, 1);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 0);
        metaField->_metaObject = (int)Gap::Display::igEventProducerList::getClassTypeLazy();
        metaField->_construct = 1;
    }
    igMetaObject_NameFields(metaObject, names, enumStorage, offsets, start);
    *(void (**)())&_Meta->_abstractProxy = (void (*)())Gap::Display::igDefaultInterfaceManager::getClassMetaSafe;
}
}
}
