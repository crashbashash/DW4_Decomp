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
    return *(void **)(((char *)&temporary) + g_objectSystem->vtableProbeOffset);
}

void igPsx2CallStackTracer::arkRegister()
{
    igMetaObject_RunStaticInit(arkRegisterInternal);
}

CallbackArray *igPsx2CallStackTracer::arkRegisterInternal()
{
    CoreLibrary_MarkRegistered();
    return igMetaObject_RegisterClass(
        false,
        &_Meta,
        Gap::Core::igCallStackTracer::arkRegisterInternal,
        Gap::Core::igCallStackTracer::getClassMeta,
        (igMetaObjectCallback)getClassMetaSafe,
        "igPsx2CallStackTracer",
        sizeof(igPsx2CallStackTracer),
        (igMetaObjectGetVTableFunction)retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        0
    );
}

void igPsx2CallStackTracer::arkRegisterInitialize()
{
    igMetaObject *metaObject = _Meta;	// cache in a local variable

    *(void (**)())&metaObject->_writeProxy = (void (*)())Gap::Core::igCallStackTracer::getClassMetaSafe;
}
}
}

