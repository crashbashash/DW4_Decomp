namespace Gap {
namespace Bec {

igMetaObject *beNDMWGameRamInfo::_Meta;

beNDMWGameRamInfo *beNDMWGameRamInfo::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (beNDMWGameRamInfo *)_Meta->createInstance(pool);
}

igMetaObject *beNDMWGameRamInfo::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beNDMWGameRamInfo::retrieveVTablePointer()
{
    beNDMWGameRamInfo temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void beNDMWGameRamInfo::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beNDMWGameRamInfo::arkRegisterInternal()
{
    NdmwLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        beBaseInfo::arkRegisterInternal,
        beBaseInfo::getClassMeta,
        getClassMetaSafe,
        "beNDMWGameRamInfo",
        sizeof(beNDMWGameRamInfo),
        retrieveVTablePointer,
        0,
        0,
        0
    );
}
}
}

