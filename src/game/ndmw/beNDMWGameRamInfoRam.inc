namespace Gap {
namespace Bec {

igMetaObject *beNDMWGameRamInfoRam::_Meta;

beNDMWGameRamInfoRam *beNDMWGameRamInfoRam::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (beNDMWGameRamInfoRam *)_Meta->createInstance(pool);
}

igMetaObject *beNDMWGameRamInfoRam::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beNDMWGameRamInfoRam::retrieveVTablePointer()
{
    beNDMWGameRamInfoRam temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void beNDMWGameRamInfoRam::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beNDMWGameRamInfoRam::arkRegisterInternal()
{
    NdmwLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        beBaseInfoRam::arkRegisterInternal,
        beBaseInfoRam::getClassMeta,
        getClassMetaSafe,
        "beNDMWGameRamInfoRam",
        sizeof(beNDMWGameRamInfoRam),
        retrieveVTablePointer,
        0,
        0,
        0
    );
}
}
}

