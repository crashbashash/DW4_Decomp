namespace Gap {
namespace Core {

igMetaObject *igSemaphore::_Meta;

igSemaphore *igSemaphore::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (igSemaphore *)_Meta->createInstance(pool);
}

igMetaObject *igSemaphore::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *igSemaphore::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void igSemaphore::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igSemaphore::arkRegisterInternal()
{
    CoreLibrary_MarkRegistered();
    return igArkRegister(
        true,
        &_Meta,
        igNamedObject::arkRegisterInternal,
        igNamedObject::getClassMeta,
        getClassMetaSafe,
        "igSemaphore",
        sizeof(igSemaphore),
        0,
        &arkRegisterInitialize,
        0,
        0
    );
}

void igSemaphore::arkRegisterInitialize()
{
    _Meta->_abstractProxy = igPsx2Semaphore::getClassMetaSafe;
}
}
}

