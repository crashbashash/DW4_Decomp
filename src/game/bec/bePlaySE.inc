namespace Gap {
namespace Bec {

igMetaObject *bePlaySE::_Meta;
igMetaField *bePlaySE::k_id;
igMetaField *bePlaySE::k_time;

bePlaySE *bePlaySE::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (bePlaySE *)_Meta->createInstance(pool);
}

igMetaObject *bePlaySE::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *bePlaySE::retrieveVTablePointer()
{
    bePlaySE temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void bePlaySE::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *bePlaySE::arkRegisterInternal()
{
    BecLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igObject::arkRegisterInternal,
        igObject::getClassMeta,
        getClassMetaSafe,
        "bePlaySE",
        sizeof(bePlaySE),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        0
    );
}

void bePlaySE::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igLongMetaField::_instantiateFromPool };
    static const char *names[] = { "_id", "_time" };
    static igMetaField **enumStorage[] = { &k_id, &k_time };
    static int offsets[] = { 8, 16 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 2);
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}

