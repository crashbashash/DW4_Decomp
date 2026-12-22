namespace Gap {
namespace Bec {

igMetaObject *beLua::_Meta;
igMetaField *beLua::k_system;
igMetaField *beLua::k_infoList;
igMetaField *beLua::k_luaState;
igMetaField *beLua::k_luaGlue;

beLua *beLua::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (beLua *)_Meta->createInstance(pool);
}

igMetaObject *beLua::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *beLua::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beLua::retrieveVTablePointer()
{
    beLua temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}
}
}

namespace Gap {
namespace Bec {

void beLua::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beLua::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { beSystem::arkRegister, beBaseInfoList::arkRegister, beLuaState::arkRegister, Gap::Lua::igLuaGlue::arkRegister, 0 };

    BecLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igInfoManager::arkRegisterInternal,
        igInfoManager::getClassMeta,
        getClassMetaSafe,
        "beLua",
        sizeof(beLua),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void beLua::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool };
    static const char *names[] = { "_system", "_infoList", "_luaState", "_luaGlue" };
    static igMetaField **enumStorage[] = { &k_system, &k_infoList, &k_luaState, &k_luaGlue };
    static int offsets[] = { 16, 20, 24, 28 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 4);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 0);
        metaField->_metaObject = beSystem::getClassTypeLazy();
        metaField->_refCounted = 0;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 1);
        metaField->_metaObject = beBaseInfoList::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 2);
        metaField->_metaObject = beLuaState::getClassTypeLazy();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 3);
        metaField->_metaObject = Gap::Lua::igLuaGlue::getClassTypeLazy();
        metaField->_construct = 1;
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}
