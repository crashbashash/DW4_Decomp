namespace Gap {
namespace Bec {

igMetaObject *beNDMWMdlEnemy::_Meta;

beNDMWMdlEnemy *beNDMWMdlEnemy::_instantiateFromPool(igMemoryPoolView *pool)
{
    arkRegister();
    return (beNDMWMdlEnemy *)igMetaObject_CreateInstance(_Meta, pool);
}

igMetaObject *beNDMWMdlEnemy::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject_Create(Memory_GetAllocatorBySelector(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *beNDMWMdlEnemy::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beNDMWMdlEnemy::retrieveVTablePointer()
{
    beNDMWMdlEnemy temporary;
    return *(void **)(((char *)&temporary) + g_objectSystem->vtableProbeOffset);
}

void beNDMWMdlEnemy::arkRegister()
{
    igMetaObject_RunStaticInit(arkRegisterInternal);
}

CallbackArray *beNDMWMdlEnemy::arkRegisterInternal()
{
    NdmwLibrary_MarkRegistered();
    return igMetaObject_RegisterClass(
        false,
        &_Meta,
        Gap::Bec::beNDMWMdlPEBase::arkRegisterInternal,
        Gap::Bec::beNDMWMdlPEBase::getClassMeta,
        (igMetaObjectCallback)getClassMetaSafe,
        "beNDMWMdlEnemy",
        sizeof(beNDMWMdlEnemy),
        (igMetaObjectGetVTableFunction)retrieveVTablePointer,
        0,
        0,
        0
    );
}
}
}

