static const char *g_igPsx2Controller_controllerPhaseNames[] = {
    "SET_TYPE", "SET_ANALOG_SWITCH", "WAIT_SET_ANALOG_SWITCH", "SET_ACTUATORS",
    "WAIT_SET_ACTUATORS", "SET_PRESSURE_BUTTONS", "WAIT_SET_PRESSURE_BUTTONS", "GET_DATA",
};

static int g_igPsx2Controller_controllerPhaseValues[] = {
    0, 1, 2, 3, 4, 5, 6, 7,
};

Gap::Core::igMetaEnum *g_igPsx2Controller_controllerPhaseMetaEnum;

namespace Gap {
namespace Display {

igMetaEnum *igPsx2Controller::getControllerPhaseMetaEnum()
{
    if (g_igPsx2Controller_controllerPhaseMetaEnum == 0) {
        g_igPsx2Controller_controllerPhaseMetaEnum = Gap::Core::igMetaEnum::createMetaEnum("ControllerPhase",
            g_igPsx2Controller_controllerPhaseNames, g_igPsx2Controller_controllerPhaseValues, 8);
    }
    return g_igPsx2Controller_controllerPhaseMetaEnum;
}

igMetaObject *igPsx2Controller::_Meta;
igMetaField *igPsx2Controller::k_id;
igMetaField *igPsx2Controller::k_curr_id;
igMetaField *igPsx2Controller::k_term_id;
igMetaField *igPsx2Controller::k_buttonCount;
igMetaField *igPsx2Controller::k_joyCount;
igMetaField *igPsx2Controller::k_attachedWindow;
igMetaField *igPsx2Controller::k_x;
igMetaField *igPsx2Controller::k_y;
igMetaField *igPsx2Controller::k_connected;
igMetaField *igPsx2Controller::k_type;
igMetaField *igPsx2Controller::k_slot;
igMetaField *igPsx2Controller::k_port;
igMetaField *igPsx2Controller::k_buttonState;
igMetaField *igPsx2Controller::k_dmaBuffer;
igMetaField *igPsx2Controller::k_oldJoyX;
igMetaField *igPsx2Controller::k_oldJoyY;
igMetaField *igPsx2Controller::k_analogState;
igMetaField *igPsx2Controller::k_lockState;
igMetaField *igPsx2Controller::k_usePressure;
igMetaField *igPsx2Controller::k_hasPressure;
igMetaField *igPsx2Controller::k_phase;
igMetaField *igPsx2Controller::k_reseting;
igMetaField *igPsx2Controller::k_userReset;
igMetaField *igPsx2Controller::k_userResetAnalogOnly;

igPsx2Controller *igPsx2Controller::_instantiateFromPool(igMemoryPoolView *pool)
{
    arkRegister();
    return (igPsx2Controller *)igMetaObject_CreateInstance(_Meta, pool);
}

igMetaObject *igPsx2Controller::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igPsx2Controller::retrieveVTablePointer()
{
    igPsx2Controller temporary;
    return *(void **)(((char *)&temporary) + g_objectSystem->vtableProbeOffset);
}

void igPsx2Controller::arkRegister()
{
    igMetaObject_RunStaticInit(arkRegisterInternal);
}

CallbackArray *igPsx2Controller::arkRegisterInternal()
{
    static igMetaObjectCallback regFunctions[] = { Gap::Display::igWindow::arkRegister, 0 };

    WindowInputLibrary_MarkRegistered();
    return igMetaObject_RegisterClass(
        false,
        &_Meta,
        Gap::Display::igController::arkRegisterInternal,
        Gap::Display::igController::getClassMeta,
        (igMetaObjectCallback)getClassMetaSafe,
        "igPsx2Controller",
        sizeof(igPsx2Controller),
        (igMetaObjectGetVTableFunction)retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void igPsx2Controller::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)Gap::Core::igUnsignedShortMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igUnsignedShortMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igUnsignedShortMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igIntMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igUnsignedShortMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igFloatArrayMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igFloatArrayMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igBoolMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igEnumMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igIntMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igIntMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igUnsignedShortMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igRawRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igUnsignedCharArrayMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igUnsignedCharArrayMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igBoolMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igBoolMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igBoolMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igBoolMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igEnumMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igBoolMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igBoolMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igBoolMetaField::_instantiateFromPool };
    static const char *names[] = { "_id", "_curr_id", "_term_id", "_buttonCount", "_joyCount", "_attachedWindow", "_x", "_y", "_connected", "_type", "_slot", "_port", "_buttonState", "_dmaBuffer", "_oldJoyX", "_oldJoyY", "_analogState", "_lockState", "_usePressure", "_hasPressure", "_phase", "_reseting", "_userReset", "_userResetAnalogOnly" };
    static igMetaField **enumStorage[] = { &k_id, &k_curr_id, &k_term_id, &k_buttonCount, &k_joyCount, &k_attachedWindow, &k_x, &k_y, &k_connected, &k_type, &k_slot, &k_port, &k_buttonState, &k_dmaBuffer, &k_oldJoyX, &k_oldJoyY, &k_analogState, &k_lockState, &k_usePressure, &k_hasPressure, &k_phase, &k_reseting, &k_userReset, &k_userResetAnalogOnly };
    static int offsets[] = { 16, 18, 20, 24, 28, 32, 36, 44, 52, 56, 60, 64, 68, 72, 76, 78, 80, 81, 82, 83, 84, 88, 89, 90 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = igMetaObject_GetFieldCount(metaObject);

    igMetaObject_CreateFields(metaObject, instFuncs, 24);
    {
        igIntMetaField *metaField = (igIntMetaField *)igMetaObject_GetFieldAt(metaObject, start + 3);
        metaField->setDefault(16);
    }
    {
        igUnsignedShortMetaField *metaField = (igUnsignedShortMetaField *)igMetaObject_GetFieldAt(metaObject, start + 4);
        metaField->setDefault(2);
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 5);
        metaField->_metaObject = (int)Gap::Display::igWindow::getClassTypeLazy();
    }
    {
        igFloatArrayMetaField *metaField = (igFloatArrayMetaField *)igMetaObject_GetFieldAt(metaObject, start + 6);
        metaField->_num = 2;
    }
    {
        igFloatArrayMetaField *metaField = (igFloatArrayMetaField *)igMetaObject_GetFieldAt(metaObject, start + 7);
        metaField->_num = 2;
    }
    {
        igEnumMetaField *metaField = (igEnumMetaField *)igMetaObject_GetFieldAt(metaObject, start + 9);
        metaField->setDefault(1);
        *(void (**)())&metaField->_getMetaEnumFunction = (void (*)())igMetaEnum_GetEmpty;
    }
    {
        igUnsignedShortMetaField *metaField = (igUnsignedShortMetaField *)igMetaObject_GetFieldAt(metaObject, start + 12);
        metaField->setDefault(65535);
    }
    {
        igUnsignedCharArrayMetaField *metaField = (igUnsignedCharArrayMetaField *)igMetaObject_GetFieldAt(metaObject, start + 14);
        metaField->_num = 2;
    }
    {
        igUnsignedCharArrayMetaField *metaField = (igUnsignedCharArrayMetaField *)igMetaObject_GetFieldAt(metaObject, start + 15);
        metaField->_num = 2;
    }
    {
        igBoolMetaField *metaField = (igBoolMetaField *)igMetaObject_GetFieldAt(metaObject, start + 16);
        metaField->setDefault(1);
    }
    {
        igBoolMetaField *metaField = (igBoolMetaField *)igMetaObject_GetFieldAt(metaObject, start + 17);
        metaField->setDefault(1);
    }
    {
        igBoolMetaField *metaField = (igBoolMetaField *)igMetaObject_GetFieldAt(metaObject, start + 18);
        metaField->setDefault(1);
    }
    {
        igEnumMetaField *metaField = (igEnumMetaField *)igMetaObject_GetFieldAt(metaObject, start + 20);
        metaField->setDefault(0);
        *(void (**)())&metaField->_getMetaEnumFunction = (void (*)())Gap::Display::igPsx2Controller::getControllerPhaseMetaEnum;
    }
    {
        igBoolMetaField *metaField = (igBoolMetaField *)igMetaObject_GetFieldAt(metaObject, start + 21);
        metaField->setDefault(1);
    }
    igMetaObject_NameFields(metaObject, names, enumStorage, offsets, start);
}
}
}
