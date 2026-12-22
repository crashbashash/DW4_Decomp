namespace Gap {
namespace Opt {

igMetaObject *igListenerBase::_Meta;

igMetaObject *igListenerBase::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igListenerBase::retrieveVTablePointer()
{
    igListenerBase temporary;
    return *(void **)(((char *)&temporary) + g_objectSystem->vtableProbeOffset);
}

void igListenerBase::arkRegister()
{
    igMetaObject_RunStaticInit(arkRegisterInternal);
}

CallbackArray *igListenerBase::arkRegisterInternal()
{
    BaseLibrary_MarkRegistered();
    return igMetaObject_RegisterClass(
        false,
        &_Meta,
        Gap::Opt::igBase::arkRegisterInternal,
        Gap::Opt::igBase::getClassMeta,
        (igMetaObjectCallback)getClassMetaSafe,
        "igListenerBase",
        sizeof(igListenerBase),
        (igMetaObjectGetVTableFunction)retrieveVTablePointer,
        0,
        0,
        0
    );
}
}
}

