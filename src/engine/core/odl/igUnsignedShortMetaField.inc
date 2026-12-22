namespace Gap {
namespace Core {

igMetaObject *igUnsignedShortMetaField::_Meta;
igUnsignedShortMetaField *igUnsignedShortMetaField::_MetaField;

igUnsignedShortMetaField *igUnsignedShortMetaField::_instantiateFromPool(igMemoryPool *pool)
{
    igUnsignedShortMetaField *field;

    if (ArkCore->_isBootstrapped != 0) {
        arkRegister();
        field = (igUnsignedShortMetaField *)_Meta->createInstance(pool);
    } else {
        field = new (0, pool) igUnsignedShortMetaField(true);
        field->initDefaults();
        field->userInstantiate(0);
    }
    return field;
}

igObject *igUnsignedShortMetaField::createCopy(CopyMethod copyMethod) const
{
    if (ArkCore->_isBootstrapped != 0) {
        arkRegister();
        return igObject::createCopy(copyMethod);
    }
    return new (0) igUnsignedShortMetaField(*this);
}

igMetaObject *igUnsignedShortMetaField::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igUnsignedShortMetaField::retrieveVTablePointer()
{
    igUnsignedShortMetaField temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igUnsignedShortMetaField::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igUnsignedShortMetaField::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { arkRegisterMetaValidate, 0 };

    return igArkRegister(
        false,
        &_Meta,
        igMetaField::arkRegisterInternal,
        igMetaField::getClassMeta,
        getClassMetaSafe,
        "igUnsignedShortMetaField",
        sizeof(igUnsignedShortMetaField),
        retrieveVTablePointer,
        0,
        0,
        regFunctions
    );
}

void igUnsignedShortMetaField::arkRegisterMetaValidate()
{
    igUnsignedShortMetaField *metaField;

    if (_MetaField == 0) {
        _MetaField = (igUnsignedShortMetaField *)_Meta->createInstance(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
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

igUnsignedShortMetaField *igUnsignedShortMetaField::getMetaField()
{
    if (_MetaField == 0)
        arkRegister();
    return _MetaField;
}
}
}
