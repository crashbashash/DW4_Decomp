namespace Gap {
namespace Insight {

igMetaObject *igInsightScheduler::_Meta;

igMetaObject *igInsightScheduler::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *igInsightScheduler::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void igInsightScheduler::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igInsightScheduler::arkRegisterInternal()
{
    InsightLibrary_MarkRegistered();
    return igArkRegister(
        true,
        &_Meta,
        igObject::arkRegisterInternal,
        igObject::getClassMeta,
        getClassMetaSafe,
        "igInsightScheduler",
        sizeof(igInsightScheduler),
        0,
        &arkRegisterInitialize,
        0,
        0
    );
}

void igInsightScheduler::arkRegisterInitialize()
{
    _Meta->_abstractProxy = igSerialScheduler::getClassMetaSafe;
}
}
}
