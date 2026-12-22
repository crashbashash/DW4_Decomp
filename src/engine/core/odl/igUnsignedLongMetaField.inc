namespace Gap {
namespace Core {

igMetaObject *igUnsignedLongMetaField::_Meta;
igUnsignedLongMetaField *igUnsignedLongMetaField::_MetaField;

igUnsignedLongMetaField *igUnsignedLongMetaField::_instantiateFromPool(igMemoryPool *pool)
{
    igUnsignedLongMetaField *field;

    if (ArkCore->_isBootstrapped != 0) {
        arkRegister();
        field = (igUnsignedLongMetaField *)_Meta->createInstance(pool);
    } else {
        field = new (0, pool) igUnsignedLongMetaField(true);
        field->initDefaults();
        field->userInstantiate(0);
    }
    return field;
}

igObject *igUnsignedLongMetaField::createCopy(CopyMethod copyMethod) const
{
    if (ArkCore->_isBootstrapped != 0) {
        arkRegister();
        return igObject::createCopy(copyMethod);
    }
    return new (0) igUnsignedLongMetaField(*this);
}

igMetaObject *igUnsignedLongMetaField::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igUnsignedLongMetaField::retrieveVTablePointer()
{
    igUnsignedLongMetaField temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igUnsignedLongMetaField::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igUnsignedLongMetaField::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { arkRegisterMetaValidate, 0 };

    return igArkRegister(
        false,
        &_Meta,
        igMetaField::arkRegisterInternal,
        igMetaField::getClassMeta,
        getClassMetaSafe,
        "igUnsignedLongMetaField",
        sizeof(igUnsignedLongMetaField),
        retrieveVTablePointer,
        0,
        0,
        regFunctions
    );
}

void igUnsignedLongMetaField::arkRegisterMetaValidate()
{
    igUnsignedLongMetaField *metaField;

    if (_MetaField == 0) {
        _MetaField = (igUnsignedLongMetaField *)_Meta->createInstance(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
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

igUnsignedLongMetaField *igUnsignedLongMetaField::getMetaField()
{
    if (_MetaField == 0)
        arkRegister();
    return _MetaField;
}
}
}
