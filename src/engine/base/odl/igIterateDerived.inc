namespace Gap {
namespace Opt {

igMetaObject *igIterateDerived::_Meta;
igMetaField *igIterateDerived::k_iterated;
igMetaField *igIterateDerived::k_current;

igIterateDerived *igIterateDerived::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (igIterateDerived *)_Meta->createInstance(pool);
}

igMetaObject *igIterateDerived::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igIterateDerived::retrieveVTablePointer()
{
    igIterateDerived temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igIterateDerived::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igIterateDerived::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igMetaObject::arkRegister, 0 };

    BaseLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igIterator::arkRegisterInternal,
        igIterator::getClassMeta,
        getClassMetaSafe,
        "igIterateDerived",
        sizeof(igIterateDerived),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void igIterateDerived::arkRegisterInitialize()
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
