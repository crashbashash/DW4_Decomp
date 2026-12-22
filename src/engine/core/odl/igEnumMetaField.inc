namespace Gap {
namespace Core {

igMetaObject *igEnumMetaField::_Meta;
igEnumMetaField *igEnumMetaField::_MetaField;
igMetaField *igEnumMetaField::k_getMetaEnumFunction;

igEnumMetaField *igEnumMetaField::_instantiateFromPool(igMemoryPool *pool)
{
    igEnumMetaField *field;

    if (ArkCore->_isBootstrapped != 0) {
        arkRegister();
        field = (igEnumMetaField *)_Meta->createInstance(pool);
    } else {
        field = new (0, pool) igEnumMetaField(true);
        field->initDefaults();
        field->userInstantiate(0);
    }
    return field;
}

igObject *igEnumMetaField::createCopy(CopyMethod copyMethod) const
{
    if (ArkCore->_isBootstrapped != 0) {
        arkRegister();
        return igObject::createCopy(copyMethod);
    }
    return new (0) igEnumMetaField(*this);
}

igMetaObject *igEnumMetaField::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igEnumMetaField::retrieveVTablePointer()
{
    igEnumMetaField temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igEnumMetaField::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igEnumMetaField::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { arkRegisterMetaValidate, 0 };

    return igArkRegister(
        false,
        &_Meta,
        igMetaField::arkRegisterInternal,
        igMetaField::getClassMeta,
        getClassMetaSafe,
        "igEnumMetaField",
        sizeof(igEnumMetaField),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void igEnumMetaField::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igRawRefMetaField::_instantiateFromPool };
    static const char *names[] = { "_getMetaEnumFunction" };
    static igMetaField **enumStorage[] = { &k_getMetaEnumFunction };
    static int offsets[] = { 52 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 1);
    {
        igRawRefMetaField *metaField = (igRawRefMetaField *)metaObject->getIndexedMetaField(start + 0);
        metaField->_persistent = 0;
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}

void igEnumMetaField::arkRegisterMetaValidate()
{
    igEnumMetaField *metaField;

    if (_MetaField == 0) {
        _MetaField = (igEnumMetaField *)_Meta->createInstance(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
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

igEnumMetaField *igEnumMetaField::getMetaField()
{
    if (_MetaField == 0)
        arkRegister();
    return _MetaField;
}
}
}
