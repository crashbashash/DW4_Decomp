namespace Gap {
namespace Bec {

igMetaObject *beNDMWTitle2CtrlData::_Meta;
igMetaField *beNDMWTitle2CtrlData::k_name;
igMetaField *beNDMWTitle2CtrlData::k_isRun;
igMetaField *beNDMWTitle2CtrlData::k_logoCount;
igMetaField *beNDMWTitle2CtrlData::k_gameMenuCnt;
igMetaField *beNDMWTitle2CtrlData::k_gameMenuNext;
igMetaField *beNDMWTitle2CtrlData::k_st0;
igMetaField *beNDMWTitle2CtrlData::k_st1;
igMetaField *beNDMWTitle2CtrlData::k_st2;
igMetaField *beNDMWTitle2CtrlData::k_st3;
}
}
igMetaEnum *g_beNDMWTitle2CtrlData_messageMetaEnum;

namespace Gap {
namespace Bec {

beNDMWTitle2CtrlData *beNDMWTitle2CtrlData::_instantiateFromPool(igMemoryPoolView *pool)
{
    arkRegister();
    return (beNDMWTitle2CtrlData *)igMetaObject_CreateInstance(_Meta, pool);
}

igMetaObject *beNDMWTitle2CtrlData::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beNDMWTitle2CtrlData::retrieveVTablePointer()
{
    beNDMWTitle2CtrlData temporary;
    return *(void **)(((char *)&temporary) + g_objectSystem->vtableProbeOffset);
}

void beNDMWTitle2CtrlData::arkRegister()
{
    igMetaObject_RunStaticInit(arkRegisterInternal);
}

CallbackArray *beNDMWTitle2CtrlData::arkRegisterInternal()
{
    NdmwLibrary_MarkRegistered();
    return igMetaObject_RegisterClass(
        false,
        &_Meta,
        Gap::Bec::beBaseInfoData::arkRegisterInternal,
        Gap::Bec::beBaseInfoData::getClassMeta,
        (igMetaObjectCallback)getClassMetaSafe,
        "beNDMWTitle2CtrlData",
        sizeof(beNDMWTitle2CtrlData),
        (igMetaObjectGetVTableFunction)retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        0
    );
}

void beNDMWTitle2CtrlData::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)Gap::Core::igBoolMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igIntMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igIntMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igIntMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igIntMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igIntMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igIntMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igIntMetaField::_instantiateFromPool };
    static const char *names[] = { "_isRun", "_logoCount", "_gameMenuCnt", "_gameMenuNext", "_st0", "_st1", "_st2", "_st3" };
    static igMetaField **enumStorage[] = { &k_isRun, &k_logoCount, &k_gameMenuCnt, &k_gameMenuNext, &k_st0, &k_st1, &k_st2, &k_st3 };
    static int offsets[] = { 16, 20, 24, 28, 32, 36, 40, 44 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = igMetaObject_GetFieldCount(metaObject);

    igMetaObject_CreateFields(metaObject, instFuncs, 8);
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

static const char *g_beNDMWTitle2CtrlData_messageNames[] = {
    "RUN",
    "GAMESTART",
};
static int g_beNDMWTitle2CtrlData_messageValues[] = {
    0,
    1,
};

igMetaEnum *beNDMWTitle2CtrlData_GetMessageEnum(void) {
    if (g_beNDMWTitle2CtrlData_messageMetaEnum == 0) {
        g_beNDMWTitle2CtrlData_messageMetaEnum = (igMetaEnum *)Gap::Core::igMetaEnum::createMetaEnum("Message", g_beNDMWTitle2CtrlData_messageNames, g_beNDMWTitle2CtrlData_messageValues, 2);
    }
    return g_beNDMWTitle2CtrlData_messageMetaEnum;
}

