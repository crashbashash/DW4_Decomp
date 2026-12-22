namespace Gap {
namespace Bec {

igMetaObject *beNumVerInsideData::_Meta;
igMetaField *beNumVerInsideData::k_index;
igMetaField *beNumVerInsideData::k_kind;

beNumVerInsideData *beNumVerInsideData::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (beNumVerInsideData *)_Meta->createInstance(pool);
}

igMetaObject *beNumVerInsideData::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beNumVerInsideData::retrieveVTablePointer()
{
    beNumVerInsideData temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void beNumVerInsideData::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beNumVerInsideData::arkRegisterInternal()
{
    BecLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igObject::arkRegisterInternal,
        igObject::getClassMeta,
        getClassMetaSafe,
        "beNumVerInsideData",
        sizeof(beNumVerInsideData),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        0
    );
}

void beNumVerInsideData::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool };
    static const char *names[] = { "_index", "_kind" };
    static igMetaField **enumStorage[] = { &k_index, &k_kind };
    static int offsets[] = { 8, 12 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 2);
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}

