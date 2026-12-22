namespace Gap {
namespace Core {

igMetaObject *igRegistryValue::_Meta;
igMetaField *igRegistryValue::k_section;
igMetaField *igRegistryValue::k_value;
igMetaField *igRegistryValue::k_valueName;

igRegistryValue *igRegistryValue::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (igRegistryValue *)_Meta->createInstance(pool);
}

igMetaObject *igRegistryValue::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igRegistryValue::retrieveVTablePointer()
{
    igRegistryValue temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igRegistryValue::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igRegistryValue::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igStringObj::arkRegister, 0 };

    CoreLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igObject::arkRegisterInternal,
        igObject::getClassMeta,
        getClassMetaSafe,
        "igRegistryValue",
        sizeof(igRegistryValue),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void igRegistryValue::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool };
    static const char *names[] = { "_section", "_value", "_valueName" };
    static igMetaField **enumStorage[] = { &k_section, &k_value, &k_valueName };
    static int offsets[] = { 8, 12, 16 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 3);
    {
        igIntMetaField *metaField = (igIntMetaField *)metaObject->getIndexedMetaField(start + 0);
        metaField->setDefault(-1);
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 1);
        metaField->_metaObject = igStringObj::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 2);
        metaField->_metaObject = igStringObj::getClassTypeLazy();
        metaField->_construct = 1;
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}

