namespace Gap {
namespace Bec {

igMetaObject *beStaticInfoCtl::_Meta;
igMetaField *beStaticInfoCtl::k_staticInfoList;

beStaticInfoCtl *beStaticInfoCtl::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (beStaticInfoCtl *)_Meta->createInstance(pool);
}

igMetaObject *beStaticInfoCtl::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *beStaticInfoCtl::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beStaticInfoCtl::retrieveVTablePointer()
{
    beStaticInfoCtl temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void beStaticInfoCtl::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beStaticInfoCtl::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { beBaseInfoList::arkRegister, 0 };

    BecLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        beBaseInfoManager::arkRegisterInternal,
        beBaseInfoManager::getClassMeta,
        getClassMetaSafe,
        "beStaticInfoCtl",
        sizeof(beStaticInfoCtl),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void beStaticInfoCtl::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igObjectRefMetaField::_instantiateFromPool };
    static const char *names[] = { "_staticInfoList" };
    static igMetaField **enumStorage[] = { &k_staticInfoList };
    static int offsets[] = { 32 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 1);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 0);
        metaField->_metaObject = beBaseInfoList::getClassTypeLazy();
        metaField->_construct = 1;
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}

