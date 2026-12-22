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
    return *(void **)(((char *)&temporary) + g_objectSystem->vtableProbeOffset);
}
}
}

namespace Gap {
namespace Bec {

void beMeterCtrlOneData::arkRegister()
{
    igMetaObject_RunStaticInit(arkRegisterInternal);
}

CallbackArray *beMeterCtrlOneData::arkRegisterInternal()
{
    static igMetaObjectCallback regFunctions[] = { Gap::Bec::beMeterCtrlNode::arkRegister, Gap::Bec::beDataObjInt::arkRegister, 0 };

    BecLibrary_MarkRegistered();
    return igMetaObject_RegisterClass(
        false,
        &_Meta,
        Gap::Core::igNamedObject::arkRegisterInternal,
        Gap::Core::igNamedObject::getClassMeta,
        (igMetaObjectCallback)getClassMetaSafe,
        "beMeterCtrlOneData",
        sizeof(beMeterCtrlOneData),
        (igMetaObjectGetVTableFunction)retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void beMeterCtrlOneData::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igFloatMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igFloatMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igFloatMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igFloatMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igFloatMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igLongMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igLongMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igIntMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igBoolMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igBoolMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igBoolMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool };
    static const char *names[] = { "_node", "_maxValueF", "_ratioTimeValueF", "_addMaxValueF", "_nowValueF", "_dspValueF", "_nonZeroTimeL", "_nonMaxTimeL", "_ketaKazu", "_isChange", "_isZeroSupp", "_isNotchMode", "_hp", "_mHp" };
    static igMetaField **enumStorage[] = { &k_node, &k_maxValueF, &k_ratioTimeValueF, &k_addMaxValueF, &k_nowValueF, &k_dspValueF, &k_nonZeroTimeL, &k_nonMaxTimeL, &k_ketaKazu, &k_isChange, &k_isZeroSupp, &k_isNotchMode, &k_hp, &k_mHp };
    static int offsets[] = { 12, 16, 20, 24, 28, 32, 40, 48, 56, 60, 61, 62, 64, 68 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = igMetaObject_GetFieldCount(metaObject);

    igMetaObject_CreateFields(metaObject, instFuncs, 14);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 0);
        metaField->_metaObject = (int)Gap::Bec::beMeterCtrlNode::getClassTypeLazy();
    }
    {
        igFloatMetaField *metaField = (igFloatMetaField *)igMetaObject_GetFieldAt(metaObject, start + 4);
        metaField->setDefault(0.0f);
    }
    {
        igFloatMetaField *metaField = (igFloatMetaField *)igMetaObject_GetFieldAt(metaObject, start + 5);
        metaField->setDefault(0.0f);
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 12);
        metaField->_metaObject = (int)Gap::Bec::beDataObjInt::getClassTypeLazy();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 13);
        metaField->_metaObject = (int)Gap::Bec::beDataObjInt::getClassTypeLazy();
    }
    igMetaObject_NameFields(metaObject, names, enumStorage, offsets, start);
}
}
}

igMetaEnum *g_beMeterCtrlOneData_msgActionMetaEnum;
static const char *g_beMeterCtrlOneData_msgActionNames[] = {
    "GETVALUE", "SETVALUE", "ADDVALUE", "GETPERCENT",
    "SETPERCENT", "ADDPERCENT", "SETMAXVALUE", "SETMODELHP",
};
static int g_beMeterCtrlOneData_msgActionValues[] = {
    0, 1, 2, 3, 4, 5, 6, 7,
};

igMetaEnum *beMeterCtrl_GetMsgActionEnum(void) {
    if (g_beMeterCtrlOneData_msgActionMetaEnum == 0) {
        g_beMeterCtrlOneData_msgActionMetaEnum = (igMetaEnum *)Gap::Core::igMetaEnum::createMetaEnum("MsgAction", g_beMeterCtrlOneData_msgActionNames, g_beMeterCtrlOneData_msgActionValues, 8);
    }
    return g_beMeterCtrlOneData_msgActionMetaEnum;
}

