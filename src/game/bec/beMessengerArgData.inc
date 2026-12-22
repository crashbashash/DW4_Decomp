namespace Gap {
namespace Bec {

igMetaObject *beMessengerArgData::_Meta;
igMetaField *beMessengerArgData::k_isRunCheck;
igMetaField *beMessengerArgData::k_debugString;
igMetaField *beMessengerArgData::k_boolList;
igMetaField *beMessengerArgData::k_intList;
igMetaField *beMessengerArgData::k_floatList;
igMetaField *beMessengerArgData::k_longList;
igMetaField *beMessengerArgData::k_vec3fList;
igMetaField *beMessengerArgData::k_matrix44fList;
igMetaField *beMessengerArgData::k_objectList;
igMetaField *beMessengerArgData::k_stringList;

beMessengerArgData *beMessengerArgData::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (beMessengerArgData *)_Meta->createInstance(pool);
}

igMetaObject *beMessengerArgData::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *beMessengerArgData::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beMessengerArgData::retrieveVTablePointer()
{
    beMessengerArgData temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void beMessengerArgData::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beMessengerArgData::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igBoolList::arkRegister, igIntList::arkRegister, igFloatList::arkRegister, igLongList::arkRegister, igVec3fList::arkRegister, igMatrix44fList::arkRegister, igObjectList::arkRegister, igStringRefList::arkRegister, 0 };

    BecLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igObject::arkRegisterInternal,
        igObject::getClassMeta,
        getClassMetaSafe,
        "beMessengerArgData",
        sizeof(beMessengerArgData),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void beMessengerArgData::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igBoolMetaField::_instantiateFromPool, (FieldFactory)igStringMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool };
    static const char *names[] = { "_isRunCheck", "_debugString", "_boolList", "_intList", "_floatList", "_longList", "_vec3fList", "_matrix44fList", "_objectList", "_stringList" };
    static igMetaField **enumStorage[] = { &k_isRunCheck, &k_debugString, &k_boolList, &k_intList, &k_floatList, &k_longList, &k_vec3fList, &k_matrix44fList, &k_objectList, &k_stringList };
    static int offsets[] = { 8, 12, 16, 20, 24, 28, 32, 36, 40, 44 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 10);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 2);
        metaField->_metaObject = igBoolList::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 3);
        metaField->_metaObject = igIntList::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 4);
        metaField->_metaObject = igFloatList::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 5);
        metaField->_metaObject = igLongList::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 6);
        metaField->_metaObject = igVec3fList::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 7);
        metaField->_metaObject = igMatrix44fList::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 8);
        metaField->_metaObject = igObjectList::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 9);
        metaField->_metaObject = igStringRefList::getClassTypeLazy();
        metaField->_construct = 1;
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}

