namespace Gap {
namespace Bec {

igMetaObject *beNDMWStatusCtrlD0::_Meta;
igMetaField *beNDMWStatusCtrlD0::k_isBankFolder;
igMetaField *beNDMWStatusCtrlD0::k_kindList;
igMetaField *beNDMWStatusCtrlD0::k_isAbType;
igMetaField *beNDMWStatusCtrlD0::k_isEquipDisable;
igMetaField *beNDMWStatusCtrlD0::k_isUnknownEnable;
igMetaField *beNDMWStatusCtrlD0::k_isUnknownDisable;
igMetaField *beNDMWStatusCtrlD0::k_isAutoClose;
igMetaField *beNDMWStatusCtrlD0::k_decideList;

beNDMWStatusCtrlD0 *beNDMWStatusCtrlD0::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (beNDMWStatusCtrlD0 *)_Meta->createInstance(pool);
}

igMetaObject *beNDMWStatusCtrlD0::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beNDMWStatusCtrlD0::retrieveVTablePointer()
{
    beNDMWStatusCtrlD0 temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void beNDMWStatusCtrlD0::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beNDMWStatusCtrlD0::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igIntList::arkRegister, igBoolList::arkRegister, 0 };

    NdmwLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        beNDMWListCtrl::arkRegisterInternal,
        beNDMWListCtrl::getClassMeta,
        getClassMetaSafe,
        "beNDMWStatusCtrlD0",
        sizeof(beNDMWStatusCtrlD0),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void beNDMWStatusCtrlD0::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igBoolMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igBoolMetaField::_instantiateFromPool, (FieldFactory)igBoolMetaField::_instantiateFromPool, (FieldFactory)igBoolMetaField::_instantiateFromPool, (FieldFactory)igBoolMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool };
    static const char *names[] = { "_isBankFolder", "_kindList", "_isAbType", "_isEquipDisable", "_isUnknownEnable", "_isUnknownDisable", "_isAutoClose", "_decideList" };
    static igMetaField **enumStorage[] = { &k_isBankFolder, &k_kindList, &k_isAbType, &k_isEquipDisable, &k_isUnknownEnable, &k_isUnknownDisable, &k_isAutoClose, &k_decideList };
    static int offsets[] = { 96, 100, 104, 108, 109, 110, 111, 112 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 8);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 1);
        metaField->_metaObject = igIntList::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igBoolMetaField *metaField = (igBoolMetaField *)metaObject->getIndexedMetaField(start + 6);
        metaField->setDefault(1);
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 7);
        metaField->_metaObject = igBoolList::getClassTypeLazy();
        metaField->_construct = 1;
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}

