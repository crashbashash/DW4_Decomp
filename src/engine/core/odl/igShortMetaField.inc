namespace Gap {
namespace Core {

igMetaObject *igShortMetaField::_Meta;
igShortMetaField *igShortMetaField::_MetaField;

igShortMetaField *igShortMetaField::_instantiateFromPool(igMemoryPool *pool)
{
    igShortMetaField *field;

    if (ArkCore->_isBootstrapped != 0) {
        arkRegister();
        field = (igShortMetaField *)_Meta->createInstance(pool);
    } else {
        field = new (0, pool) igShortMetaField(true);
        field->initDefaults();
        field->userInstantiate(0);
    }
    return field;
}

igObject *igShortMetaField::createCopy(CopyMethod copyMethod) const
{
    if (ArkCore->_isBootstrapped != 0) {
        arkRegister();
        return igObject::createCopy(copyMethod);
    }
    return new (0) igShortMetaField(*this);
}

igMetaObject *igShortMetaField::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igShortMetaField::retrieveVTablePointer()
{
    igShortMetaField temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igShortMetaField::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igShortMetaField::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { arkRegisterMetaValidate, 0 };

    return igArkRegister(
        false,
        &_Meta,
        igMetaField::arkRegisterInternal,
        igMetaField::getClassMeta,
        getClassMetaSafe,
        "igShortMetaField",
        sizeof(igShortMetaField),
        retrieveVTablePointer,
        0,
        0,
        regFunctions
    );
}

void igShortMetaField::arkRegisterMetaValidate()
{
    igShortMetaField *metaField;

    if (_MetaField == 0) {
        _MetaField = (igShortMetaField *)_Meta->createInstance(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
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

igShortMetaField *igShortMetaField::getMetaField()
{
    if (_MetaField == 0)
        arkRegister();
    return _MetaField;
}
}
}
