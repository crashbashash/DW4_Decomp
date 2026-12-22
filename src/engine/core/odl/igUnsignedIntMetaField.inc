namespace Gap {
namespace Core {

igMetaObject *igUnsignedIntMetaField::_Meta;
igUnsignedIntMetaField *igUnsignedIntMetaField::_MetaField;

igUnsignedIntMetaField *igUnsignedIntMetaField::_instantiateFromPool(igMemoryPool *pool)
{
    igUnsignedIntMetaField *field;

    if (ArkCore->_isBootstrapped != 0) {
        arkRegister();
        field = (igUnsignedIntMetaField *)_Meta->createInstance(pool);
    } else {
        field = new (0, pool) igUnsignedIntMetaField(true);
        field->initDefaults();
        field->userInstantiate(0);
    }
    return field;
}

igObject *igUnsignedIntMetaField::createCopy(CopyMethod copyMethod) const
{
    if (ArkCore->_isBootstrapped != 0) {
        arkRegister();
        return igObject::createCopy(copyMethod);
    }
    return new (0) igUnsignedIntMetaField(*this);
}

igMetaObject *igUnsignedIntMetaField::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igUnsignedIntMetaField::retrieveVTablePointer()
{
    igUnsignedIntMetaField temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igUnsignedIntMetaField::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igUnsignedIntMetaField::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { arkRegisterMetaValidate, 0 };

    return igArkRegister(
        false,
        &_Meta,
        igMetaField::arkRegisterInternal,
        igMetaField::getClassMeta,
        getClassMetaSafe,
        "igUnsignedIntMetaField",
        sizeof(igUnsignedIntMetaField),
        retrieveVTablePointer,
        0,
        0,
        regFunctions
    );
}

void igUnsignedIntMetaField::arkRegisterMetaValidate()
{
    igUnsignedIntMetaField *metaField;

    if (_MetaField == 0) {
        _MetaField = (igUnsignedIntMetaField *)_Meta->createInstance(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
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

igUnsignedIntMetaField *igUnsignedIntMetaField::getMetaField()
{
    if (_MetaField == 0)
        arkRegister();
    return _MetaField;
}
}
}
