namespace Gap {
namespace Bec {

igMetaObject *beGenerater::_Meta;
igMetaField *beGenerater::k_luaManager;
igMetaField *beGenerater::k_isPerfectDrop;

beGenerater *beGenerater::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (beGenerater *)_Meta->createInstance(pool);
}

igMetaObject *beGenerater::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *beGenerater::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beGenerater::retrieveVTablePointer()
{
    beGenerater temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void beGenerater::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beGenerater::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { beLua::arkRegister, 0 };

    BecLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        beBaseInfoManager::arkRegisterInternal,
        beBaseInfoManager::getClassMeta,
        getClassMetaSafe,
        "beGenerater",
        sizeof(beGenerater),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void beGenerater::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igBoolMetaField::_instantiateFromPool };
    static const char *names[] = { "_luaManager", "_isPerfectDrop" };
    static igMetaField **enumStorage[] = { &k_luaManager, &k_isPerfectDrop };
    static int offsets[] = { 32, 36 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 2);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 0);
        metaField->_metaObject = beLua::getClassTypeLazy();
        metaField->_refCounted = 0;
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}

