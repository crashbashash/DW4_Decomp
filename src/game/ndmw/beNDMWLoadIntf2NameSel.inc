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

beNDMWLoadIntf2NameSel *beNDMWLoadIntf2NameSel::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (beNDMWLoadIntf2NameSel *)_Meta->createInstance(pool);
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
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void beNDMWLoadIntf2NameSel::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beNDMWLoadIntf2NameSel::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { beMessenger::arkRegister, bePadManager::arkRegister, beNDMWLoadIntf2ComMdlCtrl::arkRegister, beNDMWLoadIntf2TextOrder::arkRegister, 0 };

    NdmwLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        beBaseInfoData::arkRegisterInternal,
        beBaseInfoData::getClassMeta,
        getClassMetaSafe,
        "beNDMWLoadIntf2NameSel",
        sizeof(beNDMWLoadIntf2NameSel),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void beNDMWLoadIntf2NameSel::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igBoolMetaField::_instantiateFromPool, (FieldFactory)igBoolMetaField::_instantiateFromPool, (FieldFactory)igBoolMetaField::_instantiateFromPool, (FieldFactory)igBoolMetaField::_instantiateFromPool, (FieldFactory)igBoolMetaField::_instantiateFromPool, (FieldFactory)igBoolMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool };
    static const char *names[] = { "_messenger", "_padManager", "_comMdlCtrl", "_textOrder", "_ramNo", "_selDataNo", "_langID", "_tateMax", "_tateMin", "_tatePoint", "_yokoPoint", "_yokoCurPos", "_oldPadData", "_nameMojiMax", "_nameCurPos", "_isEnd", "_isMakeName", "_isQuestion", "_isAnswer", "_isNameOK", "_isSideCur", "_st0", "_st1", "_st2", "_st3" };
    static igMetaField **enumStorage[] = { &k_messenger, &k_padManager, &k_comMdlCtrl, &k_textOrder, &k_ramNo, &k_selDataNo, &k_langID, &k_tateMax, &k_tateMin, &k_tatePoint, &k_yokoPoint, &k_yokoCurPos, &k_oldPadData, &k_nameMojiMax, &k_nameCurPos, &k_isEnd, &k_isMakeName, &k_isQuestion, &k_isAnswer, &k_isNameOK, &k_isSideCur, &k_st0, &k_st1, &k_st2, &k_st3 };
    static int offsets[] = { 16, 20, 24, 28, 32, 36, 40, 44, 48, 52, 56, 60, 64, 68, 72, 76, 77, 78, 79, 80, 81, 84, 88, 92, 96 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 25);
    {
        igStringMetaField *metaField = (igStringMetaField *)metaObject->getMetaField("_name");
        int metaIndex = metaObject->_metaFields->find(metaField);
        metaField = (igStringMetaField *)metaField->cloneViaMetadata(1);
        metaField->setDefault("NAMESEL");
        metaField->_externalEnumStorage = &k_name;
        metaObject->validateAndSetMetaField(metaIndex, metaField);
        metaField->release();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 0);
        metaField->_metaObject = beMessenger::getClassTypeLazy();
        metaField->_refCounted = 0;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 1);
        metaField->_metaObject = bePadManager::getClassTypeLazy();
        metaField->_refCounted = 0;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 2);
        metaField->_metaObject = beNDMWLoadIntf2ComMdlCtrl::getClassTypeLazy();
        metaField->_refCounted = 0;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 3);
        metaField->_metaObject = beNDMWLoadIntf2TextOrder::getClassTypeLazy();
        metaField->_refCounted = 0;
    }
    {
        igIntMetaField *metaField = (igIntMetaField *)metaObject->getIndexedMetaField(start + 14);
        metaField->setDefault(-1);
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}

