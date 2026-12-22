namespace Gap {
namespace Core {

igMetaObject *igExternalDirEntry::_Meta;
igMetaField *igExternalDirEntry::k_ref;
igMetaField *igExternalDirEntry::k_directoryName;
igMetaField *igExternalDirEntry::k_entryName;
igMetaField *igExternalDirEntry::k_entryIndex;
igMetaField *igExternalDirEntry::k_externalFilePath;

igMetaObject *igExternalDirEntry::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igExternalDirEntry::retrieveVTablePointer()
{
    igExternalDirEntry temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igExternalDirEntry::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igExternalDirEntry::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igObject::arkRegister, 0 };

    CoreLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igDirEntry::arkRegisterInternal,
        igDirEntry::getClassMeta,
        getClassMetaSafe,
        "igExternalDirEntry",
        sizeof(igExternalDirEntry),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void igExternalDirEntry::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igStringMetaField::_instantiateFromPool, (FieldFactory)igStringMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igStringMetaField::_instantiateFromPool };
    static const char *names[] = { "_directoryName", "_entryName", "_entryIndex", "_externalFilePath" };
    static igMetaField **enumStorage[] = { &k_directoryName, &k_entryName, &k_entryIndex, &k_externalFilePath };
    static int offsets[] = { 28, 32, 36, 40 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 4);
    {
        __internalNonRefCountedObjectList *metaFields = metaObject->_metaFields;
        int metaIndex = metaFields->find(metaObject->getMetaField("_ref"));
        igObjectRefMetaField *metaField = igObjectRefMetaField::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
        metaField->setBasicProperties("_ref", &k_ref, 24, metaObject);
        metaField->_metaObject = igObject::getClassMeta();
        metaField->_persistent = 0;
        metaField->_externalEnumStorage = &k_ref;
        metaObject->validateAndSetMetaField(metaIndex, metaField);
        metaField->release();
    }
    {
        igStringMetaField *metaField = (igStringMetaField *)metaObject->getIndexedMetaField(start + 0);
        metaField->setDefault("Intrinsic");
    }
    {
        igStringMetaField *metaField = (igStringMetaField *)metaObject->getIndexedMetaField(start + 1);
        metaField->setDefault("default");
    }
    {
        igStringMetaField *metaField = (igStringMetaField *)metaObject->getIndexedMetaField(start + 3);
        metaField->setDefault("");
        metaField->_persistent = 0;
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}

