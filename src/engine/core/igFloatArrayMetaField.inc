namespace Gap {
namespace Core {

igMetaObject *igFloatArrayMetaField::_Meta;
igFloatArrayMetaField *igFloatArrayMetaField::_MetaField;
igMetaField *igFloatArrayMetaField::k_num;

igMetaEnum *igFile::ReadMode_Meta;
igMetaEnum *igFile::OpenMode_Meta;

igFloatArrayMetaField *igFloatArrayMetaField::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (igFloatArrayMetaField *)_Meta->createInstance(pool);
}

igMetaObject *igFloatArrayMetaField::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igFloatArrayMetaField::retrieveVTablePointer()
{
    igFloatArrayMetaField temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igFloatArrayMetaField::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igFloatArrayMetaField::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { arkRegisterMetaValidate, 0 };

    CoreLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igFloatMetaField::arkRegisterInternal,
        igFloatMetaField::getClassMeta,
        getClassMetaSafe,
        "igFloatArrayMetaField",
        sizeof(igFloatArrayMetaField),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void igFloatArrayMetaField::arkRegisterInitialize()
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

void igFloatArrayMetaField::arkRegisterMetaValidate()
{
    igFloatArrayMetaField *metaField;

    if (_MetaField == 0) {
        _MetaField = (igFloatArrayMetaField *)_Meta->createInstance(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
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

