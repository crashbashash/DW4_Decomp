namespace Gap {
namespace Core {

igMetaObject *igDoubleMetaField::_Meta;
igDoubleMetaField *igDoubleMetaField::_MetaField;

igDoubleMetaField *igDoubleMetaField::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (igDoubleMetaField *)_Meta->createInstance(pool);
}

igMetaObject *igDoubleMetaField::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igDoubleMetaField::retrieveVTablePointer()
{
    igDoubleMetaField temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igDoubleMetaField::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igDoubleMetaField::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { arkRegisterMetaValidate, 0 };

    CoreLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igMetaField::arkRegisterInternal,
        igMetaField::getClassMeta,
        getClassMetaSafe,
        "igDoubleMetaField",
        sizeof(igDoubleMetaField),
        retrieveVTablePointer,
        0,
        0,
        regFunctions
    );
}


void igDoubleMetaField::arkRegisterMetaValidate()
{
    igDoubleMetaField *metaField;

    if (_MetaField == 0) {
        _MetaField = (igDoubleMetaField *)_Meta->createInstance(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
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

igDoubleMetaField *igDoubleMetaField::getMetaField()
{
    if (_MetaField == 0)
        arkRegister();
    return _MetaField;
}
}
}

