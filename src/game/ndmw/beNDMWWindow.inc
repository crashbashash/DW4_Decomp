namespace Gap {
namespace Bec {

igMetaObject *beNDMWWindow::_Meta;
igMetaField *beNDMWWindow::k_insight;
igMetaField *beNDMWWindow::k_messenger;
igMetaField *beNDMWWindow::k_padManager;
igMetaField *beNDMWWindow::k_playerNo;
igMetaField *beNDMWWindow::k_isRun;
igMetaField *beNDMWWindow::k_st0;
igMetaField *beNDMWWindow::k_st1;
igMetaField *beNDMWWindow::k_st2;
igMetaField *beNDMWWindow::k_st3;
igMetaField *beNDMWWindow::k_entCode;
igMetaField *beNDMWWindow::k_retCode;
igMetaField *beNDMWWindow::k_subWindow;
igMetaField *beNDMWWindow::k_mother;
igMetaField *beNDMWWindow::k_textCloseTypeList;
igMetaField *beNDMWWindow::k_textCloseNameList;
igMetaField *beNDMWWindow::k_modelCloseInfoNameList;
igMetaField *beNDMWWindow::k_modelCloseRamNoList;
igMetaField *beNDMWWindow::k_modelCloseSeqNameList;

igMetaObject *beNDMWWindow::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *beNDMWWindow::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void beNDMWWindow::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beNDMWWindow::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igInsightCore::arkRegister, beMessenger::arkRegister, bePadManager::arkRegister, beNDMWWindowList::arkRegister, igStringRefList::arkRegister, igIntList::arkRegister, 0 };

    NdmwLibrary_MarkRegistered();
    return igArkRegister(
        true,
        &_Meta,
        igObject::arkRegisterInternal,
        igObject::getClassMeta,
        getClassMetaSafe,
        "beNDMWWindow",
        sizeof(beNDMWWindow),
        0,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void beNDMWWindow::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igBoolMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool };
    static const char *names[] = { "_insight", "_messenger", "_padManager", "_playerNo", "_isRun", "_st0", "_st1", "_st2", "_st3", "_entCode", "_retCode", "_subWindow", "_mother", "_textCloseTypeList", "_textCloseNameList", "_modelCloseInfoNameList", "_modelCloseRamNoList", "_modelCloseSeqNameList" };
    static igMetaField **enumStorage[] = { &k_insight, &k_messenger, &k_padManager, &k_playerNo, &k_isRun, &k_st0, &k_st1, &k_st2, &k_st3, &k_entCode, &k_retCode, &k_subWindow, &k_mother, &k_textCloseTypeList, &k_textCloseNameList, &k_modelCloseInfoNameList, &k_modelCloseRamNoList, &k_modelCloseSeqNameList };
    static int offsets[] = { 8, 12, 16, 20, 24, 28, 32, 36, 40, 44, 48, 52, 56, 60, 64, 68, 72, 76 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 18);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 0);
        metaField->_metaObject = igInsightCore::getClassTypeLazy();
        metaField->_refCounted = 0;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 1);
        metaField->_metaObject = beMessenger::getClassTypeLazy();
        metaField->_refCounted = 0;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 2);
        metaField->_metaObject = bePadManager::getClassTypeLazy();
        metaField->_refCounted = 0;
    }
    {
        igBoolMetaField *metaField = (igBoolMetaField *)metaObject->getIndexedMetaField(start + 4);
        metaField->setDefault(1);
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 11);
        metaField->_metaObject = beNDMWWindowList::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 12);
        metaField->_metaObject = getClassTypeLazy();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 13);
        metaField->_metaObject = igStringRefList::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 14);
        metaField->_metaObject = igStringRefList::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 15);
        metaField->_metaObject = igStringRefList::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 16);
        metaField->_metaObject = igIntList::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 17);
        metaField->_metaObject = igStringRefList::getClassTypeLazy();
        metaField->_construct = 1;
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}

