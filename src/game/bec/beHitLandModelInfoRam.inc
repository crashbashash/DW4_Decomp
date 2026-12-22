namespace Gap {
namespace Bec {

igMetaObject *beHitLandModelInfoRam::_Meta;

igMetaObject *beHitLandModelInfoRam::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beHitLandModelInfoRam::retrieveVTablePointer()
{
    beHitLandModelInfoRam temporary;
    return *(void **)(((char *)&temporary) + g_objectSystem->vtableProbeOffset);
}

void beHitLandModelInfoRam::arkRegister()
{
    igMetaObject_RunStaticInit(arkRegisterInternal);
}

CallbackArray *beHitLandModelInfoRam::arkRegisterInternal()
{
    BecLibrary_MarkRegistered();
    return igMetaObject_RegisterClass(
        false,
        &_Meta,
        Gap::Bec::beBaseInfoRam::arkRegisterInternal,
        Gap::Bec::beBaseInfoRam::getClassMeta,
        (igMetaObjectCallback)getClassMetaSafe,
        "beHitLandModelInfoRam",
        sizeof(beHitLandModelInfoRam),
        (igMetaObjectGetVTableFunction)retrieveVTablePointer,
        0,
        0,
        0
    );
}
}
}

