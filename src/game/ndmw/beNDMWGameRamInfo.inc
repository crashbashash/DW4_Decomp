namespace Gap {
namespace Bec {

igMetaObject *beNDMWGameRamInfo::_Meta;

beNDMWGameRamInfo *beNDMWGameRamInfo::_instantiateFromPool(igMemoryPoolView *pool)
{
    arkRegister();
    return (beNDMWGameRamInfo *)igMetaObject_CreateInstance(_Meta, pool);
}

igMetaObject *beNDMWGameRamInfo::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beNDMWGameRamInfo::retrieveVTablePointer()
{
    beNDMWGameRamInfo temporary;
    return *(void **)(((char *)&temporary) + g_objectSystem->vtableProbeOffset);
}

void beNDMWGameRamInfo::arkRegister()
{
    igMetaObject_RunStaticInit(arkRegisterInternal);
}

CallbackArray *beNDMWGameRamInfo::arkRegisterInternal()
{
    NdmwLibrary_MarkRegistered();
    return igMetaObject_RegisterClass(
        false,
        &_Meta,
        Gap::Bec::beBaseInfo::arkRegisterInternal,
        Gap::Bec::beBaseInfo::getClassMeta,
        (igMetaObjectCallback)getClassMetaSafe,
        "beNDMWGameRamInfo",
        sizeof(beNDMWGameRamInfo),
        (igMetaObjectGetVTableFunction)retrieveVTablePointer,
        0,
        0,
        0
    );
}
}
}

