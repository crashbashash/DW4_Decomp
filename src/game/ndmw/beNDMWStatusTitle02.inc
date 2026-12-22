namespace Gap {
namespace Bec {

igMetaObject *beNDMWStatusTitle02::_Meta;

beNDMWStatusTitle02 *beNDMWStatusTitle02::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (beNDMWStatusTitle02 *)_Meta->createInstance(pool);
}

igMetaObject *beNDMWStatusTitle02::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beNDMWStatusTitle02::retrieveVTablePointer()
{
    beNDMWStatusTitle02 temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void beNDMWStatusTitle02::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beNDMWStatusTitle02::arkRegisterInternal()
{
    NdmwLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        beNDMWWindowTitle::arkRegisterInternal,
        beNDMWWindowTitle::getClassMeta,
        getClassMetaSafe,
        "beNDMWStatusTitle02",
        sizeof(beNDMWStatusTitle02),
        retrieveVTablePointer,
        0,
        0,
        0
    );
}
}
}

