namespace Gap {
namespace Bec {

igMetaObject *beNDMWStatusSelectE0::_Meta;

beNDMWStatusSelectE0 *beNDMWStatusSelectE0::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (beNDMWStatusSelectE0 *)_Meta->createInstance(pool);
}

igMetaObject *beNDMWStatusSelectE0::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beNDMWStatusSelectE0::retrieveVTablePointer()
{
    beNDMWStatusSelectE0 temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void beNDMWStatusSelectE0::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beNDMWStatusSelectE0::arkRegisterInternal()
{
    NdmwLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        beNDMWWindowSelect::arkRegisterInternal,
        beNDMWWindowSelect::getClassMeta,
        getClassMetaSafe,
        "beNDMWStatusSelectE0",
        sizeof(beNDMWStatusSelectE0),
        retrieveVTablePointer,
        0,
        0,
        0
    );
}
}
}

