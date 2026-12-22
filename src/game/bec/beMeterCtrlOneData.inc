namespace Gap {
namespace Bec {

igMetaObject *beMeterCtrlOneData::_Meta;
igMetaField *beMeterCtrlOneData::k_node;
igMetaField *beMeterCtrlOneData::k_maxValueF;
igMetaField *beMeterCtrlOneData::k_ratioTimeValueF;
igMetaField *beMeterCtrlOneData::k_addMaxValueF;
igMetaField *beMeterCtrlOneData::k_nowValueF;
igMetaField *beMeterCtrlOneData::k_dspValueF;
igMetaField *beMeterCtrlOneData::k_nonZeroTimeL;
igMetaField *beMeterCtrlOneData::k_nonMaxTimeL;
igMetaField *beMeterCtrlOneData::k_ketaKazu;
igMetaField *beMeterCtrlOneData::k_isChange;
igMetaField *beMeterCtrlOneData::k_isZeroSupp;
igMetaField *beMeterCtrlOneData::k_isNotchMode;
igMetaField *beMeterCtrlOneData::k_hp;
igMetaField *beMeterCtrlOneData::k_mHp;

igMetaObject *beMeterCtrlOneData::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beMeterCtrlOneData::retrieveVTablePointer()
{
    beMeterCtrlOneData temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}
}
}

namespace Gap {
namespace Bec {

void beMeterCtrlOneData::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beMeterCtrlOneData::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { beMeterCtrlNode::arkRegister, beDataObjInt::arkRegister, 0 };

    BecLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igNamedObject::arkRegisterInternal,
        igNamedObject::getClassMeta,
        getClassMetaSafe,
        "beMeterCtrlOneData",
        sizeof(beMeterCtrlOneData),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void beMeterCtrlOneData::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igFloatMetaField::_instantiateFromPool, (FieldFactory)igFloatMetaField::_instantiateFromPool, (FieldFactory)igFloatMetaField::_instantiateFromPool, (FieldFactory)igFloatMetaField::_instantiateFromPool, (FieldFactory)igFloatMetaField::_instantiateFromPool, (FieldFactory)igLongMetaField::_instantiateFromPool, (FieldFactory)igLongMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igBoolMetaField::_instantiateFromPool, (FieldFactory)igBoolMetaField::_instantiateFromPool, (FieldFactory)igBoolMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool };
    static const char *names[] = { "_node", "_maxValueF", "_ratioTimeValueF", "_addMaxValueF", "_nowValueF", "_dspValueF", "_nonZeroTimeL", "_nonMaxTimeL", "_ketaKazu", "_isChange", "_isZeroSupp", "_isNotchMode", "_hp", "_mHp" };
    static igMetaField **enumStorage[] = { &k_node, &k_maxValueF, &k_ratioTimeValueF, &k_addMaxValueF, &k_nowValueF, &k_dspValueF, &k_nonZeroTimeL, &k_nonMaxTimeL, &k_ketaKazu, &k_isChange, &k_isZeroSupp, &k_isNotchMode, &k_hp, &k_mHp };
    static int offsets[] = { 12, 16, 20, 24, 28, 32, 40, 48, 56, 60, 61, 62, 64, 68 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 14);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 0);
        metaField->_metaObject = beMeterCtrlNode::getClassTypeLazy();
    }
    {
        igFloatMetaField *metaField = (igFloatMetaField *)metaObject->getIndexedMetaField(start + 4);
        metaField->setDefault(0.0f);
    }
    {
        igFloatMetaField *metaField = (igFloatMetaField *)metaObject->getIndexedMetaField(start + 5);
        metaField->setDefault(0.0f);
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 12);
        metaField->_metaObject = beDataObjInt::getClassTypeLazy();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 13);
        metaField->_metaObject = beDataObjInt::getClassTypeLazy();
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}

namespace Gap {
namespace Bec {

igMetaEnum *beMeterCtrl::MsgAction_Meta;

igMetaEnum *beMeterCtrl::getMsgActionMetaEnum()
{
    static const char *names[] = { "GETVALUE", "SETVALUE", "ADDVALUE", "GETPERCENT", "SETPERCENT", "ADDPERCENT", "SETMAXVALUE", "SETMODELHP" };
    static int values[] = { GETVALUE, SETVALUE, ADDVALUE, GETPERCENT, SETPERCENT, ADDPERCENT, SETMAXVALUE, SETMODELHP };

    if (MsgAction_Meta == 0)
        MsgAction_Meta = igMetaEnum::createMetaEnum("MsgAction", names, values, 8);
    return MsgAction_Meta;
}
}
}

