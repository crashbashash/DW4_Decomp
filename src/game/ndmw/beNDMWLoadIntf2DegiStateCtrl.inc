namespace Gap {
namespace Bec {

igMetaObject *beNDMWLoadIntf2DegiStateCtrl::_Meta;
igMetaField *beNDMWLoadIntf2DegiStateCtrl::k_name;
igMetaField *beNDMWLoadIntf2DegiStateCtrl::k_statDataList;

beNDMWLoadIntf2DegiStateCtrl *beNDMWLoadIntf2DegiStateCtrl::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (beNDMWLoadIntf2DegiStateCtrl *)_Meta->createInstance(pool);
}

igMetaObject *beNDMWLoadIntf2DegiStateCtrl::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *beNDMWLoadIntf2DegiStateCtrl::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beNDMWLoadIntf2DegiStateCtrl::retrieveVTablePointer()
{
    beNDMWLoadIntf2DegiStateCtrl temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void beNDMWLoadIntf2DegiStateCtrl::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beNDMWLoadIntf2DegiStateCtrl::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { beNDMWLoadIntf2DegiStateList::arkRegister, 0 };

    NdmwLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        beBaseInfoData::arkRegisterInternal,
        beBaseInfoData::getClassMeta,
        getClassMetaSafe,
        "beNDMWLoadIntf2DegiStateCtrl",
        sizeof(beNDMWLoadIntf2DegiStateCtrl),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void beNDMWLoadIntf2DegiStateCtrl::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igObjectRefMetaField::_instantiateFromPool };
    static const char *names[] = { "_statDataList" };
    static igMetaField **enumStorage[] = { &k_statDataList };
    static int offsets[] = { 16 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 1);
    {
        igStringMetaField *metaField = (igStringMetaField *)metaObject->getMetaField("_name");
        int metaIndex = metaObject->_metaFields->find(metaField);
        metaField = (igStringMetaField *)metaField->cloneViaMetadata(1);
        metaField->setDefault("DEGISTATECTRL");
        metaField->_externalEnumStorage = &k_name;
        metaObject->validateAndSetMetaField(metaIndex, metaField);
        metaField->release();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 0);
        metaField->_metaObject = beNDMWLoadIntf2DegiStateList::getClassTypeLazy();
        metaField->_construct = 1;
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}

