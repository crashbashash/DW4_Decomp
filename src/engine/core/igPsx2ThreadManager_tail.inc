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
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igPsx2ThreadManager::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igPsx2ThreadManager::arkRegisterInternal()
{
    CoreLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igThreadManager::arkRegisterInternal,
        igThreadManager::getClassMeta,
        getClassMetaSafe,
        "igPsx2ThreadManager",
        sizeof(igPsx2ThreadManager),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        0
    );
}

void igPsx2ThreadManager::arkRegisterInitialize()
{
    igMetaObject *metaObject = _Meta;	// cache in a local variable

    metaObject->_writeProxy = igThreadManager::getClassMetaSafe;
}
}
}

