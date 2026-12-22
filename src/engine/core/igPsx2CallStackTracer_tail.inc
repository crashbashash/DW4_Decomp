namespace Gap {
namespace Core {

igMetaObject *igPsx2CallStackTracer::_Meta;

igMetaObject *igPsx2CallStackTracer::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igPsx2CallStackTracer::retrieveVTablePointer()
{
    igPsx2CallStackTracer temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igPsx2CallStackTracer::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igPsx2CallStackTracer::arkRegisterInternal()
{
    CoreLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igCallStackTracer::arkRegisterInternal,
        igCallStackTracer::getClassMeta,
        getClassMetaSafe,
        "igPsx2CallStackTracer",
        sizeof(igPsx2CallStackTracer),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        0
    );
}

void igPsx2CallStackTracer::arkRegisterInitialize()
{
    igMetaObject *metaObject = _Meta;	// cache in a local variable

    metaObject->_writeProxy = igCallStackTracer::getClassMetaSafe;
}
}
}

