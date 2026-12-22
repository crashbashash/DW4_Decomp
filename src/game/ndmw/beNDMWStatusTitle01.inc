namespace Gap {
namespace Bec {

igMetaObject *beNDMWStatusTitle01::_Meta;

beNDMWStatusTitle01 *beNDMWStatusTitle01::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (beNDMWStatusTitle01 *)_Meta->createInstance(pool);
}

igMetaObject *beNDMWStatusTitle01::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beNDMWStatusTitle01::retrieveVTablePointer()
{
    beNDMWStatusTitle01 temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void beNDMWStatusTitle01::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beNDMWStatusTitle01::arkRegisterInternal()
{
    NdmwLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        beNDMWWindowTitle::arkRegisterInternal,
        beNDMWWindowTitle::getClassMeta,
        getClassMetaSafe,
        "beNDMWStatusTitle01",
        sizeof(beNDMWStatusTitle01),
        retrieveVTablePointer,
        0,
        0,
        0
    );
}
}
}

