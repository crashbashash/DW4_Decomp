namespace Gap {
namespace Bec {

igMetaObject *beSaveUtil::_Meta;
igMetaField *beSaveUtil::k_api;
igMetaField *beSaveUtil::k_connectCheck;

beSaveUtil *beSaveUtil::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (beSaveUtil *)_Meta->createInstance(pool);
}

igMetaObject *beSaveUtil::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *beSaveUtil::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beSaveUtil::retrieveVTablePointer()
{
    beSaveUtil temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}
}
}

namespace Gap {
namespace Bec {

void beSaveUtil::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beSaveUtil::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { beSaveApi::arkRegister, beSvConnectCheck::arkRegister, 0 };

    BecLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        beBaseInfoManager::arkRegisterInternal,
        beBaseInfoManager::getClassMeta,
        getClassMetaSafe,
        "beSaveUtil",
        sizeof(beSaveUtil),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void beSaveUtil::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool };
    static const char *names[] = { "_api", "_connectCheck" };
    static igMetaField **enumStorage[] = { &k_api, &k_connectCheck };
    static int offsets[] = { 32, 36 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 2);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 0);
        metaField->_metaObject = beSaveApi::getClassTypeLazy();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 1);
        metaField->_metaObject = beSvConnectCheck::getClassTypeLazy();
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}

