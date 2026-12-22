namespace Gap {
namespace Core {

igMetaObject *igBoolMetaField::_Meta;
igBoolMetaField *igBoolMetaField::_MetaField;

igBoolMetaField *igBoolMetaField::_instantiateFromPool(igMemoryPool *pool)
{
    igBoolMetaField *field;

    if (ArkCore->_isBootstrapped != 0) {
        arkRegister();
        field = (igBoolMetaField *)_Meta->createInstance(pool);
    } else {
        field = new (0, pool) igBoolMetaField(true);
        field->initDefaults();
        field->userInstantiate(0);
    }
    return field;
}

igObject *igBoolMetaField::createCopy(CopyMethod copyMethod) const
{
    if (ArkCore->_isBootstrapped != 0) {
        arkRegister();
        return igObject::createCopy(copyMethod);
    }
    return new (0) igBoolMetaField(*this);
}

igMetaObject *igBoolMetaField::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igBoolMetaField::retrieveVTablePointer()
{
    igBoolMetaField temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igBoolMetaField::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igBoolMetaField::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { arkRegisterMetaValidate, 0 };

    return igArkRegister(
        false,
        &_Meta,
        igMetaField::arkRegisterInternal,
        igMetaField::getClassMeta,
        getClassMetaSafe,
        "igBoolMetaField",
        sizeof(igBoolMetaField),
        retrieveVTablePointer,
        0,
        0,
        regFunctions
    );
}

void igBoolMetaField::arkRegisterMetaValidate()
{
    igBoolMetaField *metaField;

    if (_MetaField == 0) {
        _MetaField = (igBoolMetaField *)_Meta->createInstance(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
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

igBoolMetaField *igBoolMetaField::getMetaField()
{
    if (_MetaField == 0)
        arkRegister();
    return _MetaField;
}
}
}
