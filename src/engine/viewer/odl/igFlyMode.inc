namespace Gap {
namespace Viewer {

igMetaObject *igFlyMode::_Meta;
igMetaField *igFlyMode::k_moveDirection;
igMetaField *igFlyMode::k_joystickT;
igMetaField *igFlyMode::k_joystickR;
igMetaField *igFlyMode::k_lastTranslation;
igMetaField *igFlyMode::k_lastRotation;
igMetaField *igFlyMode::k_speed;
igMetaField *igFlyMode::k_aiming;
igMetaField *igFlyMode::k_window;
igMetaField *igFlyMode::k_mousePos;
igMetaField *igFlyMode::k_lastAim;
igMetaField *igFlyMode::k_lastAimValid;

igFlyMode *igFlyMode::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (igFlyMode *)_Meta->createInstance(pool);
}

igMetaObject *igFlyMode::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igFlyMode::retrieveVTablePointer()
{
    igFlyMode temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igFlyMode::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igFlyMode::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igWindow::arkRegister, 0 };

    ViewerLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igViewMode::arkRegisterInternal,
        igViewMode::getClassMeta,
        getClassMetaSafe,
        "igFlyMode",
        sizeof(igFlyMode),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void igFlyMode::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igVec3fMetaField::_instantiateFromPool, (FieldFactory)igVec3fMetaField::_instantiateFromPool, (FieldFactory)igVec2fMetaField::_instantiateFromPool, (FieldFactory)igVec3fMetaField::_instantiateFromPool, (FieldFactory)igVec2fMetaField::_instantiateFromPool, (FieldFactory)igFloatMetaField::_instantiateFromPool, (FieldFactory)igBoolMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igVec2fMetaField::_instantiateFromPool, (FieldFactory)igVec2fMetaField::_instantiateFromPool, (FieldFactory)igBoolMetaField::_instantiateFromPool };
    static const char *names[] = { "_moveDirection", "_joystickT", "_joystickR", "_lastTranslation", "_lastRotation", "_speed", "_aiming", "_window", "_mousePos", "_lastAim", "_lastAimValid" };
    static igMetaField **enumStorage[] = { &k_moveDirection, &k_joystickT, &k_joystickR, &k_lastTranslation, &k_lastRotation, &k_speed, &k_aiming, &k_window, &k_mousePos, &k_lastAim, &k_lastAimValid };
    static int offsets[] = { 76, 88, 100, 108, 120, 128, 132, 136, 140, 148, 156 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 11);
    {
        igVec3fMetaField *metaField = (igVec3fMetaField *)metaObject->getIndexedMetaField(start + 0);
        metaField->setDefault(igVec3f(0.0f, 0.0f, 0.0f));
    }
    {
        igVec3fMetaField *metaField = (igVec3fMetaField *)metaObject->getIndexedMetaField(start + 1);
        metaField->setDefault(igVec3f(0.0f, 0.0f, 0.0f));
    }
    {
        igVec2fMetaField *metaField = (igVec2fMetaField *)metaObject->getIndexedMetaField(start + 2);
        metaField->setDefault(igVec2f(0.0f, 0.0f));
    }
    {
        igVec3fMetaField *metaField = (igVec3fMetaField *)metaObject->getIndexedMetaField(start + 3);
        metaField->setDefault(igVec3f(0.0f, 0.0f, 0.0f));
    }
    {
        igVec2fMetaField *metaField = (igVec2fMetaField *)metaObject->getIndexedMetaField(start + 4);
        metaField->setDefault(igVec2f(0.0f, 0.0f));
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 7);
        metaField->_metaObject = igWindow::getClassTypeLazy();
    }
    {
        igVec2fMetaField *metaField = (igVec2fMetaField *)metaObject->getIndexedMetaField(start + 8);
        metaField->setDefault(igVec2f(0.0f, 0.0f));
    }
    {
        igVec2fMetaField *metaField = (igVec2fMetaField *)metaObject->getIndexedMetaField(start + 9);
        metaField->setDefault(igVec2f(0.0f, 0.0f));
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}

