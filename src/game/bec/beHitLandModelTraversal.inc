namespace Gap {
namespace Bec {

igMetaObject *beHitLandModelTraversal::_Meta;
igMetaField *beHitLandModelTraversal::k_order;

beHitLandModelTraversal *beHitLandModelTraversal::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (beHitLandModelTraversal *)_Meta->createInstance(pool);
}

igMetaObject *beHitLandModelTraversal::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *beHitLandModelTraversal::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beHitLandModelTraversal::retrieveVTablePointer()
{
    beHitLandModelTraversal temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void beHitLandModelTraversal::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beHitLandModelTraversal::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { beHitLandModelOrder::arkRegister, 0 };

    BecLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igIntersectTraversal::arkRegisterInternal,
        igIntersectTraversal::getClassMeta,
        getClassMetaSafe,
        "beHitLandModelTraversal",
        sizeof(beHitLandModelTraversal),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void beHitLandModelTraversal::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igObjectRefMetaField::_instantiateFromPool };
    static const char *names[] = { "_order" };
    static igMetaField **enumStorage[] = { &k_order };
    static int offsets[] = { 64 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 1);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 0);
        metaField->_metaObject = beHitLandModelOrder::getClassTypeLazy();
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}

