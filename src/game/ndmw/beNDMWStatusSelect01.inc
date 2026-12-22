namespace Gap {
namespace Bec {

igMetaObject *beNDMWStatusSelect01::_Meta;

beNDMWStatusSelect01 *beNDMWStatusSelect01::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (beNDMWStatusSelect01 *)_Meta->createInstance(pool);
}

igMetaObject *beNDMWStatusSelect01::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beNDMWStatusSelect01::retrieveVTablePointer()
{
    beNDMWStatusSelect01 temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void beNDMWStatusSelect01::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beNDMWStatusSelect01::arkRegisterInternal()
{
    NdmwLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        beNDMWWindowSelect::arkRegisterInternal,
        beNDMWWindowSelect::getClassMeta,
        getClassMetaSafe,
        "beNDMWStatusSelect01",
        sizeof(beNDMWStatusSelect01),
        retrieveVTablePointer,
        0,
        0,
        0
    );
}
}
}

