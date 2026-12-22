namespace Gap {
namespace Opt {

igMetaObject *igIterateField::_Meta;
igMetaField *igIterateField::k_iterated;
igMetaField *igIterateField::k_current;

igIterateField *igIterateField::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (igIterateField *)_Meta->createInstance(pool);
}

igMetaObject *igIterateField::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igIterateField::retrieveVTablePointer()
{
    igIterateField temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igIterateField::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igIterateField::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igMetaObject::arkRegister, 0 };

    BaseLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igIterator::arkRegisterInternal,
        igIterator::getClassMeta,
        getClassMetaSafe,
        "igIterateField",
        sizeof(igIterateField),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void igIterateField::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool };
    static const char *names[] = { "_iterated", "_current" };
    static igMetaField **enumStorage[] = { &k_iterated, &k_current };
    static int offsets[] = { 8, 12 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 2);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 0);
        metaField->_metaObject = igMetaObject::getClassTypeLazy();
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}
