namespace Gap {
namespace Bec {

igMetaObject *beHitLandResultData::_Meta;
igMetaField *beHitLandResultData::k_infoName;
igMetaField *beHitLandResultData::k_ramNo;

beHitLandResultData *beHitLandResultData::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (beHitLandResultData *)_Meta->createInstance(pool);
}

igMetaObject *beHitLandResultData::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beHitLandResultData::retrieveVTablePointer()
{
    beHitLandResultData temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void beHitLandResultData::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beHitLandResultData::arkRegisterInternal()
{
    BecLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igObject::arkRegisterInternal,
        igObject::getClassMeta,
        getClassMetaSafe,
        "beHitLandResultData",
        sizeof(beHitLandResultData),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        0
    );
}

void beHitLandResultData::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igStringMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool };
    static const char *names[] = { "_infoName", "_ramNo" };
    static igMetaField **enumStorage[] = { &k_infoName, &k_ramNo };
    static int offsets[] = { 8, 12 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 2);
    {
        igStringMetaField *metaField = (igStringMetaField *)metaObject->getIndexedMetaField(start + 0);
        metaField->setDefault("");
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}

