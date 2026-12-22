namespace Gap {
namespace Bec {

igMetaObject *beNDMWStatusSelectE1::_Meta;

beNDMWStatusSelectE1 *beNDMWStatusSelectE1::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (beNDMWStatusSelectE1 *)_Meta->createInstance(pool);
}

igMetaObject *beNDMWStatusSelectE1::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beNDMWStatusSelectE1::retrieveVTablePointer()
{
    beNDMWStatusSelectE1 temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void beNDMWStatusSelectE1::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beNDMWStatusSelectE1::arkRegisterInternal()
{
    NdmwLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        beNDMWWindowSelect::arkRegisterInternal,
        beNDMWWindowSelect::getClassMeta,
        getClassMetaSafe,
        "beNDMWStatusSelectE1",
        sizeof(beNDMWStatusSelectE1),
        retrieveVTablePointer,
        0,
        0,
        0
    );
}
}
}

