namespace Gap {
namespace Bec {

igMetaObject *beNDMWStatusTitle03::_Meta;

beNDMWStatusTitle03 *beNDMWStatusTitle03::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (beNDMWStatusTitle03 *)_Meta->createInstance(pool);
}

igMetaObject *beNDMWStatusTitle03::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *beNDMWStatusTitle03::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beNDMWStatusTitle03::retrieveVTablePointer()
{
    beNDMWStatusTitle03 temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void beNDMWStatusTitle03::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beNDMWStatusTitle03::arkRegisterInternal()
{
    NdmwLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        beNDMWWindowTitle::arkRegisterInternal,
        beNDMWWindowTitle::getClassMeta,
        getClassMetaSafe,
        "beNDMWStatusTitle03",
        sizeof(beNDMWStatusTitle03),
        retrieveVTablePointer,
        0,
        0,
        0
    );
}
}
}

