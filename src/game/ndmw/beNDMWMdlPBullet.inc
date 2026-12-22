namespace Gap {
namespace Bec {

igMetaObject *beNDMWMdlPBullet::_Meta;

beNDMWMdlPBullet *beNDMWMdlPBullet::_instantiateFromPool(igMemoryPoolView *pool)
{
    arkRegister();
    return (beNDMWMdlPBullet *)igMetaObject_CreateInstance(_Meta, pool);
}

igMetaObject *beNDMWMdlPBullet::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject_Create(Memory_GetAllocatorBySelector(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *beNDMWMdlPBullet::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beNDMWMdlPBullet::retrieveVTablePointer()
{
    beNDMWMdlPBullet temporary;
    return *(void **)(((char *)&temporary) + g_objectSystem->vtableProbeOffset);
}

void beNDMWMdlPBullet::arkRegister()
{
    igMetaObject_RunStaticInit(arkRegisterInternal);
}

CallbackArray *beNDMWMdlPBullet::arkRegisterInternal()
{
    NdmwLibrary_MarkRegistered();
    return igMetaObject_RegisterClass(
        false,
        &_Meta,
        Gap::Bec::beModelCtrl::arkRegisterInternal,
        Gap::Bec::beModelCtrl::getClassMeta,
        (igMetaObjectCallback)getClassMetaSafe,
        "beNDMWMdlPBullet",
        sizeof(beNDMWMdlPBullet),
        (igMetaObjectGetVTableFunction)retrieveVTablePointer,
        0,
        0,
        0
    );
}
}
}

