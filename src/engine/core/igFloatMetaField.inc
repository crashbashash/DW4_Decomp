namespace Gap {
namespace Core {

igMetaObject *igFloatMetaField::_Meta;
igFloatMetaField *igFloatMetaField::_MetaField;

igFloatMetaField *igFloatMetaField::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (igFloatMetaField *)_Meta->createInstance(pool);
}

igMetaObject *igFloatMetaField::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igFloatMetaField::retrieveVTablePointer()
{
    igFloatMetaField temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igFloatMetaField::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igFloatMetaField::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { arkRegisterMetaValidate, 0 };

    CoreLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igMetaField::arkRegisterInternal,
        igMetaField::getClassMeta,
        getClassMetaSafe,
        "igFloatMetaField",
        sizeof(igFloatMetaField),
        retrieveVTablePointer,
        0,
        0,
        regFunctions
    );
}


void igFloatMetaField::arkRegisterMetaValidate()
{
    igFloatMetaField *metaField;

    if (_MetaField == 0) {
        _MetaField = (igFloatMetaField *)_Meta->createInstance(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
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

igFloatMetaField *igFloatMetaField::getMetaField()
{
    if (_MetaField == 0)
        arkRegister();
    return _MetaField;
}
}
}

