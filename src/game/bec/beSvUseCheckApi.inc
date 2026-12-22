namespace Gap {
namespace Bec {

igMetaObject *beSvUseCheckApi::_Meta;

beSvUseCheckApi *beSvUseCheckApi::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (beSvUseCheckApi *)_Meta->createInstance(pool);
}

igMetaObject *beSvUseCheckApi::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beSvUseCheckApi::retrieveVTablePointer()
{
    beSvUseCheckApi temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void beSvUseCheckApi::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beSvUseCheckApi::arkRegisterInternal()
{
    BecLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        beSaveApi::arkRegisterInternal,
        beSaveApi::getClassMeta,
        getClassMetaSafe,
        "beSvUseCheckApi",
        sizeof(beSvUseCheckApi),
        retrieveVTablePointer,
        0,
        0,
        0
    );
}
}
}

