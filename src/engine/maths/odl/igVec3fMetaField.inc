namespace Gap {
namespace Math {

igMetaObject *igVec3fMetaField::_Meta;
igVec3fMetaField *igVec3fMetaField::_MetaField;

igVec3fMetaField *igVec3fMetaField::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (igVec3fMetaField *)_Meta->createInstance(pool);
}

igMetaObject *igVec3fMetaField::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igVec3fMetaField::retrieveVTablePointer()
{
    igVec3fMetaField temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igVec3fMetaField::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igVec3fMetaField::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { arkRegisterMetaValidate, 0 };

    MathsLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igMetaField::arkRegisterInternal,
        igMetaField::getClassMeta,
        getClassMetaSafe,
        "igVec3fMetaField",
        sizeof(igVec3fMetaField),
        retrieveVTablePointer,
        0,
        0,
        regFunctions
    );
}

void igVec3fMetaField::arkRegisterMetaValidate()
{
    igVec3fMetaField *metaField;

    if (_MetaField == 0) {
        _MetaField = (igVec3fMetaField *)_Meta->createInstance(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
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

igVec3fMetaField *igVec3fMetaField::getMetaField()
{
    if (_MetaField == 0)
        arkRegister();
    return _MetaField;
}
}
}
