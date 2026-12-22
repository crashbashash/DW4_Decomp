namespace Gap {
namespace Bec {

igMetaObject *beNDMWLoadIntf2Diffselect::_Meta;
igMetaField *beNDMWLoadIntf2Diffselect::k_name;
igMetaField *beNDMWLoadIntf2Diffselect::k_selectPoint;
igMetaField *beNDMWLoadIntf2Diffselect::k_maxSel;
igMetaField *beNDMWLoadIntf2Diffselect::k_plNo;
igMetaField *beNDMWLoadIntf2Diffselect::k_result;
igMetaField *beNDMWLoadIntf2Diffselect::k_kind;
igMetaField *beNDMWLoadIntf2Diffselect::k_isEnd;
igMetaField *beNDMWLoadIntf2Diffselect::k_isCancel;
igMetaField *beNDMWLoadIntf2Diffselect::k_padManager;
igMetaField *beNDMWLoadIntf2Diffselect::k_comMdlCtrl;
igMetaField *beNDMWLoadIntf2Diffselect::k_textOrder;
igMetaField *beNDMWLoadIntf2Diffselect::k_commonIntf;
igMetaField *beNDMWLoadIntf2Diffselect::k_mesWin;
igMetaField *beNDMWLoadIntf2Diffselect::k_st0;
igMetaField *beNDMWLoadIntf2Diffselect::k_st1;
igMetaField *beNDMWLoadIntf2Diffselect::k_st2;
igMetaField *beNDMWLoadIntf2Diffselect::k_st3;

beNDMWLoadIntf2Diffselect *beNDMWLoadIntf2Diffselect::_instantiateFromPool(igMemoryPoolView *pool)
{
    arkRegister();
    return (beNDMWLoadIntf2Diffselect *)igMetaObject_CreateInstance(_Meta, pool);
}

igMetaObject *beNDMWLoadIntf2Diffselect::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beNDMWLoadIntf2Diffselect::retrieveVTablePointer()
{
    beNDMWLoadIntf2Diffselect temporary;
    return *(void **)(((char *)&temporary) + g_objectSystem->vtableProbeOffset);
}

void beNDMWLoadIntf2Diffselect::arkRegister()
{
    igMetaObject_RunStaticInit(arkRegisterInternal);
}

CallbackArray *beNDMWLoadIntf2Diffselect::arkRegisterInternal()
{
    static igMetaObjectCallback regFunctions[] = { Gap::Bec::bePadManager::arkRegister, Gap::Bec::beNDMWLoadIntf2ComMdlCtrl::arkRegister, Gap::Bec::beNDMWLoadIntf2TextOrder::arkRegister, Gap::Bec::beNDMWLoadCtrl2CommonIntf::arkRegister, Gap::Bec::beNDMWLoadIntf2MesWin::arkRegister, 0 };

    NdmwLibrary_MarkRegistered();
    return igMetaObject_RegisterClass(
        false,
        &_Meta,
        Gap::Bec::beBaseInfoData::arkRegisterInternal,
        Gap::Bec::beBaseInfoData::getClassMeta,
        (igMetaObjectCallback)getClassMetaSafe,
        "beNDMWLoadIntf2Diffselect",
        sizeof(beNDMWLoadIntf2Diffselect),
        (igMetaObjectGetVTableFunction)retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void beNDMWLoadIntf2Diffselect::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)Gap::Core::igIntMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igIntMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igIntMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igIntMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igIntMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igBoolMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igBoolMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igIntMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igIntMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igIntMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igIntMetaField::_instantiateFromPool };
    static const char *names[] = { "_selectPoint", "_maxSel", "_plNo", "_result", "_kind", "_isEnd", "_isCancel", "_padManager", "_comMdlCtrl", "_textOrder", "_commonIntf", "_mesWin", "_st0", "_st1", "_st2", "_st3" };
    static igMetaField **enumStorage[] = { &k_selectPoint, &k_maxSel, &k_plNo, &k_result, &k_kind, &k_isEnd, &k_isCancel, &k_padManager, &k_comMdlCtrl, &k_textOrder, &k_commonIntf, &k_mesWin, &k_st0, &k_st1, &k_st2, &k_st3 };
    static int offsets[] = { 16, 20, 24, 28, 32, 36, 37, 40, 44, 48, 52, 56, 60, 64, 68, 72 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = igMetaObject_GetFieldCount(metaObject);

    igMetaObject_CreateFields(metaObject, instFuncs, 16);
    {
        igStringMetaField *metaField = (igStringMetaField *)igMetaObject_FindFieldByName(metaObject, "_name");
        int metaIndex = ((__internalNonRefCountedObjectList *)metaObject->_metaFields)->find(metaField);
        metaField = (igStringMetaField *)((igObjectDispatchView *)metaField)->CloneViaMetadata(1);
        metaField->setDefault("DIFFSELECT");
        metaField->_externalEnumStorage = (int)&k_name;
        igMetaObject_FinalizeAndReplaceField(metaObject, metaIndex, (::igMetaField *)metaField);
        metaField->release();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 7);
        metaField->_metaObject = (int)Gap::Bec::bePadManager::getClassTypeLazy();
        metaField->_refCounted = 0;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 8);
        metaField->_metaObject = (int)Gap::Bec::beNDMWLoadIntf2ComMdlCtrl::getClassTypeLazy();
        metaField->_refCounted = 0;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 9);
        metaField->_metaObject = (int)Gap::Bec::beNDMWLoadIntf2TextOrder::getClassTypeLazy();
        metaField->_refCounted = 0;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 10);
        metaField->_metaObject = (int)Gap::Bec::beNDMWLoadCtrl2CommonIntf::getClassTypeLazy();
        metaField->_refCounted = 0;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 11);
        metaField->_metaObject = (int)Gap::Bec::beNDMWLoadIntf2MesWin::getClassTypeLazy();
        metaField->_refCounted = 0;
    }
    igMetaObject_NameFields(metaObject, names, enumStorage, offsets, start);
}
}
}

