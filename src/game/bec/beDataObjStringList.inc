namespace Gap {
namespace Bec {

igMetaObject *beDataObjStringList::_Meta;
igMetaField *beDataObjStringList::k_data;

beDataObjStringList *beDataObjStringList::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (beDataObjStringList *)_Meta->createInstance(pool);
}

igMetaObject *beDataObjStringList::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beDataObjStringList::retrieveVTablePointer()
{
    beDataObjStringList temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void beDataObjStringList::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beDataObjStringList::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igStringRefList::arkRegister, 0 };

    BecLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igNamedObject::arkRegisterInternal,
        igNamedObject::getClassMeta,
        getClassMetaSafe,
        "beDataObjStringList",
        sizeof(beDataObjStringList),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void beDataObjStringList::arkRegisterInitialize()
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
        metaField->_metaObject = igStringRefList::getClassTypeLazy();
        metaField->_construct = 1;
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}

