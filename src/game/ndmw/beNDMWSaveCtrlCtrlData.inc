namespace Gap {
namespace Bec {

igMetaObject *beNDMWSaveCtrlCtrlData::_Meta;
igMetaField *beNDMWSaveCtrlCtrlData::k_name;
igMetaField *beNDMWSaveCtrlCtrlData::k_order;
igMetaField *beNDMWSaveCtrlCtrlData::k_tgPlayer;
igMetaField *beNDMWSaveCtrlCtrlData::k_isSelect;
igMetaField *beNDMWSaveCtrlCtrlData::k_st0;
igMetaField *beNDMWSaveCtrlCtrlData::k_st1;
igMetaField *beNDMWSaveCtrlCtrlData::k_st2;
igMetaField *beNDMWSaveCtrlCtrlData::k_st3;
}
}
igMetaEnum *g_beNDMWSaveCtrlCtrlData_messageMetaEnum;

namespace Gap {
namespace Bec {

beNDMWSaveCtrlCtrlData *beNDMWSaveCtrlCtrlData::_instantiateFromPool(igMemoryPoolView *pool)
{
    arkRegister();
    return (beNDMWSaveCtrlCtrlData *)igMetaObject_CreateInstance(_Meta, pool);
}

igMetaObject *beNDMWSaveCtrlCtrlData::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beNDMWSaveCtrlCtrlData::retrieveVTablePointer()
{
    beNDMWSaveCtrlCtrlData temporary;
    return *(void **)(((char *)&temporary) + g_objectSystem->vtableProbeOffset);
}

void beNDMWSaveCtrlCtrlData::arkRegister()
{
    igMetaObject_RunStaticInit(arkRegisterInternal);
}

CallbackArray *beNDMWSaveCtrlCtrlData::arkRegisterInternal()
{
    NdmwLibrary_MarkRegistered();
    return igMetaObject_RegisterClass(
        false,
        &_Meta,
        Gap::Bec::beBaseInfoData::arkRegisterInternal,
        Gap::Bec::beBaseInfoData::getClassMeta,
        (igMetaObjectCallback)getClassMetaSafe,
        "beNDMWSaveCtrlCtrlData",
        sizeof(beNDMWSaveCtrlCtrlData),
        (igMetaObjectGetVTableFunction)retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        0
    );
}

void beNDMWSaveCtrlCtrlData::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)Gap::Core::igIntMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igIntMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igBoolMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igIntMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igIntMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igIntMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igIntMetaField::_instantiateFromPool };
    static const char *names[] = { "_order", "_tgPlayer", "_isSelect", "_st0", "_st1", "_st2", "_st3" };
    static igMetaField **enumStorage[] = { &k_order, &k_tgPlayer, &k_isSelect, &k_st0, &k_st1, &k_st2, &k_st3 };
    static int offsets[] = { 16, 20, 24, 28, 32, 36, 40 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = igMetaObject_GetFieldCount(metaObject);

    igMetaObject_CreateFields(metaObject, instFuncs, 7);
    {
        igStringMetaField *metaField = (igStringMetaField *)igMetaObject_FindFieldByName(metaObject, "_name");
        int metaIndex = ((__internalNonRefCountedObjectList *)metaObject->_metaFields)->find(metaField);
        metaField = (igStringMetaField *)((igObjectDispatchView *)metaField)->CloneViaMetadata(1);
        metaField->setDefault("CTRL");
        metaField->_externalEnumStorage = (int)&k_name;
        igMetaObject_FinalizeAndReplaceField(metaObject, metaIndex, (::igMetaField *)metaField);
        metaField->release();
    }
    igMetaObject_NameFields(metaObject, names, enumStorage, offsets, start);
}
}
}

static const char *g_beNDMWSaveCtrlCtrlData_messageNames[] = {
    "GENERATE",
    "GENERATE_PS",
    "CLOSE_WIN",
    "GETCOMMON",
};
static int g_beNDMWSaveCtrlCtrlData_messageValues[] = {
    0,
    1,
    2,
    3,
};

igMetaEnum *SaveCtrlMessage_GetMetaEnum(void) {
    if (g_beNDMWSaveCtrlCtrlData_messageMetaEnum == 0) {
        g_beNDMWSaveCtrlCtrlData_messageMetaEnum = (igMetaEnum *)Gap::Core::igMetaEnum::createMetaEnum("Message", g_beNDMWSaveCtrlCtrlData_messageNames, g_beNDMWSaveCtrlCtrlData_messageValues, 4);
    }
    return g_beNDMWSaveCtrlCtrlData_messageMetaEnum;
}

