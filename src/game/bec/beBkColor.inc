namespace Gap {
namespace Bec {

igMetaObject *beBkColor::_Meta;
igMetaField *beBkColor::k_isClear;

beBkColor *beBkColor::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (beBkColor *)_Meta->createInstance(pool);
}

igMetaObject *beBkColor::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *beBkColor::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beBkColor::retrieveVTablePointer()
{
    beBkColor temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void beBkColor::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beBkColor::arkRegisterInternal()
{
    BecLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        beBaseInfoManager::arkRegisterInternal,
        beBaseInfoManager::getClassMeta,
        getClassMetaSafe,
        "beBkColor",
        sizeof(beBkColor),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        0
    );
}

void beBkColor::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igBoolMetaField::_instantiateFromPool };
    static const char *names[] = { "_isClear" };
    static igMetaField **enumStorage[] = { &k_isClear };
    static int offsets[] = { 32 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 1);
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}

