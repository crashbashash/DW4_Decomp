namespace Gap {
namespace Bec {

igMetaObject *beSvFileFindApi::_Meta;

beSvFileFindApi *beSvFileFindApi::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (beSvFileFindApi *)_Meta->createInstance(pool);
}

igMetaObject *beSvFileFindApi::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beSvFileFindApi::retrieveVTablePointer()
{
    beSvFileFindApi temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void beSvFileFindApi::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beSvFileFindApi::arkRegisterInternal()
{
    BecLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        beSaveApi::arkRegisterInternal,
        beSaveApi::getClassMeta,
        getClassMetaSafe,
        "beSvFileFindApi",
        sizeof(beSvFileFindApi),
        retrieveVTablePointer,
        0,
        0,
        0
    );
}
}
}

