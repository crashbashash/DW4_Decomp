namespace Gap {
namespace Math {

igMetaObject *igVec4fArrayMetaField::_Meta;
igMetaField *igVec4fArrayMetaField::k_num;
igVec4fArrayMetaField *igVec4fArrayMetaField::_MetaField;

igVec4fArrayMetaField *igVec4fArrayMetaField::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (igVec4fArrayMetaField *)_Meta->createInstance(pool);
}

igMetaObject *igVec4fArrayMetaField::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igVec4fArrayMetaField::retrieveVTablePointer()
{
    igVec4fArrayMetaField temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igVec4fArrayMetaField::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igVec4fArrayMetaField::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { arkRegisterMetaValidate, 0 };

    MathsLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igVec4fMetaField::arkRegisterInternal,
        igVec4fMetaField::getClassMeta,
        getClassMetaSafe,
        "igVec4fArrayMetaField",
        sizeof(igVec4fArrayMetaField),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void igVec4fArrayMetaField::arkRegisterInitialize()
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

void igVec4fArrayMetaField::arkRegisterMetaValidate()
{
    igVec4fArrayMetaField *metaField;

    if (_MetaField == 0) {
        _MetaField = (igVec4fArrayMetaField *)_Meta->createInstance(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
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
