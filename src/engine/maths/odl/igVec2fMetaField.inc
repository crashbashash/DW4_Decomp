namespace Gap {
namespace Math {

igMetaObject *igVec2fMetaField::_Meta;
igVec2fMetaField *igVec2fMetaField::_MetaField;

igVec2fMetaField *igVec2fMetaField::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (igVec2fMetaField *)_Meta->createInstance(pool);
}

igMetaObject *igVec2fMetaField::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igVec2fMetaField::retrieveVTablePointer()
{
    igVec2fMetaField temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igVec2fMetaField::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igVec2fMetaField::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { arkRegisterMetaValidate, 0 };

    MathsLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igMetaField::arkRegisterInternal,
        igMetaField::getClassMeta,
        getClassMetaSafe,
        "igVec2fMetaField",
        sizeof(igVec2fMetaField),
        retrieveVTablePointer,
        0,
        0,
        regFunctions
    );
}

void igVec2fMetaField::arkRegisterMetaValidate()
{
    igVec2fMetaField *metaField;

    if (_MetaField == 0) {
        _MetaField = (igVec2fMetaField *)_Meta->createInstance(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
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

igVec2fMetaField *igVec2fMetaField::getMetaField()
{
    if (_MetaField == 0)
        arkRegister();
    return _MetaField;
}
}
}
