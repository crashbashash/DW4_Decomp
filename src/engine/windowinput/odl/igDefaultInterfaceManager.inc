namespace Gap {
namespace Display {

igMetaObject *igDefaultInterfaceManager::_Meta;
igMetaField *igDefaultInterfaceManager::k_mouseMotionFunction;
igMetaField *igDefaultInterfaceManager::k_mouseButtonDownFunction;
igMetaField *igDefaultInterfaceManager::k_mouseButtonUpFunction;
igMetaField *igDefaultInterfaceManager::k_windowMoveFunction;
igMetaField *igDefaultInterfaceManager::k_windowResizeFunction;
igMetaField *igDefaultInterfaceManager::k_windowCloseFunction;
igMetaField *igDefaultInterfaceManager::k_controllerJoystickMotionFunction;
igMetaField *igDefaultInterfaceManager::k_controllerButtonDownFunction;
igMetaField *igDefaultInterfaceManager::k_controllerButtonUpFunction;
igMetaField *igDefaultInterfaceManager::k_controllerButtonPressureFunction;
igMetaField *igDefaultInterfaceManager::k_controllerConnectionFunction;
igMetaField *igDefaultInterfaceManager::k_controllerDisconnectionFunction;
igMetaField *igDefaultInterfaceManager::k_controllerSliderFunction;
igMetaField *igDefaultInterfaceManager::k_controllerPointOfViewFunction;
igMetaField *igDefaultInterfaceManager::k_keyDownFunction;
igMetaField *igDefaultInterfaceManager::k_keyUpFunction;

igMetaObject *igDefaultInterfaceManager::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igDefaultInterfaceManager::retrieveVTablePointer()
{
    igDefaultInterfaceManager temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igDefaultInterfaceManager::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igDefaultInterfaceManager::arkRegisterInternal()
{
    WindowInputLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igInterfaceManager::arkRegisterInternal,
        igInterfaceManager::getClassMeta,
        getClassMetaSafe,
        "igDefaultInterfaceManager",
        sizeof(igDefaultInterfaceManager),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        0
    );
}

void igDefaultInterfaceManager::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igRawRefMetaField::_instantiateFromPool, (FieldFactory)igRawRefMetaField::_instantiateFromPool, (FieldFactory)igRawRefMetaField::_instantiateFromPool, (FieldFactory)igRawRefMetaField::_instantiateFromPool, (FieldFactory)igRawRefMetaField::_instantiateFromPool, (FieldFactory)igRawRefMetaField::_instantiateFromPool, (FieldFactory)igRawRefMetaField::_instantiateFromPool, (FieldFactory)igRawRefMetaField::_instantiateFromPool, (FieldFactory)igRawRefMetaField::_instantiateFromPool, (FieldFactory)igRawRefMetaField::_instantiateFromPool, (FieldFactory)igRawRefMetaField::_instantiateFromPool, (FieldFactory)igRawRefMetaField::_instantiateFromPool, (FieldFactory)igRawRefMetaField::_instantiateFromPool, (FieldFactory)igRawRefMetaField::_instantiateFromPool, (FieldFactory)igRawRefMetaField::_instantiateFromPool, (FieldFactory)igRawRefMetaField::_instantiateFromPool };
    static const char *names[] = { "_mouseMotionFunction", "_mouseButtonDownFunction", "_mouseButtonUpFunction", "_windowMoveFunction", "_windowResizeFunction", "_windowCloseFunction", "_controllerJoystickMotionFunction", "_controllerButtonDownFunction", "_controllerButtonUpFunction", "_controllerButtonPressureFunction", "_controllerConnectionFunction", "_controllerDisconnectionFunction", "_controllerSliderFunction", "_controllerPointOfViewFunction", "_keyDownFunction", "_keyUpFunction" };
    static igMetaField **enumStorage[] = { &k_mouseMotionFunction, &k_mouseButtonDownFunction, &k_mouseButtonUpFunction, &k_windowMoveFunction, &k_windowResizeFunction, &k_windowCloseFunction, &k_controllerJoystickMotionFunction, &k_controllerButtonDownFunction, &k_controllerButtonUpFunction, &k_controllerButtonPressureFunction, &k_controllerConnectionFunction, &k_controllerDisconnectionFunction, &k_controllerSliderFunction, &k_controllerPointOfViewFunction, &k_keyDownFunction, &k_keyUpFunction };
    static int offsets[] = { 12, 16, 20, 24, 28, 32, 36, 40, 44, 48, 52, 56, 60, 64, 68, 72 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 16);
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}
