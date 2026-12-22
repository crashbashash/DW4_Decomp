namespace Gap {
namespace Core {

igMetaObject *igTimer::_Meta;

igTimer *igTimer::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (igTimer *)_Meta->createInstance(pool);
}

igMetaObject *igTimer::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *igTimer::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void igTimer::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igTimer::arkRegisterInternal()
{
    CoreLibrary_MarkRegistered();
    return igArkRegister(
        true,
        &_Meta,
        igObject::arkRegisterInternal,
        igObject::getClassMeta,
        getClassMetaSafe,
        "igTimer",
        sizeof(igTimer),
        0,
        &arkRegisterInitialize,
        0,
        0
    );
}

void igTimer::arkRegisterInitialize()
{
    _Meta->_abstractProxy = igLongTimer::getClassMetaSafe;
}
}
}

