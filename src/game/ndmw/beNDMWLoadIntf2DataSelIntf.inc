namespace Gap {
namespace Bec {

igMetaObject *beNDMWLoadIntf2DataSelIntf::_Meta;
igMetaField *beNDMWLoadIntf2DataSelIntf::k_name;
igMetaField *beNDMWLoadIntf2DataSelIntf::k_mcSelPoint;
igMetaField *beNDMWLoadIntf2DataSelIntf::k_svDataSelPoint;
igMetaField *beNDMWLoadIntf2DataSelIntf::k_padManager;
igMetaField *beNDMWLoadIntf2DataSelIntf::k_comMdlCtrl;
igMetaField *beNDMWLoadIntf2DataSelIntf::k_textOrder;
igMetaField *beNDMWLoadIntf2DataSelIntf::k_commonIntf;
igMetaField *beNDMWLoadIntf2DataSelIntf::k_mesWin;
igMetaField *beNDMWLoadIntf2DataSelIntf::k_statDisp;
igMetaField *beNDMWLoadIntf2DataSelIntf::k_isSaveArea;
igMetaField *beNDMWLoadIntf2DataSelIntf::k_isUpStatWin;
igMetaField *beNDMWLoadIntf2DataSelIntf::k_isDownStatWin;
igMetaField *beNDMWLoadIntf2DataSelIntf::k_isSlotWin;
igMetaField *beNDMWLoadIntf2DataSelIntf::k_isSelCur;
igMetaField *beNDMWLoadIntf2DataSelIntf::k_kind;
igMetaField *beNDMWLoadIntf2DataSelIntf::k_plNo;
igMetaField *beNDMWLoadIntf2DataSelIntf::k_mesKind;
igMetaField *beNDMWLoadIntf2DataSelIntf::k_result;
igMetaField *beNDMWLoadIntf2DataSelIntf::k_isEnd;
igMetaField *beNDMWLoadIntf2DataSelIntf::k_isCancel;
igMetaField *beNDMWLoadIntf2DataSelIntf::k_st0;
igMetaField *beNDMWLoadIntf2DataSelIntf::k_st1;
igMetaField *beNDMWLoadIntf2DataSelIntf::k_st2;
igMetaField *beNDMWLoadIntf2DataSelIntf::k_st3;

beNDMWLoadIntf2DataSelIntf *beNDMWLoadIntf2DataSelIntf::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (beNDMWLoadIntf2DataSelIntf *)_Meta->createInstance(pool);
}

igMetaObject *beNDMWLoadIntf2DataSelIntf::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beNDMWLoadIntf2DataSelIntf::retrieveVTablePointer()
{
    beNDMWLoadIntf2DataSelIntf temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void beNDMWLoadIntf2DataSelIntf::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beNDMWLoadIntf2DataSelIntf::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { bePadManager::arkRegister, beNDMWLoadIntf2ComMdlCtrl::arkRegister, beNDMWLoadIntf2TextOrder::arkRegister, beNDMWLoadCtrl2CommonIntf::arkRegister, beNDMWLoadIntf2MesWin::arkRegister, beNDMWLoadIntf2DegiStateCtrl::arkRegister, 0 };

    NdmwLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        beBaseInfoData::arkRegisterInternal,
        beBaseInfoData::getClassMeta,
        getClassMetaSafe,
        "beNDMWLoadIntf2DataSelIntf",
        sizeof(beNDMWLoadIntf2DataSelIntf),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void beNDMWLoadIntf2DataSelIntf::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igBoolMetaField::_instantiateFromPool, (FieldFactory)igBoolMetaField::_instantiateFromPool, (FieldFactory)igBoolMetaField::_instantiateFromPool, (FieldFactory)igBoolMetaField::_instantiateFromPool, (FieldFactory)igBoolMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igBoolMetaField::_instantiateFromPool, (FieldFactory)igBoolMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool };
    static const char *names[] = { "_mcSelPoint", "_svDataSelPoint", "_padManager", "_comMdlCtrl", "_textOrder", "_commonIntf", "_mesWin", "_statDisp", "_isSaveArea", "_isUpStatWin", "_isDownStatWin", "_isSlotWin", "_isSelCur", "_kind", "_plNo", "_mesKind", "_result", "_isEnd", "_isCancel", "_st0", "_st1", "_st2", "_st3" };
    static igMetaField **enumStorage[] = { &k_mcSelPoint, &k_svDataSelPoint, &k_padManager, &k_comMdlCtrl, &k_textOrder, &k_commonIntf, &k_mesWin, &k_statDisp, &k_isSaveArea, &k_isUpStatWin, &k_isDownStatWin, &k_isSlotWin, &k_isSelCur, &k_kind, &k_plNo, &k_mesKind, &k_result, &k_isEnd, &k_isCancel, &k_st0, &k_st1, &k_st2, &k_st3 };
    static int offsets[] = { 16, 20, 24, 28, 32, 36, 40, 44, 48, 49, 50, 51, 52, 56, 60, 64, 68, 72, 73, 76, 80, 84, 88 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 23);
    {
        igStringMetaField *metaField = (igStringMetaField *)metaObject->getMetaField("_name");
        int metaIndex = metaObject->_metaFields->find(metaField);
        metaField = (igStringMetaField *)metaField->cloneViaMetadata(1);
        metaField->setDefault("DATASELINTF");
        metaField->_externalEnumStorage = &k_name;
        metaObject->validateAndSetMetaField(metaIndex, metaField);
        metaField->release();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 2);
        metaField->_metaObject = bePadManager::getClassTypeLazy();
        metaField->_refCounted = 0;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 3);
        metaField->_metaObject = beNDMWLoadIntf2ComMdlCtrl::getClassTypeLazy();
        metaField->_refCounted = 0;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 4);
        metaField->_metaObject = beNDMWLoadIntf2TextOrder::getClassTypeLazy();
        metaField->_refCounted = 0;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 5);
        metaField->_metaObject = beNDMWLoadCtrl2CommonIntf::getClassTypeLazy();
        metaField->_refCounted = 0;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 6);
        metaField->_metaObject = beNDMWLoadIntf2MesWin::getClassTypeLazy();
        metaField->_refCounted = 0;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 7);
        metaField->_metaObject = beNDMWLoadIntf2DegiStateCtrl::getClassTypeLazy();
        metaField->_refCounted = 0;
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}

