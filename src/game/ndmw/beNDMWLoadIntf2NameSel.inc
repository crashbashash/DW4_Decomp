namespace Gap {
namespace Bec {

igMetaObject *beNDMWLoadIntf2NameSel::_Meta;
igMetaField *beNDMWLoadIntf2NameSel::k_name;
igMetaField *beNDMWLoadIntf2NameSel::k_messenger;
igMetaField *beNDMWLoadIntf2NameSel::k_padManager;
igMetaField *beNDMWLoadIntf2NameSel::k_comMdlCtrl;
igMetaField *beNDMWLoadIntf2NameSel::k_textOrder;
igMetaField *beNDMWLoadIntf2NameSel::k_ramNo;
igMetaField *beNDMWLoadIntf2NameSel::k_selDataNo;
igMetaField *beNDMWLoadIntf2NameSel::k_langID;
igMetaField *beNDMWLoadIntf2NameSel::k_tateMax;
igMetaField *beNDMWLoadIntf2NameSel::k_tateMin;
igMetaField *beNDMWLoadIntf2NameSel::k_tatePoint;
igMetaField *beNDMWLoadIntf2NameSel::k_yokoPoint;
igMetaField *beNDMWLoadIntf2NameSel::k_yokoCurPos;
igMetaField *beNDMWLoadIntf2NameSel::k_oldPadData;
igMetaField *beNDMWLoadIntf2NameSel::k_nameMojiMax;
igMetaField *beNDMWLoadIntf2NameSel::k_nameCurPos;
igMetaField *beNDMWLoadIntf2NameSel::k_isEnd;
igMetaField *beNDMWLoadIntf2NameSel::k_isMakeName;
igMetaField *beNDMWLoadIntf2NameSel::k_isQuestion;
igMetaField *beNDMWLoadIntf2NameSel::k_isAnswer;
igMetaField *beNDMWLoadIntf2NameSel::k_isNameOK;
igMetaField *beNDMWLoadIntf2NameSel::k_isSideCur;
igMetaField *beNDMWLoadIntf2NameSel::k_st0;
igMetaField *beNDMWLoadIntf2NameSel::k_st1;
igMetaField *beNDMWLoadIntf2NameSel::k_st2;
igMetaField *beNDMWLoadIntf2NameSel::k_st3;

beNDMWLoadIntf2NameSel *beNDMWLoadIntf2NameSel::_instantiateFromPool(igMemoryPoolView *pool)
{
    arkRegister();
    return (beNDMWLoadIntf2NameSel *)igMetaObject_CreateInstance(_Meta, pool);
}

igMetaObject *beNDMWLoadIntf2NameSel::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beNDMWLoadIntf2NameSel::retrieveVTablePointer()
{
    beNDMWLoadIntf2NameSel temporary;
    return *(void **)(((char *)&temporary) + g_objectSystem->vtableProbeOffset);
}

void beNDMWLoadIntf2NameSel::arkRegister()
{
    igMetaObject_RunStaticInit(arkRegisterInternal);
}

CallbackArray *beNDMWLoadIntf2NameSel::arkRegisterInternal()
{
    static igMetaObjectCallback regFunctions[] = { Gap::Bec::beMessenger::arkRegister, Gap::Bec::bePadManager::arkRegister, Gap::Bec::beNDMWLoadIntf2ComMdlCtrl::arkRegister, Gap::Bec::beNDMWLoadIntf2TextOrder::arkRegister, 0 };

    NdmwLibrary_MarkRegistered();
    return igMetaObject_RegisterClass(
        false,
        &_Meta,
        Gap::Bec::beBaseInfoData::arkRegisterInternal,
        Gap::Bec::beBaseInfoData::getClassMeta,
        (igMetaObjectCallback)getClassMetaSafe,
        "beNDMWLoadIntf2NameSel",
        sizeof(beNDMWLoadIntf2NameSel),
        (igMetaObjectGetVTableFunction)retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void beNDMWLoadIntf2NameSel::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igIntMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igIntMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igIntMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igIntMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igIntMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igIntMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igIntMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igIntMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igIntMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igIntMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igIntMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igBoolMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igBoolMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igBoolMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igBoolMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igBoolMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igBoolMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igIntMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igIntMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igIntMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igIntMetaField::_instantiateFromPool };
    static const char *names[] = { "_messenger", "_padManager", "_comMdlCtrl", "_textOrder", "_ramNo", "_selDataNo", "_langID", "_tateMax", "_tateMin", "_tatePoint", "_yokoPoint", "_yokoCurPos", "_oldPadData", "_nameMojiMax", "_nameCurPos", "_isEnd", "_isMakeName", "_isQuestion", "_isAnswer", "_isNameOK", "_isSideCur", "_st0", "_st1", "_st2", "_st3" };
    static igMetaField **enumStorage[] = { &k_messenger, &k_padManager, &k_comMdlCtrl, &k_textOrder, &k_ramNo, &k_selDataNo, &k_langID, &k_tateMax, &k_tateMin, &k_tatePoint, &k_yokoPoint, &k_yokoCurPos, &k_oldPadData, &k_nameMojiMax, &k_nameCurPos, &k_isEnd, &k_isMakeName, &k_isQuestion, &k_isAnswer, &k_isNameOK, &k_isSideCur, &k_st0, &k_st1, &k_st2, &k_st3 };
    static int offsets[] = { 16, 20, 24, 28, 32, 36, 40, 44, 48, 52, 56, 60, 64, 68, 72, 76, 77, 78, 79, 80, 81, 84, 88, 92, 96 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = igMetaObject_GetFieldCount(metaObject);

    igMetaObject_CreateFields(metaObject, instFuncs, 25);
    {
        igStringMetaField *metaField = (igStringMetaField *)igMetaObject_FindFieldByName(metaObject, "_name");
        int metaIndex = ((__internalNonRefCountedObjectList *)metaObject->_metaFields)->find(metaField);
        metaField = (igStringMetaField *)((igObjectDispatchView *)metaField)->CloneViaMetadata(1);
        metaField->setDefault("NAMESEL");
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
        igIntMetaField *metaField = (igIntMetaField *)igMetaObject_GetFieldAt(metaObject, start + 14);
        metaField->setDefault(-1);
    }
    igMetaObject_NameFields(metaObject, names, enumStorage, offsets, start);
}
}
}

