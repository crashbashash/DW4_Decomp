namespace Gap {
namespace Opt {

igMetaObject *igMessageBase::_Meta;

igMetaObject *igMessageBase::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igMessageBase::retrieveVTablePointer()
{
    igMessageBase temporary;
    return *(void **)(((char *)&temporary) + g_objectSystem->vtableProbeOffset);
}

void igMessageBase::arkRegister()
{
    igMetaObject_RunStaticInit(arkRegisterInternal);
}

CallbackArray *igMessageBase::arkRegisterInternal()
{
    BaseLibrary_MarkRegistered();
    return igMetaObject_RegisterClass(
        false,
        &_Meta,
        Gap::Opt::igBase::arkRegisterInternal,
        Gap::Opt::igBase::getClassMeta,
        (igMetaObjectCallback)getClassMetaSafe,
        "igMessageBase",
        sizeof(igMessageBase),
        (igMetaObjectGetVTableFunction)retrieveVTablePointer,
        0,
        0,
        0
    );
}
}
}

