namespace Gap {
namespace Bec {

igMetaObject *beNDMWMdlEffect::_Meta;

beNDMWMdlEffect *beNDMWMdlEffect::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (beNDMWMdlEffect *)_Meta->createInstance(pool);
}

igMetaObject *beNDMWMdlEffect::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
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
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void beNDMWMdlEffect::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beNDMWMdlEffect::arkRegisterInternal()
{
    NdmwLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        beModelCtrl::arkRegisterInternal,
        beModelCtrl::getClassMeta,
        getClassMetaSafe,
        "beNDMWMdlEffect",
        sizeof(beNDMWMdlEffect),
        retrieveVTablePointer,
        0,
        0,
        0
    );
}
}
}

