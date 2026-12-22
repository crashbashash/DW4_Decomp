namespace Gap {
namespace Core {

igMetaObject *igBoolArrayMetaField::_Meta;
igBoolArrayMetaField *igBoolArrayMetaField::_MetaField;
igMetaField *igBoolArrayMetaField::k_num;

igBoolArrayMetaField *igBoolArrayMetaField::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (igBoolArrayMetaField *)_Meta->createInstance(pool);
}

igMetaObject *igBoolArrayMetaField::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igBoolArrayMetaField::retrieveVTablePointer()
{
    igBoolArrayMetaField temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igBoolArrayMetaField::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igBoolArrayMetaField::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { arkRegisterMetaValidate, 0 };

    CoreLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igBoolMetaField::arkRegisterInternal,
        igBoolMetaField::getClassMeta,
        getClassMetaSafe,
        "igBoolArrayMetaField",
        sizeof(igBoolArrayMetaField),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void igBoolArrayMetaField::arkRegisterInitialize()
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

void igBoolArrayMetaField::arkRegisterMetaValidate()
{
    igBoolArrayMetaField *metaField;

    if (_MetaField == 0) {
        _MetaField = (igBoolArrayMetaField *)_Meta->createInstance(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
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

