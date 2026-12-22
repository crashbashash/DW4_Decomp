namespace Gap {
namespace Core {

igMetaObject *igUnsignedCharMetaField::_Meta;
igUnsignedCharMetaField *igUnsignedCharMetaField::_MetaField;

igUnsignedCharMetaField *igUnsignedCharMetaField::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (igUnsignedCharMetaField *)_Meta->createInstance(pool);
}

igMetaObject *igUnsignedCharMetaField::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igUnsignedCharMetaField::retrieveVTablePointer()
{
    igUnsignedCharMetaField temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igUnsignedCharMetaField::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igUnsignedCharMetaField::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { arkRegisterMetaValidate, 0 };

    CoreLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igMetaField::arkRegisterInternal,
        igMetaField::getClassMeta,
        getClassMetaSafe,
        "igUnsignedCharMetaField",
        sizeof(igUnsignedCharMetaField),
        retrieveVTablePointer,
        0,
        0,
        regFunctions
    );
}


void igUnsignedCharMetaField::arkRegisterMetaValidate()
{
    igUnsignedCharMetaField *metaField;

    if (_MetaField == 0) {
        _MetaField = (igUnsignedCharMetaField *)_Meta->createInstance(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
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

igUnsignedCharMetaField *igUnsignedCharMetaField::getMetaField()
{
    if (_MetaField == 0)
        arkRegister();
    return _MetaField;
}
}
}

