namespace Gap {
namespace Math {

igMetaObject *igMatrix44fMetaField::_Meta;
igMatrix44fMetaField *igMatrix44fMetaField::_MetaField;

igMatrix44fMetaField *igMatrix44fMetaField::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (igMatrix44fMetaField *)_Meta->createInstance(pool);
}

igMetaObject *igMatrix44fMetaField::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igMatrix44fMetaField::retrieveVTablePointer()
{
    igMatrix44fMetaField temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igMatrix44fMetaField::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igMatrix44fMetaField::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { arkRegisterMetaValidate, 0 };

    MathsLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igMetaField::arkRegisterInternal,
        igMetaField::getClassMeta,
        getClassMetaSafe,
        "igMatrix44fMetaField",
        sizeof(igMatrix44fMetaField),
        retrieveVTablePointer,
        0,
        0,
        regFunctions
    );
}

void igMatrix44fMetaField::arkRegisterMetaValidate()
{
    igMatrix44fMetaField *metaField;

    if (_MetaField == 0) {
        _MetaField = (igMatrix44fMetaField *)_Meta->createInstance(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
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

igMatrix44fMetaField *igMatrix44fMetaField::getMetaField()
{
    if (_MetaField == 0)
        arkRegister();
    return _MetaField;
}
}
}
