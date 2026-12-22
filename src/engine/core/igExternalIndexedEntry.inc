namespace Gap {
namespace Core {

igMetaObject *igExternalIndexedEntry::_Meta;
igMetaField *igExternalIndexedEntry::k_directoryIndex;
igMetaField *igExternalIndexedEntry::k_entryIndex;
igMetaField *igExternalIndexedEntry::k_entryType;
igMetaField *igExternalIndexedEntry::k_entryTypeIndex;
igMetaField *igExternalIndexedEntry::k_objectType;
igMetaField *igExternalIndexedEntry::k_objectTypeIndex;

igMetaObject *igExternalIndexedEntry::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igExternalIndexedEntry::retrieveVTablePointer()
{
    igExternalIndexedEntry temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igExternalIndexedEntry::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igExternalIndexedEntry::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igMetaObject::arkRegister, 0 };

    CoreLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igDirEntry::arkRegisterInternal,
        igDirEntry::getClassMeta,
        getClassMetaSafe,
        "igExternalIndexedEntry",
        sizeof(igExternalIndexedEntry),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void igExternalIndexedEntry::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool };
    static const char *names[] = { "_directoryIndex", "_entryIndex", "_entryType", "_entryTypeIndex", "_objectType", "_objectTypeIndex" };
    static igMetaField **enumStorage[] = { &k_directoryIndex, &k_entryIndex, &k_entryType, &k_entryTypeIndex, &k_objectType, &k_objectTypeIndex };
    static int offsets[] = { 28, 32, 36, 40, 44, 48 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 6);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 2);
        metaField->_metaObject = igMetaObject::getClassTypeLazy();
        metaField->_persistent = 0;
    }
    {
        igIntMetaField *metaField = (igIntMetaField *)metaObject->getIndexedMetaField(start + 3);
        metaField->setDefault(-1);
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 4);
        metaField->_metaObject = igMetaObject::getClassTypeLazy();
        metaField->_persistent = 0;
    }
    {
        igIntMetaField *metaField = (igIntMetaField *)metaObject->getIndexedMetaField(start + 5);
        metaField->setDefault(-1);
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}

