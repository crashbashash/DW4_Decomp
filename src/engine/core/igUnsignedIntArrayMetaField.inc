namespace Gap {
namespace Core {

igMetaObject *igUnsignedIntArrayMetaField::_Meta;
igUnsignedIntArrayMetaField *igUnsignedIntArrayMetaField::_MetaField;
igMetaField *igUnsignedIntArrayMetaField::k_num;

igUnsignedIntArrayMetaField *igUnsignedIntArrayMetaField::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (igUnsignedIntArrayMetaField *)_Meta->createInstance(pool);
}

igMetaObject *igUnsignedIntArrayMetaField::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igUnsignedIntArrayMetaField::retrieveVTablePointer()
{
    igUnsignedIntArrayMetaField temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igUnsignedIntArrayMetaField::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igUnsignedIntArrayMetaField::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { arkRegisterMetaValidate, 0 };

    CoreLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igUnsignedIntMetaField::arkRegisterInternal,
        igUnsignedIntMetaField::getClassMeta,
        getClassMetaSafe,
        "igUnsignedIntArrayMetaField",
        sizeof(igUnsignedIntArrayMetaField),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void igUnsignedIntArrayMetaField::arkRegisterInitialize()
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

void igUnsignedIntArrayMetaField::arkRegisterMetaValidate()
{
    igUnsignedIntArrayMetaField *metaField;

    if (_MetaField == 0) {
        _MetaField = (igUnsignedIntArrayMetaField *)_Meta->createInstance(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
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

