namespace Gap {
namespace Core {

igMetaObject *igUnsignedLongArrayMetaField::_Meta;
igUnsignedLongArrayMetaField *igUnsignedLongArrayMetaField::_MetaField;
igMetaField *igUnsignedLongArrayMetaField::k_num;

igMetaObject *igUnsignedLongArrayMetaField::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igUnsignedLongArrayMetaField::retrieveVTablePointer()
{
    igUnsignedLongArrayMetaField temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igUnsignedLongArrayMetaField::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igUnsignedLongArrayMetaField::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { arkRegisterMetaValidate, 0 };

    CoreLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igUnsignedLongMetaField::arkRegisterInternal,
        igUnsignedLongMetaField::getClassMeta,
        getClassMetaSafe,
        "igUnsignedLongArrayMetaField",
        sizeof(igUnsignedLongArrayMetaField),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void igUnsignedLongArrayMetaField::arkRegisterInitialize()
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

void igUnsignedLongArrayMetaField::arkRegisterMetaValidate()
{
    igUnsignedLongArrayMetaField *metaField;

    if (_MetaField == 0) {
        _MetaField = (igUnsignedLongArrayMetaField *)_Meta->createInstance(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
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

