namespace Gap {
namespace Bec {

igMetaObject *beSvStartApi::_Meta;
igMetaField *beSvStartApi::k_orderType;

beSvStartApi *beSvStartApi::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (beSvStartApi *)_Meta->createInstance(pool);
}

igMetaObject *beSvStartApi::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beSvStartApi::retrieveVTablePointer()
{
    beSvStartApi temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void beSvStartApi::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beSvStartApi::arkRegisterInternal()
{
    BecLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        beSaveApi::arkRegisterInternal,
        beSaveApi::getClassMeta,
        getClassMetaSafe,
        "beSvStartApi",
        sizeof(beSvStartApi),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        0
    );
}

void beSvStartApi::arkRegisterInitialize()
{
    igMetaObject *metaObject = _Meta;	// cache in a local variable

    {
        igIntMetaField *metaField = (igIntMetaField *)metaObject->getMetaField("_orderType");
        int metaIndex = metaObject->_metaFields->find(metaField);
        metaField = (igIntMetaField *)metaField->cloneViaMetadata(1);
        metaField->setDefault(10);
        metaField->_externalEnumStorage = &k_orderType;
        metaObject->validateAndSetMetaField(metaIndex, metaField);
        metaField->release();
    }
}
}
}

