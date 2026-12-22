namespace Gap {
namespace Bec {

igMetaObject *beNDMWMdlMapBase::_Meta;

beNDMWMdlMapBase *beNDMWMdlMapBase::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (beNDMWMdlMapBase *)_Meta->createInstance(pool);
}

igMetaObject *beNDMWMdlMapBase::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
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
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void beNDMWMdlMapBase::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beNDMWMdlMapBase::arkRegisterInternal()
{
    NdmwLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        beModelCtrl::arkRegisterInternal,
        beModelCtrl::getClassMeta,
        getClassMetaSafe,
        "beNDMWMdlMapBase",
        sizeof(beNDMWMdlMapBase),
        retrieveVTablePointer,
        0,
        0,
        0
    );
}
}
}

