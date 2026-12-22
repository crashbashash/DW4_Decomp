namespace Gap {
namespace Bec {

igMetaObject *beLuaState::_Meta;
igMetaField *beLuaState::k_lp;

beLuaState *beLuaState::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (beLuaState *)_Meta->createInstance(pool);
}

igMetaObject *beLuaState::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *beLuaState::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beLuaState::retrieveVTablePointer()
{
    beLuaState temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void beLuaState::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beLuaState::arkRegisterInternal()
{
    BecLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igLuaState::arkRegisterInternal,
        igLuaState::getClassMeta,
        getClassMetaSafe,
        "beLuaState",
        sizeof(beLuaState),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        0
    );
}

void beLuaState::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igRawRefMetaField::_instantiateFromPool };
    static const char *names[] = { "_lp" };
    static igMetaField **enumStorage[] = { &k_lp };
    static int offsets[] = { 20 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 1);
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}

