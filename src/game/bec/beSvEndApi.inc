namespace Gap {
namespace Bec {

igMetaObject *beSvEndApi::_Meta;
igMetaField *beSvEndApi::k_orderType;

beSvEndApi *beSvEndApi::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (beSvEndApi *)_Meta->createInstance(pool);
}

igMetaObject *beSvEndApi::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beSvEndApi::retrieveVTablePointer()
{
    beSvEndApi temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void beSvEndApi::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beSvEndApi::arkRegisterInternal()
{
    BecLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        beSaveApi::arkRegisterInternal,
        beSaveApi::getClassMeta,
        getClassMetaSafe,
        "beSvEndApi",
        sizeof(beSvEndApi),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        0
    );
}

void beSvEndApi::arkRegisterInitialize()
{
    igMetaObject *metaObject = _Meta;	// cache in a local variable

    {
        igIntMetaField *metaField = (igIntMetaField *)metaObject->getMetaField("_orderType");
        int metaIndex = metaObject->_metaFields->find(metaField);
        metaField = (igIntMetaField *)metaField->cloneViaMetadata(1);
        metaField->setDefault(11);
        metaField->_externalEnumStorage = &k_orderType;
        metaObject->validateAndSetMetaField(metaIndex, metaField);
        metaField->release();
    }
}
}
}

