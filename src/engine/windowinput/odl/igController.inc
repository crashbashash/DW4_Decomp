static const char *g_igController_buttonsNames[] = {
    "BUTTON_0", "SELECT_BUTTON", "BUTTON_1", "LEFT_JOYSTICK_BUTTON",
    "BUTTON_2", "RIGHT_JOYSTICK_BUTTON", "BUTTON_3", "START_BUTTON",
    "BUTTON_4", "LEFT_PAD_UP_BUTTON", "BUTTON_5", "LEFT_PAD_RIGHT_BUTTON",
    "BUTTON_6", "LEFT_PAD_DOWN_BUTTON", "BUTTON_7", "LEFT_PAD_LEFT_BUTTON",
    "BUTTON_8", "LOWER_LEFT_TRIGGER", "BUTTON_9", "LOWER_RIGHT_TRIGGER",
    "BUTTON_10", "UPPER_LEFT_TRIGGER", "BUTTON_11", "UPPER_RIGHT_TRIGGER",
    "BUTTON_12", "RIGHT_PAD_UP_BUTTON", "BUTTON_13", "RIGHT_PAD_RIGHT_BUTTON",
    "BUTTON_14", "RIGHT_PAD_DOWN_BUTTON", "BUTTON_15", "RIGHT_PAD_LEFT_BUTTON",
    "BUTTON_16", "BUTTON_17", "BUTTON_18", "BUTTON_19",
    "BUTTON_20", "BUTTON_21", "BUTTON_22", "BUTTON_23",
    "BUTTON_24", "BUTTON_25", "BUTTON_26", "BUTTON_27",
    "BUTTON_28", "BUTTON_29", "BUTTON_30", "BUTTON_31",
    "MAX_BUTTONS",
};

static int g_igController_buttonsValues[] = {
    0, 0, 1, 1, 2, 2, 3, 3,
    4, 4, 5, 5, 6, 6, 7, 7,
    8, 8, 9, 9, 0xa, 0xa, 0xb, 0xb,
    0xc, 0xc, 0xd, 0xd, 0xe, 0xe, 0xf, 0xf,
    0x10, 0x11, 0x12, 0x13, 0x14, 0x15, 0x16, 0x17,
    0x18, 0x19, 0x1a, 0x1b, 0x1c, 0x1d, 0x1e, 0x1f,
    0x20,
};

Gap::Core::igMetaEnum *g_igController_buttonsMetaEnum;

namespace Gap {
namespace Display {

igMetaEnum *igController::getBUTTONSMetaEnum()
{
    if (g_igController_buttonsMetaEnum == 0) {
        g_igController_buttonsMetaEnum = Gap::Core::igMetaEnum::createMetaEnum("BUTTONS",
            g_igController_buttonsNames, g_igController_buttonsValues, 49);
    }
    return g_igController_buttonsMetaEnum;
}

igMetaObject *igController::_Meta;
igMetaField *igController::k_buttonMap;
igMetaField *igController::k_isMapped;

igMetaObject *igController::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void igController::arkRegister()
{
    igMetaObject_RunStaticInit(arkRegisterInternal);
}

CallbackArray *igController::arkRegisterInternal()
{
    WindowInputLibrary_MarkRegistered();
    return igMetaObject_RegisterClass(
        true,
        &_Meta,
        Gap::Display::igEventProducer::arkRegisterInternal,
        Gap::Display::igEventProducer::getClassMeta,
        (igMetaObjectCallback)getClassMetaSafe,
        "igController",
        sizeof(igController),
        0,
        &arkRegisterInitialize,
        0,
        0
    );
}

void igController::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)Gap::Core::igMemoryRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igBoolMetaField::_instantiateFromPool };
    static const char *names[] = { "_buttonMap", "_isMapped" };
    static igMetaField **enumStorage[] = { &k_buttonMap, &k_isMapped };
    static int offsets[] = { 8, 12 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = igMetaObject_GetFieldCount(metaObject);

    igMetaObject_CreateFields(metaObject, instFuncs, 2);
    {
        igMemoryRefMetaField *metaField = (igMemoryRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 0);
        metaField->_memType = (int)Gap::Core::igIntMetaField::getMetaField();
        metaField->_destruct = 1;
        metaField->_releaseOnCopy = 1;
        metaField->_releaseOnReset = 1;
    }
    igMetaObject_NameFields(metaObject, names, enumStorage, offsets, start);
    *(void (**)())&_Meta->_abstractProxy = (void (*)())Gap::Display::igPsx2Controller::getClassMetaSafe;
}
}
}
