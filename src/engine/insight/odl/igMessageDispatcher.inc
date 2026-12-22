namespace Gap {
namespace Insight {

igMetaObject *igMessageDispatcher::_Meta;

igMetaObject *igMessageDispatcher::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *igMessageDispatcher::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void igMessageDispatcher::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igMessageDispatcher::arkRegisterInternal()
{
    InsightLibrary_MarkRegistered();
    return igArkRegister(
        true,
        &_Meta,
        igObject::arkRegisterInternal,
        igObject::getClassMeta,
        getClassMetaSafe,
        "igMessageDispatcher",
        sizeof(igMessageDispatcher),
        0,
        &arkRegisterInitialize,
        0,
        0
    );
}

void igMessageDispatcher::arkRegisterInitialize()
{
    _Meta->_abstractProxy = igFilterMessageDispatcher::getClassMetaSafe;
}
}
}
