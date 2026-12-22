namespace Gap {
namespace Lua {

igMetaObject *igLuaGlue::_Meta;

igMetaObject *igLuaGlue::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *igLuaGlue::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igLuaGlue::retrieveVTablePointer()
{
    igLuaGlue temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igLuaGlue::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igLuaGlue::arkRegisterInternal()
{
    LuaLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igObject::arkRegisterInternal,
        igObject::getClassMeta,
        getClassMetaSafe,
        "igLuaGlue",
        sizeof(igLuaGlue),
        retrieveVTablePointer,
        0,
        0,
        0
    );
}
}
}
