namespace Gap {
namespace Bec {

igMetaObject *beSvFormatApi::_Meta;

beSvFormatApi *beSvFormatApi::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (beSvFormatApi *)_Meta->createInstance(pool);
}

igMetaObject *beSvFormatApi::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beSvFormatApi::retrieveVTablePointer()
{
    beSvFormatApi temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void beSvFormatApi::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beSvFormatApi::arkRegisterInternal()
{
    BecLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        beSaveApi::arkRegisterInternal,
        beSaveApi::getClassMeta,
        getClassMetaSafe,
        "beSvFormatApi",
        sizeof(beSvFormatApi),
        retrieveVTablePointer,
        0,
        0,
        0
    );
}
}
}

