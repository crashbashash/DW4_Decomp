namespace Gap {
namespace Core {

igMetaObject *igIntArrayMetaField::_Meta;
igIntArrayMetaField *igIntArrayMetaField::_MetaField;
igMetaField *igIntArrayMetaField::k_num;

igIntArrayMetaField *igIntArrayMetaField::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (igIntArrayMetaField *)_Meta->createInstance(pool);
}

igMetaObject *igIntArrayMetaField::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igIntArrayMetaField::retrieveVTablePointer()
{
    igIntArrayMetaField temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igIntArrayMetaField::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igIntArrayMetaField::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { arkRegisterMetaValidate, 0 };

    CoreLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igIntMetaField::arkRegisterInternal,
        igIntMetaField::getClassMeta,
        getClassMetaSafe,
        "igIntArrayMetaField",
        sizeof(igIntArrayMetaField),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void igIntArrayMetaField::arkRegisterInitialize()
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

void igIntArrayMetaField::arkRegisterMetaValidate()
{
    igIntArrayMetaField *metaField;

    if (_MetaField == 0) {
        _MetaField = (igIntArrayMetaField *)_Meta->createInstance(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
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

