namespace Gap {
namespace Core {

igMetaObject *igIntMetaField::_Meta;
igIntMetaField *igIntMetaField::_MetaField;

/* Same factory shape for an igIntMetaField (52-byte instance). */
igIntMetaField *igIntMetaField::_instantiateFromPool(igMemoryPool *pool)
{
    igIntMetaField *field;

    if (ArkCore->_isBootstrapped != 0) {
        arkRegister();
        field = (igIntMetaField *)_Meta->createInstance(pool);
    } else {
        field = new (0, pool) igIntMetaField(true);
        field->initDefaults();
        field->userInstantiate(0);
    }
    return field;
}

igObject *igIntMetaField::createCopy(CopyMethod copyMethod) const
{
    if (ArkCore->_isBootstrapped != 0) {
        arkRegister();
        return igObject::createCopy(copyMethod);
    }
    return new (0) igIntMetaField(*this);
}

igMetaObject *igIntMetaField::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *igIntMetaField::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igIntMetaField::retrieveVTablePointer()
{
    igIntMetaField temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igIntMetaField::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igIntMetaField::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { arkRegisterMetaValidate, 0 };

    return igArkRegister(
        false,
        &_Meta,
        igMetaField::arkRegisterInternal,
        igMetaField::getClassMeta,
        getClassMetaSafe,
        "igIntMetaField",
        sizeof(igIntMetaField),
        retrieveVTablePointer,
        0,
        0,
        regFunctions
    );
}

void igIntMetaField::arkRegisterMetaValidate()
{
    igIntMetaField *metaField;

    if (_MetaField == 0) {
        _MetaField = (igIntMetaField *)_Meta->createInstance(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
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

igIntMetaField *igIntMetaField::getMetaField()
{
    if (_MetaField == 0)
        arkRegister();
    return _MetaField;
}
}
}
