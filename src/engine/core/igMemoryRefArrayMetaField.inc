namespace Gap {
namespace Core {

igMetaObject *igMemoryRefArrayMetaField::_Meta;
igMemoryRefArrayMetaField *igMemoryRefArrayMetaField::_MetaField;
igMetaField *igMemoryRefArrayMetaField::k_num;

igMetaObject *igMemoryRefArrayMetaField::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igMemoryRefArrayMetaField::retrieveVTablePointer()
{
    igMemoryRefArrayMetaField temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igMemoryRefArrayMetaField::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igMemoryRefArrayMetaField::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { arkRegisterMetaValidate, 0 };

    CoreLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igMemoryRefMetaField::arkRegisterInternal,
        igMemoryRefMetaField::getClassMeta,
        getClassMetaSafe,
        "igMemoryRefArrayMetaField",
        sizeof(igMemoryRefArrayMetaField),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void igMemoryRefArrayMetaField::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igIntMetaField::_instantiateFromPool };
    static const char *names[] = { "_num" };
    static igMetaField **enumStorage[] = { &k_num };
    static int offsets[] = { 80 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 1);
    {
        igIntMetaField *metaField = (igIntMetaField *)metaObject->getIndexedMetaField(start + 0);
        metaField->setDefault(1);
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}

void igMemoryRefArrayMetaField::arkRegisterMetaValidate()
{
    igMemoryRefArrayMetaField *metaField;

    if (_MetaField == 0) {
        _MetaField = (igMemoryRefArrayMetaField *)_Meta->createInstance(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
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

