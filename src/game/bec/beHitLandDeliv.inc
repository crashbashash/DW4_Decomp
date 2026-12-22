namespace Gap {
namespace Bec {

igMetaObject *beHitLandDeliv::_Meta;

beHitLandDeliv *beHitLandDeliv::_instantiateFromPool(igMemoryPoolView *pool)
{
    arkRegister();
    return (beHitLandDeliv *)igMetaObject_CreateInstance(_Meta, pool);
}

igMetaObject *beHitLandDeliv::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject_Create(Memory_GetAllocatorBySelector(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *beHitLandDeliv::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beHitLandDeliv::retrieveVTablePointer()
{
    beHitLandDeliv temporary;
    return *(void **)(((char *)&temporary) + g_objectSystem->vtableProbeOffset);
}

void beHitLandDeliv::arkRegister()
{
    igMetaObject_RunStaticInit(arkRegisterInternal);
}

CallbackArray *beHitLandDeliv::arkRegisterInternal()
{
    BecLibrary_MarkRegistered();
    return igMetaObject_RegisterClass(
        false,
        &_Meta,
        Gap::Bec::beBaseInfoManager::arkRegisterInternal,
        Gap::Bec::beBaseInfoManager::getClassMeta,
        (igMetaObjectCallback)getClassMetaSafe,
        "beHitLandDeliv",
        sizeof(beHitLandDeliv),
        (igMetaObjectGetVTableFunction)retrieveVTablePointer,
        0,
        0,
        0
    );
}
}
}

