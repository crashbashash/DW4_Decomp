namespace Gap {
namespace Opt {

igMetaObject *igItemInterface::_Meta;
igMetaField *igItemInterface::k_itemDataBaseList;
igMetaField *igItemInterface::k_metaList;
igMetaField *igItemInterface::k_itemList;
igMetaField *igItemInterface::k_itemNameList;
igMetaField *igItemInterface::k_currentKnownItem;

igMetaObject *igItemInterface::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *igItemInterface::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igItemInterface::retrieveVTablePointer()
{
    igItemInterface temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igItemInterface::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igItemInterface::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igItemDataBaseList::arkRegister, igMetaObjectList::arkRegister, igMetaObjectListList::arkRegister, igStringRefListList::arkRegister, 0 };

    BaseLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igInterface::arkRegisterInternal,
        igInterface::getClassMeta,
        getClassMetaSafe,
        "igItemInterface",
        sizeof(igItemInterface),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void igItemInterface::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igUnsignedIntMetaField::_instantiateFromPool };
    static const char *names[] = { "_itemDataBaseList", "_metaList", "_itemList", "_itemNameList", "_currentKnownItem" };
    static igMetaField **enumStorage[] = { &k_itemDataBaseList, &k_metaList, &k_itemList, &k_itemNameList, &k_currentKnownItem };
    static int offsets[] = { 32, 36, 40, 44, 48 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 5);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 0);
        metaField->_metaObject = igItemDataBaseList::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 1);
        metaField->_metaObject = igMetaObjectList::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 2);
        metaField->_metaObject = igMetaObjectListList::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 3);
        metaField->_metaObject = igStringRefListList::getClassTypeLazy();
        metaField->_construct = 1;
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
    igMetaObject::registerClassDestructor(_classDestructor);
}

void igItemInterface::_classDestructor()
{
    userArkUnregister();
}
}
}
