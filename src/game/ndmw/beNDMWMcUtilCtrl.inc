namespace Gap {
namespace Bec {

igMetaObject *beNDMWMcUtilCtrl::_Meta;
igMetaField *beNDMWMcUtilCtrl::k_messenger;
igMetaField *beNDMWMcUtilCtrl::k_isUseUtil;
igMetaField *beNDMWMcUtilCtrl::k_isRdy;
igMetaField *beNDMWMcUtilCtrl::k_isRun;
igMetaField *beNDMWMcUtilCtrl::k_isMtap;
igMetaField *beNDMWMcUtilCtrl::k_isFormatRun;
igMetaField *beNDMWMcUtilCtrl::k_tgCon;
igMetaField *beNDMWMcUtilCtrl::k_usePlNo;
igMetaField *beNDMWMcUtilCtrl::k_kind;
igMetaField *beNDMWMcUtilCtrl::k_result;
igMetaField *beNDMWMcUtilCtrl::k_isResult;
igMetaField *beNDMWMcUtilCtrl::k_svData;
igMetaField *beNDMWMcUtilCtrl::k_slot;
igMetaField *beNDMWMcUtilCtrl::k_st0;
igMetaField *beNDMWMcUtilCtrl::k_st1;
igMetaField *beNDMWMcUtilCtrl::k_st2;
igMetaField *beNDMWMcUtilCtrl::k_st3;

beNDMWMcUtilCtrl *beNDMWMcUtilCtrl::_instantiateFromPool(igMemoryPoolView *pool)
{
    arkRegister();
    return (beNDMWMcUtilCtrl *)igMetaObject_CreateInstance(_Meta, pool);
}

igMetaObject *beNDMWMcUtilCtrl::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject_Create(Memory_GetAllocatorBySelector(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *beNDMWMcUtilCtrl::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beNDMWMcUtilCtrl::retrieveVTablePointer()
{
    beNDMWMcUtilCtrl temporary;
    return *(void **)(((char *)&temporary) + g_objectSystem->vtableProbeOffset);
}

void beNDMWMcUtilCtrl::arkRegister()
{
    igMetaObject_RunStaticInit(arkRegisterInternal);
}

CallbackArray *beNDMWMcUtilCtrl::arkRegisterInternal()
{
    static igMetaObjectCallback regFunctions[] = { Gap::Bec::beMessenger::arkRegister, Gap::Bec::beSaveDataDeliver::arkRegister, Gap::Bec::beNDMWMcSlotList::arkRegister, 0 };

    NdmwLibrary_MarkRegistered();
    return igMetaObject_RegisterClass(
        false,
        &_Meta,
        Gap::Core::igObject::arkRegisterInternal,
        Gap::Core::igObject::getClassMeta,
        (igMetaObjectCallback)getClassMetaSafe,
        "beNDMWMcUtilCtrl",
        sizeof(beNDMWMcUtilCtrl),
        (igMetaObjectGetVTableFunction)retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void beNDMWMcUtilCtrl::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igBoolMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igBoolMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igBoolMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igBoolMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igBoolMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igIntMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igIntMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igIntMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igIntMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igBoolMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igIntMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igIntMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igIntMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igIntMetaField::_instantiateFromPool };
    static const char *names[] = { "_messenger", "_isUseUtil", "_isRdy", "_isRun", "_isMtap", "_isFormatRun", "_tgCon", "_usePlNo", "_kind", "_result", "_isResult", "_svData", "_slot", "_st0", "_st1", "_st2", "_st3" };
    static igMetaField **enumStorage[] = { &k_messenger, &k_isUseUtil, &k_isRdy, &k_isRun, &k_isMtap, &k_isFormatRun, &k_tgCon, &k_usePlNo, &k_kind, &k_result, &k_isResult, &k_svData, &k_slot, &k_st0, &k_st1, &k_st2, &k_st3 };
    static int offsets[] = { 8, 12, 13, 14, 15, 16, 20, 24, 28, 32, 36, 40, 44, 48, 52, 56, 60 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = igMetaObject_GetFieldCount(metaObject);

    igMetaObject_CreateFields(metaObject, instFuncs, 17);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 0);
        metaField->_metaObject = (int)Gap::Bec::beMessenger::getClassTypeLazy();
        metaField->_refCounted = 0;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 11);
        metaField->_metaObject = (int)Gap::Bec::beSaveDataDeliver::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 12);
        metaField->_metaObject = (int)Gap::Bec::beNDMWMcSlotList::getClassTypeLazy();
        metaField->_construct = 1;
    }
    igMetaObject_NameFields(metaObject, names, enumStorage, offsets, start);
}
}
}

