namespace Gap {
namespace Bec {

igMetaObject *beGeneraterItemData::_Meta;
igMetaField *beGeneraterItemData::k_dataList;

igMetaObject *beGeneraterItemData::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beGeneraterItemData::retrieveVTablePointer()
{
    beGeneraterItemData temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void beGeneraterItemData::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beGeneraterItemData::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { beGeneraterItemDataOneList::arkRegister, 0 };

    BecLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igNamedObject::arkRegisterInternal,
        igNamedObject::getClassMeta,
        getClassMetaSafe,
        "beGeneraterItemData",
        sizeof(beGeneraterItemData),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void beGeneraterItemData::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igObjectRefMetaField::_instantiateFromPool };
    static const char *names[] = { "_dataList" };
    static igMetaField **enumStorage[] = { &k_dataList };
    static int offsets[] = { 12 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 1);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 0);
        metaField->_metaObject = beGeneraterItemDataOneList::getClassTypeLazy();
        metaField->_construct = 1;
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}

