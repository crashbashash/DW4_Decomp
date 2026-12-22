namespace Gap {
namespace Bec {

igMetaObject *beNDMWLoadIntf2DegiState::_Meta;
igMetaField *beNDMWLoadIntf2DegiState::k_comMdlCtrl;
igMetaField *beNDMWLoadIntf2DegiState::k_textOrder;
igMetaField *beNDMWLoadIntf2DegiState::k_commonIntf;
igMetaField *beNDMWLoadIntf2DegiState::k_messenger;
igMetaField *beNDMWLoadIntf2DegiState::k_plNo;
igMetaField *beNDMWLoadIntf2DegiState::k_dispPos;
igMetaField *beNDMWLoadIntf2DegiState::k_isEnd;
igMetaField *beNDMWLoadIntf2DegiState::k_isAnmEnd;
igMetaField *beNDMWLoadIntf2DegiState::k_closeKind;
igMetaField *beNDMWLoadIntf2DegiState::k_kind;
igMetaField *beNDMWLoadIntf2DegiState::k_dataNo;
igMetaField *beNDMWLoadIntf2DegiState::k_isUseData;
igMetaField *beNDMWLoadIntf2DegiState::k_st0;
igMetaField *beNDMWLoadIntf2DegiState::k_st1;
igMetaField *beNDMWLoadIntf2DegiState::k_st2;
igMetaField *beNDMWLoadIntf2DegiState::k_st3;

beNDMWLoadIntf2DegiState *beNDMWLoadIntf2DegiState::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (beNDMWLoadIntf2DegiState *)_Meta->createInstance(pool);
}

igMetaObject *beNDMWLoadIntf2DegiState::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beNDMWLoadIntf2DegiState::retrieveVTablePointer()
{
    beNDMWLoadIntf2DegiState temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void beNDMWLoadIntf2DegiState::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beNDMWLoadIntf2DegiState::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { beNDMWLoadIntf2ComMdlCtrl::arkRegister, beNDMWLoadIntf2TextOrder::arkRegister, beNDMWLoadCtrl2CommonIntf::arkRegister, beMessenger::arkRegister, 0 };

    NdmwLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igObject::arkRegisterInternal,
        igObject::getClassMeta,
        getClassMetaSafe,
        "beNDMWLoadIntf2DegiState",
        sizeof(beNDMWLoadIntf2DegiState),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void beNDMWLoadIntf2DegiState::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igBoolMetaField::_instantiateFromPool, (FieldFactory)igBoolMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igBoolMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool };
    static const char *names[] = { "_comMdlCtrl", "_textOrder", "_commonIntf", "_messenger", "_plNo", "_dispPos", "_isEnd", "_isAnmEnd", "_closeKind", "_kind", "_dataNo", "_isUseData", "_st0", "_st1", "_st2", "_st3" };
    static igMetaField **enumStorage[] = { &k_comMdlCtrl, &k_textOrder, &k_commonIntf, &k_messenger, &k_plNo, &k_dispPos, &k_isEnd, &k_isAnmEnd, &k_closeKind, &k_kind, &k_dataNo, &k_isUseData, &k_st0, &k_st1, &k_st2, &k_st3 };
    static int offsets[] = { 12, 16, 20, 8, 24, 28, 32, 33, 36, 40, 44, 48, 52, 56, 60, 64 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 16);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 0);
        metaField->_metaObject = beNDMWLoadIntf2ComMdlCtrl::getClassTypeLazy();
        metaField->_refCounted = 0;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 1);
        metaField->_metaObject = beNDMWLoadIntf2TextOrder::getClassTypeLazy();
        metaField->_refCounted = 0;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 2);
        metaField->_metaObject = beNDMWLoadCtrl2CommonIntf::getClassTypeLazy();
        metaField->_refCounted = 0;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 3);
        metaField->_metaObject = beMessenger::getClassTypeLazy();
        metaField->_refCounted = 0;
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}

