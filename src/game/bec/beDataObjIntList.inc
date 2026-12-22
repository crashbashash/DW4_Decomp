namespace Gap {
namespace Bec {

igMetaObject *beDataObjIntList::_Meta;
igMetaField *beDataObjIntList::k_data;

beDataObjIntList *beDataObjIntList::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (beDataObjIntList *)_Meta->createInstance(pool);
}

igMetaObject *beDataObjIntList::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beDataObjIntList::retrieveVTablePointer()
{
    beDataObjIntList temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void beDataObjIntList::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beDataObjIntList::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igIntList::arkRegister, 0 };

    BecLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igNamedObject::arkRegisterInternal,
        igNamedObject::getClassMeta,
        getClassMetaSafe,
        "beDataObjIntList",
        sizeof(beDataObjIntList),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void beDataObjIntList::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igObjectRefMetaField::_instantiateFromPool };
    static const char *names[] = { "_data" };
    static igMetaField **enumStorage[] = { &k_data };
    static int offsets[] = { 12 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 1);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 0);
        metaField->_metaObject = igIntList::getClassTypeLazy();
        metaField->_construct = 1;
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}

