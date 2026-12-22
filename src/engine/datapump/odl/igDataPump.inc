namespace Gap {
namespace Utils {

igMetaObject *igDataPump::_Meta;
igMetaField *igDataPump::k_destObj;
igMetaField *igDataPump::k_destMeta;
igMetaField *igDataPump::k_destMetaClassName;
igMetaField *igDataPump::k_destMetaFieldName;
igMetaField *igDataPump::k_dpi;

igDataPump *igDataPump::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (igDataPump *)_Meta->createInstance(pool);
}

igMetaObject *igDataPump::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igDataPump::retrieveVTablePointer()
{
    igDataPump temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igDataPump::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igDataPump::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igObject::arkRegister, igMetaField::arkRegister, igDataPumpInterface::arkRegister, 0 };

    DataPumpLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igObject::arkRegisterInternal,
        igObject::getClassMeta,
        getClassMetaSafe,
        "igDataPump",
        sizeof(igDataPump),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void igDataPump::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igStringMetaField::_instantiateFromPool, (FieldFactory)igStringMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool };
    static const char *names[] = { "_destObj", "_destMeta", "_destMetaClassName", "_destMetaFieldName", "_dpi" };
    static igMetaField **enumStorage[] = { &k_destObj, &k_destMeta, &k_destMetaClassName, &k_destMetaFieldName, &k_dpi };
    static int offsets[] = { 8, 12, 16, 20, 24 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 5);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 0);
        metaField->_metaObject = igObject::getClassMeta();
        metaField->_construct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 1);
        metaField->_metaObject = igMetaField::getClassTypeLazy();
        metaField->_persistent = 0;
    }
    {
        igStringMetaField *metaField = (igStringMetaField *)metaObject->getIndexedMetaField(start + 2);
        metaField->setDefault(0);
    }
    {
        igStringMetaField *metaField = (igStringMetaField *)metaObject->getIndexedMetaField(start + 3);
        metaField->setDefault(0);
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 4);
        metaField->_metaObject = igDataPumpInterface::getClassTypeLazy();
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}
