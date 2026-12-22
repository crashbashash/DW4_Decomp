namespace Gap {
namespace Bec {

igMetaObject *beNDMWMdlObject::_Meta;

beNDMWMdlObject *beNDMWMdlObject::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (beNDMWMdlObject *)_Meta->createInstance(pool);
}

igMetaObject *beNDMWMdlObject::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *beNDMWMdlObject::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beNDMWMdlObject::retrieveVTablePointer()
{
    beNDMWMdlObject temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void beNDMWMdlObject::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beNDMWMdlObject::arkRegisterInternal()
{
    NdmwLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        beModelCtrl::arkRegisterInternal,
        beModelCtrl::getClassMeta,
        getClassMetaSafe,
        "beNDMWMdlObject",
        sizeof(beNDMWMdlObject),
        retrieveVTablePointer,
        0,
        0,
        0
    );
}
}
}

