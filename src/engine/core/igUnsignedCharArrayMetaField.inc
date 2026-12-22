namespace Gap {
namespace Core {

igMetaObject *igUnsignedCharArrayMetaField::_Meta;
igUnsignedCharArrayMetaField *igUnsignedCharArrayMetaField::_MetaField;
igMetaField *igUnsignedCharArrayMetaField::k_num;

igUnsignedCharArrayMetaField *igUnsignedCharArrayMetaField::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (igUnsignedCharArrayMetaField *)_Meta->createInstance(pool);
}

igMetaObject *igUnsignedCharArrayMetaField::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igUnsignedCharArrayMetaField::retrieveVTablePointer()
{
    igUnsignedCharArrayMetaField temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igUnsignedCharArrayMetaField::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igUnsignedCharArrayMetaField::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { arkRegisterMetaValidate, 0 };

    CoreLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igUnsignedCharMetaField::arkRegisterInternal,
        igUnsignedCharMetaField::getClassMeta,
        getClassMetaSafe,
        "igUnsignedCharArrayMetaField",
        sizeof(igUnsignedCharArrayMetaField),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void igUnsignedCharArrayMetaField::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igIntMetaField::_instantiateFromPool };
    static const char *names[] = { "_num" };
    static igMetaField **enumStorage[] = { &k_num };
    static int offsets[] = { 52 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 1);
    {
        igIntMetaField *metaField = (igIntMetaField *)metaObject->getIndexedMetaField(start + 0);
        metaField->setDefault(1);
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}

void igUnsignedCharArrayMetaField::arkRegisterMetaValidate()
{
    igUnsignedCharArrayMetaField *metaField;

    if (_MetaField == 0) {
        _MetaField = (igUnsignedCharArrayMetaField *)_Meta->createInstance(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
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
}
}

