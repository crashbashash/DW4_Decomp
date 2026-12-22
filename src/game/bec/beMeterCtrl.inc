namespace Gap {
namespace Bec {

igMetaObject *beMeterCtrl::_Meta;

beMeterCtrl *beMeterCtrl::_instantiateFromPool(igMemoryPoolView *pool)
{
    arkRegister();
    return (beMeterCtrl *)igMetaObject_CreateInstance(_Meta, pool);
}

igMetaObject *beMeterCtrl::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject_Create(Memory_GetAllocatorBySelector(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *beMeterCtrl::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beMeterCtrl::retrieveVTablePointer()
{
    beMeterCtrl temporary;
    return *(void **)(((char *)&temporary) + g_objectSystem->vtableProbeOffset);
}

void beMeterCtrl::arkRegister()
{
    igMetaObject_RunStaticInit(arkRegisterInternal);
}

CallbackArray *beMeterCtrl::arkRegisterInternal()
{
    BecLibrary_MarkRegistered();
    return igMetaObject_RegisterClass(
        false,
        &_Meta,
        Gap::Bec::beBaseInfoManager::arkRegisterInternal,
        Gap::Bec::beBaseInfoManager::getClassMeta,
        (igMetaObjectCallback)getClassMetaSafe,
        "beMeterCtrl",
        sizeof(beMeterCtrl),
        (igMetaObjectGetVTableFunction)retrieveVTablePointer,
        0,
        0,
        0
    );
}
}
}

