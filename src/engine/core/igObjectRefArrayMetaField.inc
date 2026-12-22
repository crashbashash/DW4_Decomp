namespace Gap {
namespace Core {

igMetaObject *igObjectRefArrayMetaField::_Meta;
igObjectRefArrayMetaField *igObjectRefArrayMetaField::_MetaField;
igMetaField *igObjectRefArrayMetaField::k_num;

igObjectRefArrayMetaField *igObjectRefArrayMetaField::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (igObjectRefArrayMetaField *)_Meta->createInstance(pool);
}

igMetaObject *igObjectRefArrayMetaField::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igObjectRefArrayMetaField::retrieveVTablePointer()
{
    igObjectRefArrayMetaField temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igObjectRefArrayMetaField::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igObjectRefArrayMetaField::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { arkRegisterMetaValidate, 0 };

    CoreLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igObjectRefMetaField::arkRegisterInternal,
        igObjectRefMetaField::getClassMeta,
        getClassMetaSafe,
        "igObjectRefArrayMetaField",
        sizeof(igObjectRefArrayMetaField),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void igObjectRefArrayMetaField::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igIntMetaField::_instantiateFromPool };
    static const char *names[] = { "_num" };
    static igMetaField **enumStorage[] = { &k_num };
    static int offsets[] = { 68 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 1);
    {
        igIntMetaField *metaField = (igIntMetaField *)metaObject->getIndexedMetaField(start + 0);
        metaField->setDefault(1);
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}

void igObjectRefArrayMetaField::arkRegisterMetaValidate()
{
    igObjectRefArrayMetaField *metaField;

    if (_MetaField == 0) {
        _MetaField = (igObjectRefArrayMetaField *)_Meta->createInstance(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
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

