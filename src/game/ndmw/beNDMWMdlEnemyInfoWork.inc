namespace Gap {
namespace Bec {

igMetaObject *beNDMWMdlEnemyInfoWork::_Meta;

beNDMWMdlEnemyInfoWork *beNDMWMdlEnemyInfoWork::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (beNDMWMdlEnemyInfoWork *)_Meta->createInstance(pool);
}

igMetaObject *beNDMWMdlEnemyInfoWork::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beNDMWMdlEnemyInfoWork::retrieveVTablePointer()
{
    beNDMWMdlEnemyInfoWork temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void beNDMWMdlEnemyInfoWork::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beNDMWMdlEnemyInfoWork::arkRegisterInternal()
{
    NdmwLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        beNDMWMdlPEBaseInfoWork::arkRegisterInternal,
        beNDMWMdlPEBaseInfoWork::getClassMeta,
        getClassMetaSafe,
        "beNDMWMdlEnemyInfoWork",
        sizeof(beNDMWMdlEnemyInfoWork),
        retrieveVTablePointer,
        0,
        0,
        0
    );
}
}
}

