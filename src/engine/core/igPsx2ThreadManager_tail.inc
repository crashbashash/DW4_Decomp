namespace Gap {
namespace Core {

igMetaObject *igPsx2ThreadManager::_Meta;

igMetaObject *igPsx2ThreadManager::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igPsx2ThreadManager::retrieveVTablePointer()
{
    igPsx2ThreadManager temporary;
    return *(void **)(((char *)&temporary) + g_objectSystem->vtableProbeOffset);
}

void igPsx2ThreadManager::arkRegister()
{
    igMetaObject_RunStaticInit(arkRegisterInternal);
}

CallbackArray *igPsx2ThreadManager::arkRegisterInternal()
{
    CoreLibrary_MarkRegistered();
    return igMetaObject_RegisterClass(
        false,
        &_Meta,
        Gap::Core::igThreadManager::arkRegisterInternal,
        Gap::Core::igThreadManager::getClassMeta,
        (igMetaObjectCallback)getClassMetaSafe,
        "igPsx2ThreadManager",
        sizeof(igPsx2ThreadManager),
        (igMetaObjectGetVTableFunction)retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        0
    );
}

void igPsx2ThreadManager::arkRegisterInitialize()
{
    igMetaObject *metaObject = _Meta;	// cache in a local variable

    *(void (**)())&metaObject->_writeProxy = (void (*)())Gap::Core::igThreadManager::getClassMetaSafe;
}
}
}

