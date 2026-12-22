namespace Gap {
namespace Bec {

igMetaObject *beNDMWLogoCtrlData::_Meta;
igMetaField *beNDMWLogoCtrlData::k_name;
igMetaField *beNDMWLogoCtrlData::k_st0;
igMetaField *beNDMWLogoCtrlData::k_st1;
igMetaField *beNDMWLogoCtrlData::k_st2;
igMetaField *beNDMWLogoCtrlData::k_st3;
}
}
igMetaEnum *g_beNDMWLogoCtrlData_messageMetaEnum;

namespace Gap {
namespace Bec {

beNDMWLogoCtrlData *beNDMWLogoCtrlData::_instantiateFromPool(igMemoryPoolView *pool)
{
    arkRegister();
    return (beNDMWLogoCtrlData *)igMetaObject_CreateInstance(_Meta, pool);
}

igMetaObject *beNDMWLogoCtrlData::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beNDMWLogoCtrlData::retrieveVTablePointer()
{
    beNDMWLogoCtrlData temporary;
    return *(void **)(((char *)&temporary) + g_objectSystem->vtableProbeOffset);
}

void beNDMWLogoCtrlData::arkRegister()
{
    igMetaObject_RunStaticInit(arkRegisterInternal);
}

CallbackArray *beNDMWLogoCtrlData::arkRegisterInternal()
{
    NdmwLibrary_MarkRegistered();
    return igMetaObject_RegisterClass(
        false,
        &_Meta,
        Gap::Bec::beBaseInfoData::arkRegisterInternal,
        Gap::Bec::beBaseInfoData::getClassMeta,
        (igMetaObjectCallback)getClassMetaSafe,
        "beNDMWLogoCtrlData",
        sizeof(beNDMWLogoCtrlData),
        (igMetaObjectGetVTableFunction)retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        0
    );
}

void beNDMWLogoCtrlData::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)Gap::Core::igIntMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igIntMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igIntMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igIntMetaField::_instantiateFromPool };
    static const char *names[] = { "_st0", "_st1", "_st2", "_st3" };
    static igMetaField **enumStorage[] = { &k_st0, &k_st1, &k_st2, &k_st3 };
    static int offsets[] = { 16, 20, 24, 28 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = igMetaObject_GetFieldCount(metaObject);

    igMetaObject_CreateFields(metaObject, instFuncs, 4);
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

static const char *g_beNDMWLogoCtrlData_messageNames[] = {
    "RUN",
};
static int g_beNDMWLogoCtrlData_messageValues[] = {
    0,
};

igMetaEnum *beNDMWLogoCtrlData_GetMessageEnum(void) {
    if (g_beNDMWLogoCtrlData_messageMetaEnum == 0) {
        g_beNDMWLogoCtrlData_messageMetaEnum = (igMetaEnum *)Gap::Core::igMetaEnum::createMetaEnum("Message", g_beNDMWLogoCtrlData_messageNames, g_beNDMWLogoCtrlData_messageValues, 1);
    }
    return g_beNDMWLogoCtrlData_messageMetaEnum;
}

