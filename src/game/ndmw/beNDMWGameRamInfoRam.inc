namespace Gap {
namespace Bec {

igMetaObject *beNDMWGameRamInfoRam::_Meta;

beNDMWGameRamInfoRam *beNDMWGameRamInfoRam::_instantiateFromPool(igMemoryPoolView *pool)
{
    arkRegister();
    return (beNDMWGameRamInfoRam *)igMetaObject_CreateInstance(_Meta, pool);
}

igMetaObject *beNDMWGameRamInfoRam::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beNDMWGameRamInfoRam::retrieveVTablePointer()
{
    beNDMWGameRamInfoRam temporary;
    return *(void **)(((char *)&temporary) + g_objectSystem->vtableProbeOffset);
}

void beNDMWGameRamInfoRam::arkRegister()
{
    igMetaObject_RunStaticInit(arkRegisterInternal);
}

CallbackArray *beNDMWGameRamInfoRam::arkRegisterInternal()
{
    NdmwLibrary_MarkRegistered();
    return igMetaObject_RegisterClass(
        false,
        &_Meta,
        Gap::Bec::beBaseInfoRam::arkRegisterInternal,
        Gap::Bec::beBaseInfoRam::getClassMeta,
        (igMetaObjectCallback)getClassMetaSafe,
        "beNDMWGameRamInfoRam",
        sizeof(beNDMWGameRamInfoRam),
        (igMetaObjectGetVTableFunction)retrieveVTablePointer,
        0,
        0,
        0
    );
}
}
}

