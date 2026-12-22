namespace Gap {
namespace Core {

igMetaObject *igUnsignedShortArrayMetaField::_Meta;
igUnsignedShortArrayMetaField *igUnsignedShortArrayMetaField::_MetaField;
igMetaField *igUnsignedShortArrayMetaField::k_num;

igUnsignedShortArrayMetaField *igUnsignedShortArrayMetaField::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (igUnsignedShortArrayMetaField *)_Meta->createInstance(pool);
}

igMetaObject *igUnsignedShortArrayMetaField::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igUnsignedShortArrayMetaField::retrieveVTablePointer()
{
    igUnsignedShortArrayMetaField temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igUnsignedShortArrayMetaField::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igUnsignedShortArrayMetaField::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { arkRegisterMetaValidate, 0 };

    CoreLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igUnsignedShortMetaField::arkRegisterInternal,
        igUnsignedShortMetaField::getClassMeta,
        getClassMetaSafe,
        "igUnsignedShortArrayMetaField",
        sizeof(igUnsignedShortArrayMetaField),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void igUnsignedShortArrayMetaField::arkRegisterInitialize()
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

void igUnsignedShortArrayMetaField::arkRegisterMetaValidate()
{
    igUnsignedShortArrayMetaField *metaField;

    if (_MetaField == 0) {
        _MetaField = (igUnsignedShortArrayMetaField *)_Meta->createInstance(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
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

