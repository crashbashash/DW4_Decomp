namespace Gap {
namespace Core {

igMetaObject *igObjectRefMetaField::_Meta;
igObjectRefMetaField *igObjectRefMetaField::_MetaField;
igMetaField *igObjectRefMetaField::k_metaObject;
igMetaField *igObjectRefMetaField::k_refCounted;
igMetaField *igObjectRefMetaField::k_poolName;

/* Same factory shape for an igObjectRefMetaField (68-byte instance). */
igObjectRefMetaField *igObjectRefMetaField::_instantiateFromPool(igMemoryPool *pool)
{
    igObjectRefMetaField *field;

    if (ArkCore->_isBootstrapped) {
        arkRegister();
        field = (igObjectRefMetaField *)_Meta->createInstance(pool);
    } else {
        field = new (0, pool) igObjectRefMetaField(true);
        field->initDefaults();
        field->userInstantiate(0);
    }
    return field;
}

igObject *igObjectRefMetaField::createCopy(CopyMethod copyMethod) const
{
    if (ArkCore->_isBootstrapped) {
        arkRegister();
        return igObject::createCopy(copyMethod);
    }
    return new (0) igObjectRefMetaField(*this);
}

igMetaObject *igObjectRefMetaField::getClassTypeSafe()
{
    if (_Meta == 0 || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igObjectRefMetaField::retrieveVTablePointer()
{
    igObjectRefMetaField temporary;
    return *(void **)((char *)&temporary + ArkCore->getVTableOffset());
}

void igObjectRefMetaField::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igObjectRefMetaField::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igMetaObject::arkRegister, arkRegisterMetaValidate, 0 };

    return igArkRegister(
        false,
        &_Meta,
        igRefMetaField::arkRegisterInternal,
        igRefMetaField::getClassMeta,
        getClassMetaSafe,
        "igObjectRefMetaField",
        sizeof(igObjectRefMetaField),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void igObjectRefMetaField::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)_instantiateFromPool, (FieldFactory)igBoolMetaField::_instantiateFromPool, (FieldFactory)igStringMetaField::_instantiateFromPool };
    static const char *names[] = { "_metaObject", "_refCounted", "_poolName" };
    static igMetaField **enumStorage[] = { &k_metaObject, &k_refCounted, &k_poolName };
    static int offsets[] = { 56, 60, 64 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 3);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 0);
        metaField->_metaObject = igMetaObject::getClassTypeLazy();
        metaField->_refCounted = 0;
        metaField->_deepCopyMethod = igMetaField::kCopyByReference;
        metaField->_shallowCopyMethod = igMetaField::kCopyByReference;
    }
    {
        igBoolMetaField *metaField = (igBoolMetaField *)metaObject->getIndexedMetaField(start + 1);
        metaField->setDefault(1);
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}

void igObjectRefMetaField::arkRegisterMetaValidate()
{
    igObjectRefMetaField *metaField;

    if (_MetaField == 0) {
        _MetaField = (igObjectRefMetaField *)_Meta->createInstance(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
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

igObjectRefMetaField *igObjectRefMetaField::getMetaField()
{
    if (_MetaField == 0)
        arkRegister();
    return _MetaField;
}
}
}
