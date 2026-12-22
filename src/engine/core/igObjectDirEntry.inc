namespace Gap {
namespace Core {

igMetaObject *igObjectDirEntry::_Meta;
igMetaField *igObjectDirEntry::k_typeMeta;
igMetaField *igObjectDirEntry::k_typeMetaName;
igMetaField *igObjectDirEntry::k_majorVersion;
igMetaField *igObjectDirEntry::k_minorVersion;
igMetaField *igObjectDirEntry::k_ref;
igMetaField *igObjectDirEntry::k_typeMetaIndex;
igMetaField *igObjectDirEntry::k_memoryPoolHandle;

igObjectDirEntry *igObjectDirEntry::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (igObjectDirEntry *)_Meta->createInstance(pool);
}

igMetaObject *igObjectDirEntry::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igObjectDirEntry::retrieveVTablePointer()
{
    igObjectDirEntry temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igObjectDirEntry::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igObjectDirEntry::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igMetaObject::arkRegister, igObject::arkRegister, 0 };

    CoreLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igDirEntry::arkRegisterInternal,
        igDirEntry::getClassMeta,
        getClassMetaSafe,
        "igObjectDirEntry",
        sizeof(igObjectDirEntry),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

igMetaObject *igDirEntry::_Meta;
igMetaField *igDirEntry::k_index;
igMetaField *igDirEntry::k_resolveMethod;
igMetaField *igDirEntry::k_refType;
igMetaField *igDirEntry::k_ref;

igMetaObject *igObject::_Meta;

void igObjectDirEntry::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igStringMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool };
    static const char *names[] = { "_typeMeta", "_typeMetaName", "_majorVersion", "_minorVersion", "_typeMetaIndex", "_memoryPoolHandle" };
    static igMetaField **enumStorage[] = { &k_typeMeta, &k_typeMetaName, &k_majorVersion, &k_minorVersion, &k_typeMetaIndex, &k_memoryPoolHandle };
    static int offsets[] = { 28, 32, 36, 40, 48, 44 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 6);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 0);
        metaField->_metaObject = igMetaObject::getClassTypeLazy();
        metaField->_persistent = 0;
    }
    {
        igStringMetaField *metaField = (igStringMetaField *)metaObject->getIndexedMetaField(start + 1);
        metaField->setDefault("NoMeta");
        metaField->_destruct = 1;
        metaField->_persistent = 0;
    }
    {
        igIntMetaField *metaField = (igIntMetaField *)metaObject->getIndexedMetaField(start + 2);
        metaField->_persistent = 0;
    }
    {
        igIntMetaField *metaField = (igIntMetaField *)metaObject->getIndexedMetaField(start + 3);
        metaField->_persistent = 0;
    }
    {
        __internalNonRefCountedObjectList *metaFields = metaObject->_metaFields;
        int metaIndex = metaFields->find(metaObject->getMetaField("_ref"));
        igObjectRefMetaField *metaField = igObjectRefMetaField::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
        metaField->setBasicProperties("_ref", &k_ref, 24, metaObject);
        metaField->_metaObject = igObject::getClassMeta();
        metaField->setDefault(0);
        metaField->_persistent = 0;
        metaField->_externalEnumStorage = &k_ref;
        metaObject->validateAndSetMetaField(metaIndex, metaField);
        metaField->release();
    }
    {
        igIntMetaField *metaField = (igIntMetaField *)metaObject->getIndexedMetaField(start + 4);
        metaField->setDefault(-1);
    }
    {
        igIntMetaField *metaField = (igIntMetaField *)metaObject->getIndexedMetaField(start + 5);
        metaField->setDefault(-1);
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}

