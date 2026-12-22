namespace Gap {
namespace Core {

igMetaObject *igObjectStringMap::_Meta;
igMetaField *igObjectStringMap::k_names;
igMetaField *igObjectStringMap::k_data;

igMetaObject *igObjectStringMap::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *igObjectStringMap::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igObjectStringMap::retrieveVTablePointer()
{
    igObjectStringMap temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igObjectStringMap::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igObjectStringMap::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igNamedObjectList::arkRegister, igObjectList::arkRegister, 0 };

    CoreLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igObject::arkRegisterInternal,
        igObject::getClassMeta,
        getClassMetaSafe,
        "igObjectStringMap",
        sizeof(igObjectStringMap),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void igObjectStringMap::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool };
    static const char *names[] = { "_names", "_data" };
    static igMetaField **enumStorage[] = { &k_names, &k_data };
    static int offsets[] = { 8, 12 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 2);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 0);
        metaField->_metaObject = igNamedObjectList::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 1);
        metaField->_metaObject = igObjectList::getClassTypeLazy();
        metaField->_construct = 1;
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}

