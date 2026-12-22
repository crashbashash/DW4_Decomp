namespace Gap {
namespace Bec {

igMetaObject *beNDMWMdlEffect::_Meta;

beNDMWMdlEffect *beNDMWMdlEffect::_instantiateFromPool(igMemoryPoolView *pool)
{
    arkRegister();
    return (beNDMWMdlEffect *)igMetaObject_CreateInstance(_Meta, pool);
}

igMetaObject *beNDMWMdlEffect::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject_Create(Memory_GetAllocatorBySelector(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *beNDMWMdlEffect::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beNDMWMdlEffect::retrieveVTablePointer()
{
    beNDMWMdlEffect temporary;
    return *(void **)(((char *)&temporary) + g_objectSystem->vtableProbeOffset);
}

void beNDMWMdlEffect::arkRegister()
{
    igMetaObject_RunStaticInit(arkRegisterInternal);
}

CallbackArray *beNDMWMdlEffect::arkRegisterInternal()
{
    NdmwLibrary_MarkRegistered();
    return igMetaObject_RegisterClass(
        false,
        &_Meta,
        Gap::Bec::beModelCtrl::arkRegisterInternal,
        Gap::Bec::beModelCtrl::getClassMeta,
        (igMetaObjectCallback)getClassMetaSafe,
        "beNDMWMdlEffect",
        sizeof(beNDMWMdlEffect),
        (igMetaObjectGetVTableFunction)retrieveVTablePointer,
        0,
        0,
        0
    );
}
}
}

