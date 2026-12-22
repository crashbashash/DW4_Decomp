namespace Gap {
namespace Bec {

igMetaObject *beSelectCtrlInfoRamData::_Meta;
igMetaField *beSelectCtrlInfoRamData::k_name;
igMetaField *beSelectCtrlInfoRamData::k_isTateSelect;
igMetaField *beSelectCtrlInfoRamData::k_maxSelect;
igMetaField *beSelectCtrlInfoRamData::k_selectNo;
igMetaField *beSelectCtrlInfoRamData::k_work;

igMetaObject *beSelectCtrlInfoRamData::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beSelectCtrlInfoRamData::retrieveVTablePointer()
{
    beSelectCtrlInfoRamData temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}
}
}

namespace Gap {
namespace Bec {

void beSelectCtrlInfoRamData::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beSelectCtrlInfoRamData::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { beSelectCtrlInfoWork::arkRegister, 0 };

    BecLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        beBaseInfoData::arkRegisterInternal,
        beBaseInfoData::getClassMeta,
        getClassMetaSafe,
        "beSelectCtrlInfoRamData",
        sizeof(beSelectCtrlInfoRamData),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void beSelectCtrlInfoRamData::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igBoolMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool };
    static const char *names[] = { "_isTateSelect", "_maxSelect", "_selectNo", "_work" };
    static igMetaField **enumStorage[] = { &k_isTateSelect, &k_maxSelect, &k_selectNo, &k_work };
    static int offsets[] = { 16, 20, 24, 28 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 4);
    {
        igStringMetaField *metaField = (igStringMetaField *)metaObject->getMetaField("_name");
        int metaIndex = metaObject->_metaFields->find(metaField);
        metaField = (igStringMetaField *)metaField->cloneViaMetadata(1);
        metaField->setDefault("ONE");
        metaField->_externalEnumStorage = &k_name;
        metaObject->validateAndSetMetaField(metaIndex, metaField);
        metaField->release();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 3);
        metaField->_metaObject = beSelectCtrlInfoWork::getClassTypeLazy();
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}

