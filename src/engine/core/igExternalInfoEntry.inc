namespace Gap {
namespace Core {

igMetaObject *igExternalInfoEntry::_Meta;
igMetaField *igExternalInfoEntry::k_key;
igMetaField *igExternalInfoEntry::k_directoryIndex;
igMetaField *igExternalInfoEntry::k_infoName;

igExternalInfoEntry *igExternalInfoEntry::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (igExternalInfoEntry *)_Meta->createInstance(pool);
}

igMetaObject *igExternalInfoEntry::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igExternalInfoEntry::retrieveVTablePointer()
{
    igExternalInfoEntry temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igExternalInfoEntry::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igExternalInfoEntry::arkRegisterInternal()
{
    CoreLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igDirEntry::arkRegisterInternal,
        igDirEntry::getClassMeta,
        getClassMetaSafe,
        "igExternalInfoEntry",
        sizeof(igExternalInfoEntry),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        0
    );
}

void igExternalInfoEntry::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igStringMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igStringMetaField::_instantiateFromPool };
    static const char *names[] = { "_key", "_directoryIndex", "_infoName" };
    static igMetaField **enumStorage[] = { &k_key, &k_directoryIndex, &k_infoName };
    static int offsets[] = { 28, 32, 36 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 3);
    {
        igStringMetaField *metaField = (igStringMetaField *)metaObject->getIndexedMetaField(start + 0);
        metaField->setDefault(0);
    }
    {
        igIntMetaField *metaField = (igIntMetaField *)metaObject->getIndexedMetaField(start + 1);
        metaField->setDefault(-1);
    }
    {
        igStringMetaField *metaField = (igStringMetaField *)metaObject->getIndexedMetaField(start + 2);
        metaField->setDefault(0);
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}

