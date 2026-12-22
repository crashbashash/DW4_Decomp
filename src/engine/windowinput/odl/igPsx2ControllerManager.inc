static const char *g_igPsx2ControllerManager_multitapPortNames[] = {
    "NONE", "PORT0", "PORT1", "ALL",
};

static int g_igPsx2ControllerManager_multitapPortValues[] = {
    0, 1, 2, 0xffff,
};

igMetaEnum *g_igPsx2ControllerManager_multitapPortMetaEnum;

namespace Gap {
namespace Display {

igMetaEnum *igPsx2ControllerManager::getMultitapPortMetaEnum()
{
    if (g_igPsx2ControllerManager_multitapPortMetaEnum == 0) {
        g_igPsx2ControllerManager_multitapPortMetaEnum = igMetaEnum::createMetaEnum("MultitapPort",
            g_igPsx2ControllerManager_multitapPortNames, g_igPsx2ControllerManager_multitapPortValues, 4);
    }
    return g_igPsx2ControllerManager_multitapPortMetaEnum;
}

igMetaObject *igPsx2ControllerManager::_Meta;
igMetaField *igPsx2ControllerManager::k_multitap;
igMetaField *igPsx2ControllerManager::k_validControllerManager;
igMetaField *igPsx2ControllerManager::k_loadIRXs;

igMetaObject *igPsx2ControllerManager::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igPsx2ControllerManager::retrieveVTablePointer()
{
    igPsx2ControllerManager temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igPsx2ControllerManager::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igPsx2ControllerManager::arkRegisterInternal()
{
    WindowInputLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igControllerManager::arkRegisterInternal,
        igControllerManager::getClassMeta,
        getClassMetaSafe,
        "igPsx2ControllerManager",
        sizeof(igPsx2ControllerManager),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        0
    );
}

void igPsx2ControllerManager::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igEnumMetaField::_instantiateFromPool, (FieldFactory)igBoolMetaField::_instantiateFromPool, (FieldFactory)igBoolMetaField::_instantiateFromPool };
    static const char *names[] = { "_multitap", "_validControllerManager", "_loadIRXs" };
    static igMetaField **enumStorage[] = { &k_multitap, &k_validControllerManager, &k_loadIRXs };
    static int offsets[] = { 12, 16, 17 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 3);
    {
        igEnumMetaField *metaField = (igEnumMetaField *)metaObject->getIndexedMetaField(start + 0);
        metaField->setDefault(0);
        metaField->_getMetaEnumFunction = igPsx2ControllerManager::getMultitapPortMetaEnum;
    }
    {
        igBoolMetaField *metaField = (igBoolMetaField *)metaObject->getIndexedMetaField(start + 2);
        metaField->setDefault(1);
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}
