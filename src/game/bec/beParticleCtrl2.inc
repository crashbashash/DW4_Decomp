namespace Gap {
namespace Bec {

igMetaObject *beParticleCtrl2::_Meta;

beParticleCtrl2 *beParticleCtrl2::_instantiateFromPool(igMemoryPoolView *pool)
{
    arkRegister();
    return (beParticleCtrl2 *)igMetaObject_CreateInstance(_Meta, pool);
}

igMetaObject *beParticleCtrl2::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject_Create(Memory_GetAllocatorBySelector(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *beParticleCtrl2::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beParticleCtrl2::retrieveVTablePointer()
{
    beParticleCtrl2 temporary;
    return *(void **)(((char *)&temporary) + g_objectSystem->vtableProbeOffset);
}

void beParticleCtrl2::arkRegister()
{
    igMetaObject_RunStaticInit(arkRegisterInternal);
}

CallbackArray *beParticleCtrl2::arkRegisterInternal()
{
    BecLibrary_MarkRegistered();
    return igMetaObject_RegisterClass(
        false,
        &_Meta,
        Gap::Bec::beBaseInfoManager::arkRegisterInternal,
        Gap::Bec::beBaseInfoManager::getClassMeta,
        (igMetaObjectCallback)getClassMetaSafe,
        "beParticleCtrl2",
        sizeof(beParticleCtrl2),
        (igMetaObjectGetVTableFunction)retrieveVTablePointer,
        0,
        0,
        0
    );
}
}
}

