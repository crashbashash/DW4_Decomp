namespace Gap {
namespace Core {

igMetaObject *igRawRefMetaField::_Meta;
igRawRefMetaField *igRawRefMetaField::_MetaField;

igRawRefMetaField *igRawRefMetaField::_instantiateFromPool(igMemoryPool *pool)
{
    igRawRefMetaField *field;

    if (ArkCore->_isBootstrapped != 0) {
        arkRegister();
        field = (igRawRefMetaField *)_Meta->createInstance(pool);
    } else {
        field = new (0, pool) igRawRefMetaField(true);
        field->initDefaults();
        field->userInstantiate(0);
    }
    return field;
}

igObject *igRawRefMetaField::createCopy(CopyMethod copyMethod) const
{
    if (ArkCore->_isBootstrapped != 0) {
        arkRegister();
        return igObject::createCopy(copyMethod);
    }
    return new (0) igRawRefMetaField(*this);
}

igMetaObject *igRawRefMetaField::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *igRawRefMetaField::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igRawRefMetaField::retrieveVTablePointer()
{
    igRawRefMetaField temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igRawRefMetaField::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igRawRefMetaField::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { arkRegisterMetaValidate, 0 };

    return igArkRegister(
        false,
        &_Meta,
        igRefMetaField::arkRegisterInternal,
        igRefMetaField::getClassMeta,
        getClassMetaSafe,
        "igRawRefMetaField",
        sizeof(igRawRefMetaField),
        retrieveVTablePointer,
        0,
        0,
        regFunctions
    );
}

void igRawRefMetaField::arkRegisterMetaValidate()
{
    igRawRefMetaField *metaField;

    if (_MetaField == 0) {
        _MetaField = (igRawRefMetaField *)_Meta->createInstance(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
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

igRawRefMetaField *igRawRefMetaField::getMetaField()
{
    if (_MetaField == 0)
        arkRegister();
    return _MetaField;
}
}
}
