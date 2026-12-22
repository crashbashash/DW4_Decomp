namespace Gap {
namespace Bec {

igMetaObject *beChangePosTransform::_Meta;
igMetaField *beChangePosTransform::k_oldPos;

beChangePosTransform *beChangePosTransform::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (beChangePosTransform *)_Meta->createInstance(pool);
}

igMetaObject *beChangePosTransform::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *beChangePosTransform::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beChangePosTransform::retrieveVTablePointer()
{
    beChangePosTransform temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void beChangePosTransform::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beChangePosTransform::arkRegisterInternal()
{
    BecLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        beBaseInfoManager::arkRegisterInternal,
        beBaseInfoManager::getClassMeta,
        getClassMetaSafe,
        "beChangePosTransform",
        sizeof(beChangePosTransform),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        0
    );
}

void beChangePosTransform::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igVec3fMetaField::_instantiateFromPool };
    static const char *names[] = { "_oldPos" };
    static igMetaField **enumStorage[] = { &k_oldPos };
    static int offsets[] = { 32 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 1);
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}

