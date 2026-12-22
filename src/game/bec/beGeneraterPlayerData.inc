namespace Gap {
namespace Bec {

igMetaObject *beGeneraterPlayerData::_Meta;
igMetaField *beGeneraterPlayerData::k_geneCount;
igMetaField *beGeneraterPlayerData::k_geneMaxCount;
igMetaField *beGeneraterPlayerData::k_itemDataList;
igMetaField *beGeneraterPlayerData::k_itemLastDataList;

igMetaObject *beGeneraterPlayerData::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beGeneraterPlayerData::retrieveVTablePointer()
{
    beGeneraterPlayerData temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void beGeneraterPlayerData::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beGeneraterPlayerData::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { beGeneraterItemDataList::arkRegister, 0 };

    BecLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igObject::arkRegisterInternal,
        igObject::getClassMeta,
        getClassMetaSafe,
        "beGeneraterPlayerData",
        sizeof(beGeneraterPlayerData),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void beGeneraterPlayerData::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool };
    static const char *names[] = { "_geneCount", "_geneMaxCount", "_itemDataList", "_itemLastDataList" };
    static igMetaField **enumStorage[] = { &k_geneCount, &k_geneMaxCount, &k_itemDataList, &k_itemLastDataList };
    static int offsets[] = { 8, 12, 16, 20 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 4);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 2);
        metaField->_metaObject = beGeneraterItemDataList::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 3);
        metaField->_metaObject = beGeneraterItemDataList::getClassTypeLazy();
        metaField->_construct = 1;
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}

