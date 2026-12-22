namespace Gap {
namespace Bec {

igMetaObject *beDataObjBool::_Meta;
igMetaField *beDataObjBool::k_data;

beDataObjBool *beDataObjBool::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (beDataObjBool *)_Meta->createInstance(pool);
}

igMetaObject *beDataObjBool::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beDataObjBool::retrieveVTablePointer()
{
    beDataObjBool temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void beDataObjBool::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beDataObjBool::arkRegisterInternal()
{
    BecLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igNamedObject::arkRegisterInternal,
        igNamedObject::getClassMeta,
        getClassMetaSafe,
        "beDataObjBool",
        sizeof(beDataObjBool),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        0
    );
}

void beDataObjBool::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igBoolMetaField::_instantiateFromPool };
    static const char *names[] = { "_data" };
    static igMetaField **enumStorage[] = { &k_data };
    static int offsets[] = { 12 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 1);
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}

