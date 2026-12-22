namespace Gap {
namespace Insight {

igMetaObject *igFlushRenderer::_Meta;

igMetaObject *igFlushRenderer::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *igFlushRenderer::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igFlushRenderer::retrieveVTablePointer()
{
    igFlushRenderer temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igFlushRenderer::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igFlushRenderer::arkRegisterInternal()
{
    InsightLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igRenderer::arkRegisterInternal,
        igRenderer::getClassMeta,
        getClassMetaSafe,
        "igFlushRenderer",
        sizeof(igFlushRenderer),
        retrieveVTablePointer,
        0,
        0,
        0
    );
}
}
}
