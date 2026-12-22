namespace Gap {
namespace Math {

igMetaObject *igVec4fMetaField::_Meta;
igVec4fMetaField *igVec4fMetaField::_MetaField;

igVec4fMetaField *igVec4fMetaField::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (igVec4fMetaField *)_Meta->createInstance(pool);
}

igMetaObject *igVec4fMetaField::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igVec4fMetaField::retrieveVTablePointer()
{
    igVec4fMetaField temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igVec4fMetaField::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igVec4fMetaField::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { arkRegisterMetaValidate, 0 };

    MathsLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igMetaField::arkRegisterInternal,
        igMetaField::getClassMeta,
        getClassMetaSafe,
        "igVec4fMetaField",
        sizeof(igVec4fMetaField),
        retrieveVTablePointer,
        0,
        0,
        regFunctions
    );
}

void igVec4fMetaField::arkRegisterMetaValidate()
{
    igVec4fMetaField *metaField;

    if (_MetaField == 0) {
        _MetaField = (igVec4fMetaField *)_Meta->createInstance(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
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

igVec4fMetaField *igVec4fMetaField::getMetaField()
{
    if (_MetaField == 0)
        arkRegister();
    return _MetaField;
}
}
}
