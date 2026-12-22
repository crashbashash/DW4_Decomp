namespace Gap {
namespace Core {

igMetaObject *igCallStackTracer::_Meta;

igMetaObject *igCallStackTracer::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *igCallStackTracer::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igCallStackTracer::retrieveVTablePointer()
{
    igCallStackTracer temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igCallStackTracer::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igCallStackTracer::arkRegisterInternal()
{
    CoreLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igUnsignedIntListNoClean::arkRegisterInternal,
        igUnsignedIntListNoClean::getClassMeta,
        getClassMetaSafe,
        "igCallStackTracer",
        sizeof(igCallStackTracer),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        0
    );
}

void igCallStackTracer::arkRegisterInitialize()
{
    igMetaObject *metaObject = _Meta;	// cache in a local variable

    metaObject->_abstractProxy = igPsx2CallStackTracer::getClassMetaSafe;
}
}
}

