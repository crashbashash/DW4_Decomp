namespace Gap {
namespace Bec {

igMetaObject *beSoundData::_Meta;
igMetaField *beSoundData::k_type;
igMetaField *beSoundData::k_fnameIdx;
igMetaField *beSoundData::k_memoryIdx;
igMetaField *beSoundData::k_channel;
igMetaField *beSoundData::k_volume;
igMetaField *beSoundData::k_priority;

igMetaObject *beSoundData::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beSoundData::retrieveVTablePointer()
{
    beSoundData temporary;
    return *(void **)(((char *)&temporary) + g_objectSystem->vtableProbeOffset);
}
}
}

namespace Gap {
namespace Bec {

void beSoundData::arkRegister()
{
    igMetaObject_RunStaticInit(arkRegisterInternal);
}

CallbackArray *beSoundData::arkRegisterInternal()
{
    BecLibrary_MarkRegistered();
    return igMetaObject_RegisterClass(
        false,
        &_Meta,
        Gap::Bec::beBaseInfoData::arkRegisterInternal,
        Gap::Bec::beBaseInfoData::getClassMeta,
        (igMetaObjectCallback)getClassMetaSafe,
        "beSoundData",
        sizeof(beSoundData),
        (igMetaObjectGetVTableFunction)retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        0
    );
}

void beSoundData::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)Gap::Core::igShortMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igShortMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igIntMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igShortMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igShortMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igShortMetaField::_instantiateFromPool };
    static const char *names[] = { "_type", "_fnameIdx", "_memoryIdx", "_channel", "_volume", "_priority" };
    static igMetaField **enumStorage[] = { &k_type, &k_fnameIdx, &k_memoryIdx, &k_channel, &k_volume, &k_priority };
    static int offsets[] = { 16, 18, 20, 24, 26, 28 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = igMetaObject_GetFieldCount(metaObject);

    igMetaObject_CreateFields(metaObject, instFuncs, 6);
    {
        igShortMetaField *metaField = (igShortMetaField *)igMetaObject_GetFieldAt(metaObject, start + 0);
        metaField->setDefault(-1);
    }
    {
        igShortMetaField *metaField = (igShortMetaField *)igMetaObject_GetFieldAt(metaObject, start + 1);
        metaField->setDefault(-1);
    }
    {
        igIntMetaField *metaField = (igIntMetaField *)igMetaObject_GetFieldAt(metaObject, start + 2);
        metaField->setDefault(-1);
    }
    {
        igShortMetaField *metaField = (igShortMetaField *)igMetaObject_GetFieldAt(metaObject, start + 3);
        metaField->setDefault(1);
    }
    igMetaObject_NameFields(metaObject, names, enumStorage, offsets, start);
}
}
}

igMetaEnum *g_beSoundData_messageMetaEnum;
static const char *g_beSoundData_messageNames[] = {
    "MODENONE", "STOP", "PLAY", "PLAYatPAUSE",
    "PAUSEOFF", "VOLUMECTL", "BGMSTOP", "ENVSTOP",
    "SESTOP", "GETWORDLIST", "VOLUMECTL2", "FXCTL",
    "ISREADY", "ISBGMREADY", "ISENVREADY", "ISALLREADY",
    "GETCURRENTBGM", "SNDFVOLUME", "OFFREEZE", "ONFREEZE",
    "MAKEBINLIST", "ISDONETRANS", "FREESFPDATA",
};
static int g_beSoundData_messageValues[] = {
    0, 1, 2, 3, 4, 5, 6, 7,
    8, 9, 0xa, 0xb, 0xc, 0xd, 0xe, 0xf,
    0x10, 0x11, 0x12, 0x13, 0x14, 0x15, 0x16,
};

igMetaEnum *beSound_GetMessageEnum(void) {
    if (g_beSoundData_messageMetaEnum == 0) {
        g_beSoundData_messageMetaEnum = (igMetaEnum *)Gap::Core::igMetaEnum::createMetaEnum("Message", g_beSoundData_messageNames, g_beSoundData_messageValues, 0x17);
    }
    return g_beSoundData_messageMetaEnum;
}

