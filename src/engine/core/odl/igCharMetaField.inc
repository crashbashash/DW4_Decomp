namespace Gap {
namespace Core {

igMetaObject *igCharMetaField::_Meta;
igCharMetaField *igCharMetaField::_MetaField;

igCharMetaField *igCharMetaField::_instantiateFromPool(igMemoryPool *pool)
{
    igCharMetaField *field;

    if (ArkCore->_isBootstrapped != 0) {
        arkRegister();
        field = (igCharMetaField *)_Meta->createInstance(pool);
    } else {
        field = new (0, pool) igCharMetaField(true);
        field->initDefaults();
        field->userInstantiate(0);
    }
    return field;
}

igObject *igCharMetaField::createCopy(CopyMethod copyMethod) const
{
    if (ArkCore->_isBootstrapped != 0) {
        arkRegister();
        return igObject::createCopy(copyMethod);
    }
    return new (0) igCharMetaField(*this);
}

igMetaObject *igCharMetaField::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igCharMetaField::retrieveVTablePointer()
{
    igCharMetaField temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igCharMetaField::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igCharMetaField::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { arkRegisterMetaValidate, 0 };

    return igArkRegister(
        false,
        &_Meta,
        igMetaField::arkRegisterInternal,
        igMetaField::getClassMeta,
        getClassMetaSafe,
        "igCharMetaField",
        sizeof(igCharMetaField),
        retrieveVTablePointer,
        0,
        0,
        regFunctions
    );
}

void igCharMetaField::arkRegisterMetaValidate()
{
    igCharMetaField *metaField;

    if (_MetaField == 0) {
        _MetaField = (igCharMetaField *)_Meta->createInstance(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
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

igCharMetaField *igCharMetaField::getMetaField()
{
    if (_MetaField == 0)
        arkRegister();
    return _MetaField;
}
}
}
