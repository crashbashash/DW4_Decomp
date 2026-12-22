namespace Gap {
namespace Lua {

igMetaObject *igLuaState::_Meta;
igMetaField *igLuaState::k_luaState;
igMetaField *igLuaState::k_memPool;

igMetaObject *igLuaState::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igLuaState::retrieveVTablePointer()
{
    igLuaState temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igLuaState::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igLuaState::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igMemoryPool::arkRegister, 0 };

    LuaLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igNamedObject::arkRegisterInternal,
        igNamedObject::getClassMeta,
        getClassMetaSafe,
        "igLuaState",
        sizeof(igLuaState),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void igLuaState::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igRawRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool };
    static const char *names[] = { "_luaState", "_memPool" };
    static igMetaField **enumStorage[] = { &k_luaState, &k_memPool };
    static int offsets[] = { 12, 16 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 2);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 1);
        metaField->_metaObject = igMemoryPool::getClassTypeLazy();
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}
