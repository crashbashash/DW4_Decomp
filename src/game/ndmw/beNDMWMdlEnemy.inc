namespace Gap {
namespace Bec {

igMetaObject *beNDMWMdlEnemy::_Meta;

beNDMWMdlEnemy *beNDMWMdlEnemy::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (beNDMWMdlEnemy *)_Meta->createInstance(pool);
}

igMetaObject *beNDMWMdlEnemy::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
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
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void beNDMWMdlEnemy::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beNDMWMdlEnemy::arkRegisterInternal()
{
    NdmwLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        beNDMWMdlPEBase::arkRegisterInternal,
        beNDMWMdlPEBase::getClassMeta,
        getClassMetaSafe,
        "beNDMWMdlEnemy",
        sizeof(beNDMWMdlEnemy),
        retrieveVTablePointer,
        0,
        0,
        0
    );
}
}
}

