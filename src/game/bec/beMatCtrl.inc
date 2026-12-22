namespace Gap {
namespace Bec {

igMetaObject *beMatCtrl::_Meta;
igMetaField *beMatCtrl::k_wkChkMat;
igMetaField *beMatCtrl::k_wkChkPl;
igMetaField *beMatCtrl::k_wkChgFlagNO;
igMetaField *beMatCtrl::k_wkChgFlag;
igMetaField *beMatCtrl::k_wkPlExist;
igMetaField *beMatCtrl::k_wkMatOnList;
igMetaField *beMatCtrl::k_wkMatOldOnList;
igMetaField *beMatCtrl::k_isLuaCallDisp;
igMetaField *beMatCtrl::k_lua;

beMatCtrl *beMatCtrl::_instantiateFromPool(igMemoryPoolView *pool)
{
    arkRegister();
    return (beMatCtrl *)igMetaObject_CreateInstance(_Meta, pool);
}

igMetaObject *beMatCtrl::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject_Create(Memory_GetAllocatorBySelector(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *beMatCtrl::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beMatCtrl::retrieveVTablePointer()
{
    beMatCtrl temporary;
    return *(void **)(((char *)&temporary) + g_objectSystem->vtableProbeOffset);
}

void beMatCtrl::arkRegister()
{
    igMetaObject_RunStaticInit(arkRegisterInternal);
}

CallbackArray *beMatCtrl::arkRegisterInternal()
{
    static igMetaObjectCallback regFunctions[] = { Gap::Core::igIntList::arkRegister, beLua_EnsureRegistered, 0 };

    BecLibrary_MarkRegistered();
    return igMetaObject_RegisterClass(
        false,
        &_Meta,
        Gap::Bec::beBaseInfoManager::arkRegisterInternal,
        Gap::Bec::beBaseInfoManager::getClassMeta,
        (igMetaObjectCallback)getClassMetaSafe,
        "beMatCtrl",
        sizeof(beMatCtrl),
        (igMetaObjectGetVTableFunction)retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void beMatCtrl::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)Gap::Core::igIntMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igIntMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igIntMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igBoolMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igBoolArrayMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igBoolMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool };
    static const char *names[] = { "_wkChkMat", "_wkChkPl", "_wkChgFlagNO", "_wkChgFlag", "_wkPlExist", "_wkMatOnList", "_wkMatOldOnList", "_isLuaCallDisp", "_lua" };
    static igMetaField **enumStorage[] = { &k_wkChkMat, &k_wkChkPl, &k_wkChgFlagNO, &k_wkChgFlag, &k_wkPlExist, &k_wkMatOnList, &k_wkMatOldOnList, &k_isLuaCallDisp, &k_lua };
    static int offsets[] = { 40, 44, 48, 52, 32, 56, 60, 64, 36 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = igMetaObject_GetFieldCount(metaObject);

    igMetaObject_CreateFields(metaObject, instFuncs, 9);
    {
        igBoolArrayMetaField *metaField = (igBoolArrayMetaField *)igMetaObject_GetFieldAt(metaObject, start + 4);
        metaField->_num = 4;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 5);
        metaField->_metaObject = (int)Gap::Core::igIntList::getClassTypeLazy();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 6);
        metaField->_metaObject = (int)Gap::Core::igIntList::getClassTypeLazy();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 8);
        metaField->_metaObject = (int)beLua_GetOrCreateMetaObject();
        metaField->_refCounted = 0;
    }
    igMetaObject_NameFields(metaObject, names, enumStorage, offsets, start);
}
}
}

