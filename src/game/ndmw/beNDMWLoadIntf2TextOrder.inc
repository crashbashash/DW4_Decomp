namespace Gap {
namespace Bec {

igMetaObject *beNDMWLoadIntf2TextOrder::_Meta;
igMetaField *beNDMWLoadIntf2TextOrder::k_name;
igMetaField *beNDMWLoadIntf2TextOrder::k_messenger;
igMetaField *beNDMWLoadIntf2TextOrder::k_lua;

beNDMWLoadIntf2TextOrder *beNDMWLoadIntf2TextOrder::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (beNDMWLoadIntf2TextOrder *)_Meta->createInstance(pool);
}

igMetaObject *beNDMWLoadIntf2TextOrder::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *beNDMWLoadIntf2TextOrder::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beNDMWLoadIntf2TextOrder::retrieveVTablePointer()
{
    beNDMWLoadIntf2TextOrder temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void beNDMWLoadIntf2TextOrder::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beNDMWLoadIntf2TextOrder::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { beMessenger::arkRegister, beLua::arkRegister, 0 };

    NdmwLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        beBaseInfoData::arkRegisterInternal,
        beBaseInfoData::getClassMeta,
        getClassMetaSafe,
        "beNDMWLoadIntf2TextOrder",
        sizeof(beNDMWLoadIntf2TextOrder),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void beNDMWLoadIntf2TextOrder::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool };
    static const char *names[] = { "_messenger", "_lua" };
    static igMetaField **enumStorage[] = { &k_messenger, &k_lua };
    static int offsets[] = { 16, 20 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 2);
    {
        igStringMetaField *metaField = (igStringMetaField *)metaObject->getMetaField("_name");
        int metaIndex = metaObject->_metaFields->find(metaField);
        metaField = (igStringMetaField *)metaField->cloneViaMetadata(1);
        metaField->setDefault("TEXTORDER");
        metaField->_externalEnumStorage = &k_name;
        metaObject->validateAndSetMetaField(metaIndex, metaField);
        metaField->release();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 0);
        metaField->_metaObject = beMessenger::getClassTypeLazy();
        metaField->_refCounted = 0;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 1);
        metaField->_metaObject = beLua::getClassTypeLazy();
        metaField->_refCounted = 0;
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}

