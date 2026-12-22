namespace Gap {
namespace Bec {

igMetaObject *beNDMWLoadIntf2SelSlot::_Meta;
igMetaField *beNDMWLoadIntf2SelSlot::k_name;
igMetaField *beNDMWLoadIntf2SelSlot::k_messenger;
igMetaField *beNDMWLoadIntf2SelSlot::k_padManager;
igMetaField *beNDMWLoadIntf2SelSlot::k_comMdlCtrl;
igMetaField *beNDMWLoadIntf2SelSlot::k_textOrder;
igMetaField *beNDMWLoadIntf2SelSlot::k_commonIntf;
igMetaField *beNDMWLoadIntf2SelSlot::k_kindHard;
igMetaField *beNDMWLoadIntf2SelSlot::k_oldPadData;
igMetaField *beNDMWLoadIntf2SelSlot::k_selMax;
igMetaField *beNDMWLoadIntf2SelSlot::k_ramNo;
igMetaField *beNDMWLoadIntf2SelSlot::k_isOpen;
igMetaField *beNDMWLoadIntf2SelSlot::k_isSelect;
igMetaField *beNDMWLoadIntf2SelSlot::k_isCansel;
igMetaField *beNDMWLoadIntf2SelSlot::k_isReOpenReq;
igMetaField *beNDMWLoadIntf2SelSlot::k_isEnd;
igMetaField *beNDMWLoadIntf2SelSlot::k_selPoint;
igMetaField *beNDMWLoadIntf2SelSlot::k_mcSelPoint;
igMetaField *beNDMWLoadIntf2SelSlot::k_mode;
igMetaField *beNDMWLoadIntf2SelSlot::k_mcStat;
igMetaField *beNDMWLoadIntf2SelSlot::k_st0;
igMetaField *beNDMWLoadIntf2SelSlot::k_st1;
igMetaField *beNDMWLoadIntf2SelSlot::k_st2;
igMetaField *beNDMWLoadIntf2SelSlot::k_st3;

beNDMWLoadIntf2SelSlot *beNDMWLoadIntf2SelSlot::_instantiateFromPool(igMemoryPoolView *pool)
{
    arkRegister();
    return (beNDMWLoadIntf2SelSlot *)igMetaObject_CreateInstance(_Meta, pool);
}

igMetaObject *beNDMWLoadIntf2SelSlot::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beNDMWLoadIntf2SelSlot::retrieveVTablePointer()
{
    beNDMWLoadIntf2SelSlot temporary;
    return *(void **)(((char *)&temporary) + g_objectSystem->vtableProbeOffset);
}

void beNDMWLoadIntf2SelSlot::arkRegister()
{
    igMetaObject_RunStaticInit(arkRegisterInternal);
}

CallbackArray *beNDMWLoadIntf2SelSlot::arkRegisterInternal()
{
    static igMetaObjectCallback regFunctions[] = { Gap::Bec::beMessenger::arkRegister, Gap::Bec::bePadManager::arkRegister, Gap::Bec::beNDMWLoadIntf2ComMdlCtrl::arkRegister, Gap::Bec::beNDMWLoadIntf2TextOrder::arkRegister, Gap::Bec::beNDMWLoadCtrl2CommonIntf::arkRegister, 0 };

    NdmwLibrary_MarkRegistered();
    return igMetaObject_RegisterClass(
        false,
        &_Meta,
        Gap::Bec::beBaseInfoData::arkRegisterInternal,
        Gap::Bec::beBaseInfoData::getClassMeta,
        (igMetaObjectCallback)getClassMetaSafe,
        "beNDMWLoadIntf2SelSlot",
        sizeof(beNDMWLoadIntf2SelSlot),
        (igMetaObjectGetVTableFunction)retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void beNDMWLoadIntf2SelSlot::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igIntMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igIntMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igIntMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igIntMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igBoolMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igBoolMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igBoolMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igBoolMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igBoolMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igIntMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igIntMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igIntMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igIntMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igIntMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igIntMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igIntMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igIntMetaField::_instantiateFromPool };
    static const char *names[] = { "_messenger", "_padManager", "_comMdlCtrl", "_textOrder", "_commonIntf", "_kindHard", "_oldPadData", "_selMax", "_ramNo", "_isOpen", "_isSelect", "_isCansel", "_isReOpenReq", "_isEnd", "_selPoint", "_mcSelPoint", "_mode", "_mcStat", "_st0", "_st1", "_st2", "_st3" };
    static igMetaField **enumStorage[] = { &k_messenger, &k_padManager, &k_comMdlCtrl, &k_textOrder, &k_commonIntf, &k_kindHard, &k_oldPadData, &k_selMax, &k_ramNo, &k_isOpen, &k_isSelect, &k_isCansel, &k_isReOpenReq, &k_isEnd, &k_selPoint, &k_mcSelPoint, &k_mode, &k_mcStat, &k_st0, &k_st1, &k_st2, &k_st3 };
    static int offsets[] = { 16, 20, 24, 28, 32, 36, 40, 44, 48, 52, 53, 54, 55, 56, 60, 64, 68, 72, 76, 80, 84, 88 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = igMetaObject_GetFieldCount(metaObject);

    igMetaObject_CreateFields(metaObject, instFuncs, 22);
    {
        igStringMetaField *metaField = (igStringMetaField *)igMetaObject_FindFieldByName(metaObject, "_name");
        int metaIndex = ((__internalNonRefCountedObjectList *)metaObject->_metaFields)->find(metaField);
        metaField = (igStringMetaField *)((igObjectDispatchView *)metaField)->CloneViaMetadata(1);
        metaField->setDefault("SELSLOT");
        metaField->_externalEnumStorage = (int)&k_name;
        igMetaObject_FinalizeAndReplaceField(metaObject, metaIndex, (::igMetaField *)metaField);
        metaField->release();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 0);
        metaField->_metaObject = (int)Gap::Bec::beMessenger::getClassTypeLazy();
        metaField->_refCounted = 0;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 1);
        metaField->_metaObject = (int)Gap::Bec::bePadManager::getClassTypeLazy();
        metaField->_refCounted = 0;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 2);
        metaField->_metaObject = (int)Gap::Bec::beNDMWLoadIntf2ComMdlCtrl::getClassTypeLazy();
        metaField->_refCounted = 0;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 3);
        metaField->_metaObject = (int)Gap::Bec::beNDMWLoadIntf2TextOrder::getClassTypeLazy();
        metaField->_refCounted = 0;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 4);
        metaField->_metaObject = (int)Gap::Bec::beNDMWLoadCtrl2CommonIntf::getClassTypeLazy();
        metaField->_refCounted = 0;
    }
    igMetaObject_NameFields(metaObject, names, enumStorage, offsets, start);
}
}
}

