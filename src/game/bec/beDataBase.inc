namespace Gap {
namespace Bec {

/* A beDataBase is a table of records (rows). Its cells are split by type into six data lists (char,
 * short, int, float, bool, string); each data list is paired with an "offset list" that names the
 * table's columns for that type. A cell of record R and column C is stored row-major at index
 * (columnCount * R + C) of the matching data list. The record getters look a cell up by column name. */
igMetaObject *beDataBase::_Meta;
igMetaField *beDataBase::k_charOffsetList;
igMetaField *beDataBase::k_charData;
igMetaField *beDataBase::k_shortOffsetList;
igMetaField *beDataBase::k_shortData;
igMetaField *beDataBase::k_intOffsetList;
igMetaField *beDataBase::k_intData;
igMetaField *beDataBase::k_floatOffsetList;
igMetaField *beDataBase::k_floatData;
igMetaField *beDataBase::k_boolOffsetList;
igMetaField *beDataBase::k_boolData;
igMetaField *beDataBase::k_stringOffsetList;
igMetaField *beDataBase::k_stringData;

igMetaObject *beDataBase::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *beDataBase::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beDataBase::retrieveVTablePointer()
{
    beDataBase temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void beDataBase::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beDataBase::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igNamedObjectList::arkRegister, igCharList::arkRegister, igShortList::arkRegister, igIntList::arkRegister, igFloatList::arkRegister, igBoolList::arkRegister, 0 };

    _libBec_Init();
    return igArkRegister(
        false,
        &_Meta,
        igObject::arkRegisterInternal,
        igObject::getClassMeta,
        getClassMetaSafe,
        "beDataBase",
        sizeof(beDataBase),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void beDataBase::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool };
    static const char *names[] = { "_charOffsetList", "_charData", "_shortOffsetList", "_shortData", "_intOffsetList", "_intData", "_floatOffsetList", "_floatData", "_boolOffsetList", "_boolData", "_stringOffsetList", "_stringData" };
    static igMetaField **enumStorage[] = { &k_charOffsetList, &k_charData, &k_shortOffsetList, &k_shortData, &k_intOffsetList, &k_intData, &k_floatOffsetList, &k_floatData, &k_boolOffsetList, &k_boolData, &k_stringOffsetList, &k_stringData };
    static int offsets[] = { 8, 12, 16, 20, 24, 28, 32, 36, 40, 44, 48, 52 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 12);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 0);
        metaField->_metaObject = igNamedObjectList::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 1);
        metaField->_metaObject = igCharList::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 2);
        metaField->_metaObject = igNamedObjectList::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 3);
        metaField->_metaObject = igShortList::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 4);
        metaField->_metaObject = igNamedObjectList::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 5);
        metaField->_metaObject = igIntList::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 6);
        metaField->_metaObject = igNamedObjectList::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 7);
        metaField->_metaObject = igFloatList::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 8);
        metaField->_metaObject = igNamedObjectList::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 9);
        metaField->_metaObject = igBoolList::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 10);
        metaField->_metaObject = igNamedObjectList::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 11);
        metaField->_metaObject = igNamedObjectList::getClassTypeLazy();
        metaField->_construct = 1;
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}

