namespace Gap {
namespace Core {

igMetaObject *igMetaEnum::_Meta;
igMetaField *igMetaEnum::k_name;
igMetaField *igMetaEnum::k_names;
igMetaField *igMetaEnum::k_values;

igMetaEnum *igMetaEnum::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (igMetaEnum *)_Meta->createInstance(pool);
}

igMetaObject *igMetaEnum::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igMetaEnum::retrieveVTablePointer()
{
    igMetaEnum temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igMetaEnum::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igMetaEnum::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igStringRefList::arkRegister, igIntList::arkRegister, 0 };

    CoreLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igObject::arkRegisterInternal,
        igObject::getClassMeta,
        getClassMetaSafe,
        "igMetaEnum",
        sizeof(igMetaEnum),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void igMetaEnum::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igStringMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool };
    static const char *names[] = { "_name", "_names", "_values" };
    static igMetaField **enumStorage[] = { &k_name, &k_names, &k_values };
    static int offsets[] = { 8, 12, 16 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 3);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 1);
        metaField->_metaObject = igStringRefList::getClassTypeLazy();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 2);
        metaField->_metaObject = igIntList::getClassTypeLazy();
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}

