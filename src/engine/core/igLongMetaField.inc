namespace Gap {
namespace Core {

igMetaObject *igLongMetaField::_Meta;
igLongMetaField *igLongMetaField::_MetaField;

igLongMetaField *igLongMetaField::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (igLongMetaField *)_Meta->createInstance(pool);
}

igMetaObject *igLongMetaField::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igLongMetaField::retrieveVTablePointer()
{
    igLongMetaField temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igLongMetaField::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igLongMetaField::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { arkRegisterMetaValidate, 0 };

    CoreLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igMetaField::arkRegisterInternal,
        igMetaField::getClassMeta,
        getClassMetaSafe,
        "igLongMetaField",
        sizeof(igLongMetaField),
        retrieveVTablePointer,
        0,
        0,
        regFunctions
    );
}


void igLongMetaField::arkRegisterMetaValidate()
{
    igLongMetaField *metaField;

    if (_MetaField == 0) {
        _MetaField = (igLongMetaField *)_Meta->createInstance(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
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

igLongMetaField *igLongMetaField::getMetaField()
{
    if (_MetaField == 0)
        arkRegister();
    return _MetaField;
}
}
}

