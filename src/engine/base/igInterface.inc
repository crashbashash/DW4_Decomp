namespace Gap {
namespace Opt {

igMetaObject *igInterface::_Meta;

igMetaObject *igInterface::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igInterface::retrieveVTablePointer()
{
    igInterface temporary;
    return *(void **)(((char *)&temporary) + g_objectSystem->vtableProbeOffset);
}

void igInterface::arkRegister()
{
    igMetaObject_RunStaticInit(arkRegisterInternal);
}

CallbackArray *igInterface::arkRegisterInternal()
{
    BaseLibrary_MarkRegistered();
    return igMetaObject_RegisterClass(
        false,
        &_Meta,
        Gap::Opt::igInterfaced::arkRegisterInternal,
        Gap::Opt::igInterfaced::getClassMeta,
        (igMetaObjectCallback)getClassMetaSafe,
        "igInterface",
        sizeof(igInterface),
        (igMetaObjectGetVTableFunction)retrieveVTablePointer,
        0,
        0,
        0
    );
}
}
}

