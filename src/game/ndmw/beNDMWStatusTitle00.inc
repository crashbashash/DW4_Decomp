namespace Gap {
namespace Bec {

igMetaObject *beNDMWStatusTitle00::_Meta;

beNDMWStatusTitle00 *beNDMWStatusTitle00::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (beNDMWStatusTitle00 *)_Meta->createInstance(pool);
}

igMetaObject *beNDMWStatusTitle00::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beNDMWStatusTitle00::retrieveVTablePointer()
{
    beNDMWStatusTitle00 temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void beNDMWStatusTitle00::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beNDMWStatusTitle00::arkRegisterInternal()
{
    NdmwLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        beNDMWWindowTitle::arkRegisterInternal,
        beNDMWWindowTitle::getClassMeta,
        getClassMetaSafe,
        "beNDMWStatusTitle00",
        sizeof(beNDMWStatusTitle00),
        retrieveVTablePointer,
        0,
        0,
        0
    );
}
}
}

