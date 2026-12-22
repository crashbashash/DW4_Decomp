namespace Gap {
namespace Bec {

igMetaObject *beNDMWStatusSelect00::_Meta;

beNDMWStatusSelect00 *beNDMWStatusSelect00::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (beNDMWStatusSelect00 *)_Meta->createInstance(pool);
}

igMetaObject *beNDMWStatusSelect00::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beNDMWStatusSelect00::retrieveVTablePointer()
{
    beNDMWStatusSelect00 temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void beNDMWStatusSelect00::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beNDMWStatusSelect00::arkRegisterInternal()
{
    NdmwLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        beNDMWWindowSelect::arkRegisterInternal,
        beNDMWWindowSelect::getClassMeta,
        getClassMetaSafe,
        "beNDMWStatusSelect00",
        sizeof(beNDMWStatusSelect00),
        retrieveVTablePointer,
        0,
        0,
        0
    );
}
}
}

