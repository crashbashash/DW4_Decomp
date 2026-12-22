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

beNDMWLoadIntf2Diffselect *beNDMWLoadIntf2Diffselect::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (beNDMWLoadIntf2Diffselect *)_Meta->createInstance(pool);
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
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void beNDMWLoadIntf2Diffselect::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beNDMWLoadIntf2Diffselect::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { bePadManager::arkRegister, beNDMWLoadIntf2ComMdlCtrl::arkRegister, beNDMWLoadIntf2TextOrder::arkRegister, beNDMWLoadCtrl2CommonIntf::arkRegister, beNDMWLoadIntf2MesWin::arkRegister, 0 };

    NdmwLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        beBaseInfoData::arkRegisterInternal,
        beBaseInfoData::getClassMeta,
        getClassMetaSafe,
        "beNDMWLoadIntf2Diffselect",
        sizeof(beNDMWLoadIntf2Diffselect),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void beNDMWLoadIntf2Diffselect::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igBoolMetaField::_instantiateFromPool, (FieldFactory)igBoolMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool };
    static const char *names[] = { "_selectPoint", "_maxSel", "_plNo", "_result", "_kind", "_isEnd", "_isCancel", "_padManager", "_comMdlCtrl", "_textOrder", "_commonIntf", "_mesWin", "_st0", "_st1", "_st2", "_st3" };
    static igMetaField **enumStorage[] = { &k_selectPoint, &k_maxSel, &k_plNo, &k_result, &k_kind, &k_isEnd, &k_isCancel, &k_padManager, &k_comMdlCtrl, &k_textOrder, &k_commonIntf, &k_mesWin, &k_st0, &k_st1, &k_st2, &k_st3 };
    static int offsets[] = { 16, 20, 24, 28, 32, 36, 37, 40, 44, 48, 52, 56, 60, 64, 68, 72 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 16);
    {
        igStringMetaField *metaField = (igStringMetaField *)metaObject->getMetaField("_name");
        int metaIndex = metaObject->_metaFields->find(metaField);
        metaField = (igStringMetaField *)metaField->cloneViaMetadata(1);
        metaField->setDefault("DIFFSELECT");
        metaField->_externalEnumStorage = &k_name;
        metaObject->validateAndSetMetaField(metaIndex, metaField);
        metaField->release();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 7);
        metaField->_metaObject = bePadManager::getClassTypeLazy();
        metaField->_refCounted = 0;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 8);
        metaField->_metaObject = beNDMWLoadIntf2ComMdlCtrl::getClassTypeLazy();
        metaField->_refCounted = 0;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 9);
        metaField->_metaObject = beNDMWLoadIntf2TextOrder::getClassTypeLazy();
        metaField->_refCounted = 0;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 10);
        metaField->_metaObject = beNDMWLoadCtrl2CommonIntf::getClassTypeLazy();
        metaField->_refCounted = 0;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 11);
        metaField->_metaObject = beNDMWLoadIntf2MesWin::getClassTypeLazy();
        metaField->_refCounted = 0;
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}

