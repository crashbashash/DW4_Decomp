namespace Gap {
namespace Core {

igMetaObject *igCharArrayMetaField::_Meta;
igCharArrayMetaField *igCharArrayMetaField::_MetaField;
igMetaField *igCharArrayMetaField::k_num;

igCharArrayMetaField *igCharArrayMetaField::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (igCharArrayMetaField *)_Meta->createInstance(pool);
}

igMetaObject *igCharArrayMetaField::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igCharArrayMetaField::retrieveVTablePointer()
{
    igCharArrayMetaField temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igCharArrayMetaField::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igCharArrayMetaField::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { arkRegisterMetaValidate, 0 };

    CoreLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igCharMetaField::arkRegisterInternal,
        igCharMetaField::getClassMeta,
        getClassMetaSafe,
        "igCharArrayMetaField",
        sizeof(igCharArrayMetaField),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void igCharArrayMetaField::arkRegisterInitialize()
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

void igCharArrayMetaField::arkRegisterMetaValidate()
{
    igCharArrayMetaField *metaField;

    if (_MetaField == 0) {
        _MetaField = (igCharArrayMetaField *)_Meta->createInstance(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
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

