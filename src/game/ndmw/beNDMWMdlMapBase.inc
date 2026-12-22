namespace Gap {
namespace Bec {

igMetaObject *beNDMWMdlMapBase::_Meta;

beNDMWMdlMapBase *beNDMWMdlMapBase::_instantiateFromPool(igMemoryPoolView *pool)
{
    arkRegister();
    return (beNDMWMdlMapBase *)igMetaObject_CreateInstance(_Meta, pool);
}

igMetaObject *beNDMWMdlMapBase::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject_Create(Memory_GetAllocatorBySelector(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *beNDMWMdlMapBase::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beNDMWMdlMapBase::retrieveVTablePointer()
{
    beNDMWMdlMapBase temporary;
    return *(void **)(((char *)&temporary) + g_objectSystem->vtableProbeOffset);
}

void beNDMWMdlMapBase::arkRegister()
{
    igMetaObject_RunStaticInit(arkRegisterInternal);
}

CallbackArray *beNDMWMdlMapBase::arkRegisterInternal()
{
    NdmwLibrary_MarkRegistered();
    return igMetaObject_RegisterClass(
        false,
        &_Meta,
        Gap::Bec::beModelCtrl::arkRegisterInternal,
        Gap::Bec::beModelCtrl::getClassMeta,
        (igMetaObjectCallback)getClassMetaSafe,
        "beNDMWMdlMapBase",
        sizeof(beNDMWMdlMapBase),
        (igMetaObjectGetVTableFunction)retrieveVTablePointer,
        0,
        0,
        0
    );
}
}
}

