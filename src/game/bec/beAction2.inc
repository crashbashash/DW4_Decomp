namespace Gap {
namespace Bec {

igMetaObject *beAction2::_Meta;

beAction2 *beAction2::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (beAction2 *)_Meta->createInstance(pool);
}

igMetaObject *beAction2::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *beAction2::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beAction2::retrieveVTablePointer()
{
    beAction2 temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void beAction2::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beAction2::arkRegisterInternal()
{
    BecLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        beBaseInfoManager::arkRegisterInternal,
        beBaseInfoManager::getClassMeta,
        getClassMetaSafe,
        "beAction2",
        sizeof(beAction2),
        retrieveVTablePointer,
        0,
        0,
        0
    );
}
}
}

