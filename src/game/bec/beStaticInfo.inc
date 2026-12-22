namespace Gap {
namespace Bec {

igMetaObject *beStaticInfo::_Meta;

igMetaObject *beStaticInfo::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beStaticInfo::retrieveVTablePointer()
{
    beStaticInfo temporary;
    return *(void **)(((char *)&temporary) + g_objectSystem->vtableProbeOffset);
}

void beStaticInfo::arkRegister()
{
    igMetaObject_RunStaticInit(arkRegisterInternal);
}

CallbackArray *beStaticInfo::arkRegisterInternal()
{
    BecLibrary_MarkRegistered();
    return igMetaObject_RegisterClass(
        false,
        &_Meta,
        Gap::Bec::beBaseInfo::arkRegisterInternal,
        Gap::Bec::beBaseInfo::getClassMeta,
        (igMetaObjectCallback)getClassMetaSafe,
        "beStaticInfo",
        sizeof(beStaticInfo),
        (igMetaObjectGetVTableFunction)retrieveVTablePointer,
        0,
        0,
        0
    );
}
}
}

