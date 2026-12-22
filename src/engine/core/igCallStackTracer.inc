namespace Gap {
namespace Core {

igMetaObject *igCallStackTracer::_Meta;

igMetaObject *igCallStackTracer::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject_Create(Memory_GetAllocatorBySelector(kIGMemoryPoolHandleMetaData));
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
    return *(void **)(((char *)&temporary) + g_objectSystem->vtableProbeOffset);
}

void igCallStackTracer::arkRegister()
{
    igMetaObject_RunStaticInit(arkRegisterInternal);
}

CallbackArray *igCallStackTracer::arkRegisterInternal()
{
    CoreLibrary_MarkRegistered();
    return igMetaObject_RegisterClass(
        false,
        &_Meta,
        Gap::Core::igUnsignedIntListNoClean::arkRegisterInternal,
        Gap::Core::igUnsignedIntListNoClean::getClassMeta,
        (igMetaObjectCallback)getClassMetaSafe,
        "igCallStackTracer",
        sizeof(igCallStackTracer),
        (igMetaObjectGetVTableFunction)retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        0
    );
}

void igCallStackTracer::arkRegisterInitialize()
{
    igMetaObject *metaObject = _Meta;	// cache in a local variable

    *(void (**)())&metaObject->_abstractProxy = (void (*)())Gap::Core::igPsx2CallStackTracer::getClassMetaSafe;
}
}
}

