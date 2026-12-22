namespace Gap {
namespace Bec {

igMetaObject *beNDMWStatusTitle04::_Meta;

beNDMWStatusTitle04 *beNDMWStatusTitle04::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (beNDMWStatusTitle04 *)_Meta->createInstance(pool);
}

igMetaObject *beNDMWStatusTitle04::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beNDMWStatusTitle04::retrieveVTablePointer()
{
    beNDMWStatusTitle04 temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void beNDMWStatusTitle04::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beNDMWStatusTitle04::arkRegisterInternal()
{
    NdmwLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        beNDMWWindowTitle::arkRegisterInternal,
        beNDMWWindowTitle::getClassMeta,
        getClassMetaSafe,
        "beNDMWStatusTitle04",
        sizeof(beNDMWStatusTitle04),
        retrieveVTablePointer,
        0,
        0,
        0
    );
}
}
}

