namespace Gap {
namespace Bec {

igMetaObject *beNDMWLoadCtrl2CtrlData::_Meta;
igMetaField *beNDMWLoadCtrl2CtrlData::k_name;
igMetaField *beNDMWLoadCtrl2CtrlData::k_isTitle;
igMetaField *beNDMWLoadCtrl2CtrlData::k_st0;
igMetaField *beNDMWLoadCtrl2CtrlData::k_st1;
igMetaField *beNDMWLoadCtrl2CtrlData::k_st2;
igMetaField *beNDMWLoadCtrl2CtrlData::k_st3;
}
}
igMetaEnum *g_beNDMWLoadCtrl2CtrlData_messageMetaEnum;

namespace Gap {
namespace Bec {

beNDMWLoadCtrl2CtrlData *beNDMWLoadCtrl2CtrlData::_instantiateFromPool(igMemoryPoolView *pool)
{
    arkRegister();
    return (beNDMWLoadCtrl2CtrlData *)igMetaObject_CreateInstance(_Meta, pool);
}

igMetaObject *beNDMWLoadCtrl2CtrlData::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beNDMWLoadCtrl2CtrlData::retrieveVTablePointer()
{
    beNDMWLoadCtrl2CtrlData temporary;
    return *(void **)(((char *)&temporary) + g_objectSystem->vtableProbeOffset);
}

void beNDMWLoadCtrl2CtrlData::arkRegister()
{
    igMetaObject_RunStaticInit(arkRegisterInternal);
}

CallbackArray *beNDMWLoadCtrl2CtrlData::arkRegisterInternal()
{
    NdmwLibrary_MarkRegistered();
    return igMetaObject_RegisterClass(
        false,
        &_Meta,
        Gap::Bec::beBaseInfoData::arkRegisterInternal,
        Gap::Bec::beBaseInfoData::getClassMeta,
        (igMetaObjectCallback)getClassMetaSafe,
        "beNDMWLoadCtrl2CtrlData",
        sizeof(beNDMWLoadCtrl2CtrlData),
        (igMetaObjectGetVTableFunction)retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        0
    );
}

void beNDMWLoadCtrl2CtrlData::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)Gap::Core::igBoolMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igIntMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igIntMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igIntMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igIntMetaField::_instantiateFromPool };
    static const char *names[] = { "_isTitle", "_st0", "_st1", "_st2", "_st3" };
    static igMetaField **enumStorage[] = { &k_isTitle, &k_st0, &k_st1, &k_st2, &k_st3 };
    static int offsets[] = { 16, 20, 24, 28, 32 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = igMetaObject_GetFieldCount(metaObject);

    igMetaObject_CreateFields(metaObject, instFuncs, 5);
    {
        igStringMetaField *metaField = (igStringMetaField *)igMetaObject_FindFieldByName(metaObject, "_name");
        int metaIndex = ((__internalNonRefCountedObjectList *)metaObject->_metaFields)->find(metaField);
        metaField = (igStringMetaField *)((igObjectDispatchView *)metaField)->CloneViaMetadata(1);
        metaField->setDefault("CTRL");
        metaField->_externalEnumStorage = (int)&k_name;
        igMetaObject_FinalizeAndReplaceField(metaObject, metaIndex, (::igMetaField *)metaField);
        metaField->release();
    }
    {
        igBoolMetaField *metaField = (igBoolMetaField *)igMetaObject_GetFieldAt(metaObject, start + 0);
        metaField->setDefault(1);
    }
    igMetaObject_NameFields(metaObject, names, enumStorage, offsets, start);
}
}
}

static const char *g_beNDMWLoadCtrl2CtrlData_messageNames[] = {
    "GENERATE",
    "GENERATE_TITLE",
    "CLOSE_WIN",
    "GETCOMMON",
};
static int g_beNDMWLoadCtrl2CtrlData_messageValues[] = {
    0,
    1,
    2,
    3,
};

igMetaEnum *LoadCtrl2Message_GetMetaEnum(void) {
    if (g_beNDMWLoadCtrl2CtrlData_messageMetaEnum == 0) {
        g_beNDMWLoadCtrl2CtrlData_messageMetaEnum = (igMetaEnum *)Gap::Core::igMetaEnum::createMetaEnum("Message", g_beNDMWLoadCtrl2CtrlData_messageNames, g_beNDMWLoadCtrl2CtrlData_messageValues, 4);
    }
    return g_beNDMWLoadCtrl2CtrlData_messageMetaEnum;
}

