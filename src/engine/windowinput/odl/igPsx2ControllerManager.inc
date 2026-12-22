static const char *g_igPsx2ControllerManager_multitapPortNames[] = {
    "NONE", "PORT0", "PORT1", "ALL",
};

static int g_igPsx2ControllerManager_multitapPortValues[] = {
    0, 1, 2, 0xffff,
};

Gap::Core::igMetaEnum *g_igPsx2ControllerManager_multitapPortMetaEnum;

namespace Gap {
namespace Display {

igMetaEnum *igPsx2ControllerManager::getMultitapPortMetaEnum()
{
    if (g_igPsx2ControllerManager_multitapPortMetaEnum == 0) {
        g_igPsx2ControllerManager_multitapPortMetaEnum = Gap::Core::igMetaEnum::createMetaEnum("MultitapPort",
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
    return *(void **)(((char *)&temporary) + g_objectSystem->vtableProbeOffset);
}

void igPsx2ControllerManager::arkRegister()
{
    igMetaObject_RunStaticInit(arkRegisterInternal);
}

CallbackArray *igPsx2ControllerManager::arkRegisterInternal()
{
    WindowInputLibrary_MarkRegistered();
    return igMetaObject_RegisterClass(
        false,
        &_Meta,
        Gap::Display::igControllerManager::arkRegisterInternal,
        Gap::Display::igControllerManager::getClassMeta,
        (igMetaObjectCallback)getClassMetaSafe,
        "igPsx2ControllerManager",
        sizeof(igPsx2ControllerManager),
        (igMetaObjectGetVTableFunction)retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        0
    );
}

void igPsx2ControllerManager::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)Gap::Core::igEnumMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igBoolMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igBoolMetaField::_instantiateFromPool };
    static const char *names[] = { "_multitap", "_validControllerManager", "_loadIRXs" };
    static igMetaField **enumStorage[] = { &k_multitap, &k_validControllerManager, &k_loadIRXs };
    static int offsets[] = { 12, 16, 17 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = igMetaObject_GetFieldCount(metaObject);

    igMetaObject_CreateFields(metaObject, instFuncs, 3);
    {
        igEnumMetaField *metaField = (igEnumMetaField *)igMetaObject_GetFieldAt(metaObject, start + 0);
        metaField->setDefault(0);
        *(void (**)())&metaField->_getMetaEnumFunction = (void (*)())Gap::Display::igPsx2ControllerManager::getMultitapPortMetaEnum;
    }
    {
        igBoolMetaField *metaField = (igBoolMetaField *)igMetaObject_GetFieldAt(metaObject, start + 2);
        metaField->setDefault(1);
    }
    igMetaObject_NameFields(metaObject, names, enumStorage, offsets, start);
}
}
}
