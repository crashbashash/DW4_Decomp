namespace Gap {
namespace Core {

igMetaObject *igMemoryRefMetaField::_Meta;
igMemoryRefMetaField *igMemoryRefMetaField::_MetaField;
igMetaField *igMemoryRefMetaField::k_shallowCopyMethod;
igMetaField *igMemoryRefMetaField::k_memSize;
igMetaField *igMemoryRefMetaField::k_memType;
igMetaField *igMemoryRefMetaField::k_releaseOnCopy;
igMetaField *igMemoryRefMetaField::k_releaseOnReset;
igMetaField *igMemoryRefMetaField::k_resetMethod;
igMetaField *igMemoryRefMetaField::k_refCounted;
igMetaField *igMemoryRefMetaField::k_alignmentType;
igMetaField *igMemoryRefMetaField::k_memTypeRef;
igMetaField *igMemoryRefMetaField::k_poolName;

igMemoryRefMetaField *igMemoryRefMetaField::_instantiateFromPool(igMemoryPool *pool)
{
    igMemoryRefMetaField *field;

    if (ArkCore->_isBootstrapped) {
        arkRegister();
        field = (igMemoryRefMetaField *)_Meta->createInstance(pool);
    } else {
        field = new (0, pool) igMemoryRefMetaField(true);
        field->initDefaults();
        field->userInstantiate(0);
    }
    return field;
}

igObject *igMemoryRefMetaField::createCopy(CopyMethod copyMethod) const
{
    if (ArkCore->_isBootstrapped) {
        arkRegister();
        return igObject::createCopy(copyMethod);
    }
    return new (0) igMemoryRefMetaField(*this);
}

igMetaObject *igMemoryRefMetaField::getClassTypeSafe()
{
    if (_Meta == 0 || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igMemoryRefMetaField::retrieveVTablePointer()
{
    igMemoryRefMetaField temporary;
    return *(void **)((char *)&temporary + ArkCore->getVTableOffset());
}

void igMemoryRefMetaField::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igMemoryRefMetaField::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igMetaField::arkRegister, arkRegisterMetaValidate, 0 };

    return igArkRegister(
        false,
        &_Meta,
        igRefMetaField::arkRegisterInternal,
        igRefMetaField::getClassMeta,
        getClassMetaSafe,
        "igMemoryRefMetaField",
        sizeof(igMemoryRefMetaField),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void igMemoryRefMetaField::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igBoolMetaField::_instantiateFromPool, (FieldFactory)igBoolMetaField::_instantiateFromPool, (FieldFactory)igBoolMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igStringMetaField::_instantiateFromPool };
    static const char *names[] = { "_memSize", "_memType", "_releaseOnCopy", "_releaseOnReset", "_refCounted", "_alignmentType", "_memTypeRef", "_poolName" };
    static igMetaField **enumStorage[] = { &k_memSize, &k_memType, &k_releaseOnCopy, &k_releaseOnReset, &k_refCounted, &k_alignmentType, &k_memTypeRef, &k_poolName };
    static int offsets[] = { 56, 60, 64, 65, 66, 68, 72, 76 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 8);
    {
        igCharMetaField *metaField = (igCharMetaField *)metaObject->getMetaField("_shallowCopyMethod");
        int metaIndex = metaObject->_metaFields->find(metaField);
        metaField = (igCharMetaField *)metaField->createCopy(kDeepCopy);
        metaField->setDefault(2);
        metaField->_externalEnumStorage = &k_shallowCopyMethod;
        metaObject->validateAndSetMetaField(metaIndex, metaField);
        metaField->release();
    }
    {
        igIntMetaField *metaField = (igIntMetaField *)metaObject->getIndexedMetaField(start + 0);
        metaField->_persistent = 0;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 1);
        metaField->_metaObject = igMetaField::getClassTypeLazy();
        metaField->_refCounted = 0;
        metaField->_deepCopyMethod = igMetaField::kCopyByReference;
    }
    {
        igBoolMetaField *metaField = (igBoolMetaField *)metaObject->getIndexedMetaField(start + 2);
        metaField->setDefault(1);
    }
    {
        igBoolMetaField *metaField = (igBoolMetaField *)metaObject->getIndexedMetaField(start + 3);
        metaField->setDefault(1);
    }
    {
        __internalNonRefCountedObjectList *metaFields = metaObject->_metaFields;
        int metaIndex = metaFields->find(metaObject->getMetaField("_resetMethod"));
        igEnumMetaField *metaField = igEnumMetaField::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
        metaField->setBasicProperties("_resetMethod", &k_resetMethod, 36, metaObject);
        metaField->setDefault(3);
        metaField->_getMetaEnumFunction = igMetaField::getResetTypeMetaEnum;
        metaField->_externalEnumStorage = &k_resetMethod;
        metaObject->validateAndSetMetaField(metaIndex, metaField);
        metaField->release();
    }
    {
        igBoolMetaField *metaField = (igBoolMetaField *)metaObject->getIndexedMetaField(start + 4);
        metaField->setDefault(1);
    }
    {
        igIntMetaField *metaField = (igIntMetaField *)metaObject->getIndexedMetaField(start + 5);
        metaField->setDefault(-1);
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 6);
        metaField->_metaObject = igMetaField::getClassTypeLazy();
        metaField->_deepCopyMethod = igMetaField::kCopyByReference;
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}

void igMemoryRefMetaField::arkRegisterMetaValidate()
{
    igMemoryRefMetaField *metaField;

    if (_MetaField == 0) {
        _MetaField = (igMemoryRefMetaField *)_Meta->createInstance(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
        metaField = _MetaField;
        if (metaField != 0) {
            getMetaFieldTypes()->append(metaField);
            {
                igObject *held = _MetaField;
                held->release();
            }
            _MetaField->_internalIndex = (short)(getMetaFieldTypes()->_count - 1);
            _MetaField->validate();
        }
    }
}

igMemoryRefMetaField *igMemoryRefMetaField::getMetaField()
{
    if (_MetaField == 0)
        arkRegister();
    return _MetaField;
}
}
}
