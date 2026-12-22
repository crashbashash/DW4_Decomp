namespace Gap {
namespace Core {

igMetaObject *igShortArrayMetaField::_Meta;
igShortArrayMetaField *igShortArrayMetaField::_MetaField;
igMetaField *igShortArrayMetaField::k_num;

igShortArrayMetaField *igShortArrayMetaField::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (igShortArrayMetaField *)_Meta->createInstance(pool);
}

igMetaObject *igShortArrayMetaField::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igShortArrayMetaField::retrieveVTablePointer()
{
    igShortArrayMetaField temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igShortArrayMetaField::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igShortArrayMetaField::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { arkRegisterMetaValidate, 0 };

    CoreLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igShortMetaField::arkRegisterInternal,
        igShortMetaField::getClassMeta,
        getClassMetaSafe,
        "igShortArrayMetaField",
        sizeof(igShortArrayMetaField),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void igShortArrayMetaField::arkRegisterInitialize()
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

void igShortArrayMetaField::arkRegisterMetaValidate()
{
    igShortArrayMetaField *metaField;

    if (_MetaField == 0) {
        _MetaField = (igShortArrayMetaField *)_Meta->createInstance(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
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

