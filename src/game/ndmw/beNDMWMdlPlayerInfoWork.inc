namespace Gap {
namespace Bec {

igMetaObject *beNDMWMdlPlayerInfoWork::_Meta;
igMetaField *beNDMWMdlPlayerInfoWork::k_turnAtkTimer;
igMetaField *beNDMWMdlPlayerInfoWork::k_bodyAtkSt0;
igMetaField *beNDMWMdlPlayerInfoWork::k_bodyAtkPad;
igMetaField *beNDMWMdlPlayerInfoWork::k_bodyAtkTimer;
igMetaField *beNDMWMdlPlayerInfoWork::k_isPanel;
igMetaField *beNDMWMdlPlayerInfoWork::k_isMainLobby;
igMetaField *beNDMWMdlPlayerInfoWork::k_wCheckSt;
igMetaField *beNDMWMdlPlayerInfoWork::k_wCheckMode;
}
}
igMetaEnum *g_beNDMWMdlPlayerInfoWork_damageSeqMetaEnum;
igMetaEnum *g_beNDMWMdlPlayerInfoWork_statusNameMetaEnum;
igMetaEnum *g_beNDMWMdlPlayerInfoWork_msgActionMetaEnum;

namespace Gap {
namespace Bec {

beNDMWMdlPlayerInfoWork *beNDMWMdlPlayerInfoWork::_instantiateFromPool(igMemoryPoolView *pool)
{
    arkRegister();
    return (beNDMWMdlPlayerInfoWork *)igMetaObject_CreateInstance(_Meta, pool);
}

igMetaObject *beNDMWMdlPlayerInfoWork::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject_Create(Memory_GetAllocatorBySelector(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *beNDMWMdlPlayerInfoWork::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beNDMWMdlPlayerInfoWork::retrieveVTablePointer()
{
    beNDMWMdlPlayerInfoWork temporary;
    return *(void **)(((char *)&temporary) + g_objectSystem->vtableProbeOffset);
}
}
}

namespace Gap {
namespace Bec {

void beNDMWMdlPlayerInfoWork::arkRegister()
{
    igMetaObject_RunStaticInit(arkRegisterInternal);
}

CallbackArray *beNDMWMdlPlayerInfoWork::arkRegisterInternal()
{
    static igMetaObjectCallback regFunctions[] = { Gap::Core::igIntList::arkRegister, 0 };

    NdmwLibrary_MarkRegistered();
    return igMetaObject_RegisterClass(
        false,
        &_Meta,
        Gap::Bec::beNDMWMdlPEBaseInfoWork::arkRegisterInternal,
        Gap::Bec::beNDMWMdlPEBaseInfoWork::getClassMeta,
        (igMetaObjectCallback)getClassMetaSafe,
        "beNDMWMdlPlayerInfoWork",
        sizeof(beNDMWMdlPlayerInfoWork),
        (igMetaObjectGetVTableFunction)retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}
}
}

namespace Gap {
namespace Bec {

void beNDMWMdlPlayerInfoWork::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igIntMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igIntMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igFloatMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igBoolMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igBoolMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igIntMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igIntMetaField::_instantiateFromPool };
    static const char *names[] = { "_turnAtkTimer", "_bodyAtkSt0", "_bodyAtkPad", "_bodyAtkTimer", "_isPanel", "_isMainLobby", "_wCheckSt", "_wCheckMode" };
    static igMetaField **enumStorage[] = { &k_turnAtkTimer, &k_bodyAtkSt0, &k_bodyAtkPad, &k_bodyAtkTimer, &k_isPanel, &k_isMainLobby, &k_wCheckSt, &k_wCheckMode };
    static int offsets[] = { 276, 280, 284, 288, 292, 293, 296, 300 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = igMetaObject_GetFieldCount(metaObject);

    igMetaObject_CreateFields(metaObject, instFuncs, 8);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 0);
        metaField->_metaObject = (int)Gap::Core::igIntList::getClassTypeLazy();
    }
    igMetaObject_NameFields(metaObject, names, enumStorage, offsets, start);
}
}
}

static const char *g_beNDMWMdlPlayerInfoWork_damageSeqNames[] = {
    "SQ_SDMG",
    "SQ_MDMG",
    "SQ_LDMG",
    "SQ_DDMG",
    "SQ_DEAD",
    "SQ_SDMGC",
    "SQ_SDMGF",
    "SQ_SDMGI",
    "SQ_SDMGT",
    "SQ_SDMGD",
};
static int g_beNDMWMdlPlayerInfoWork_damageSeqValues[] = {
    0,
    1,
    2,
    3,
    4,
    5,
    6,
    7,
    8,
    9,
};

igMetaEnum *DamageSeq_GetMetaEnum(void) {
    if (g_beNDMWMdlPlayerInfoWork_damageSeqMetaEnum == 0) {
        g_beNDMWMdlPlayerInfoWork_damageSeqMetaEnum = (igMetaEnum *)Gap::Core::igMetaEnum::createMetaEnum("DamageSeq", g_beNDMWMdlPlayerInfoWork_damageSeqNames, g_beNDMWMdlPlayerInfoWork_damageSeqValues, 10);
    }
    return g_beNDMWMdlPlayerInfoWork_damageSeqMetaEnum;
}

static const char *g_beNDMWMdlPlayerInfoWork_statusNameNames[] = {
    "POISON",
    "ATTACKDOWN",
    "POWERDOWN",
    "BIND",
    "REFRACT",
    "SPEEDUP",
    "POWERUP",
    "METAL",
    "SLEEP",
    "STUN",
    "RARE",
};
static int g_beNDMWMdlPlayerInfoWork_statusNameValues[] = {
    0,
    1,
    2,
    3,
    4,
    5,
    6,
    7,
    8,
    9,
    0xa,
};

igMetaEnum *StatusName_GetMetaEnum(void) {
    if (g_beNDMWMdlPlayerInfoWork_statusNameMetaEnum == 0) {
        g_beNDMWMdlPlayerInfoWork_statusNameMetaEnum = (igMetaEnum *)Gap::Core::igMetaEnum::createMetaEnum("StatusName", g_beNDMWMdlPlayerInfoWork_statusNameNames, g_beNDMWMdlPlayerInfoWork_statusNameValues, 11);
    }
    return g_beNDMWMdlPlayerInfoWork_statusNameMetaEnum;
}

static const char *g_beNDMWMdlPlayerInfoWork_msgActionNames[] = {
    "SETPOISON",
    "SETSLEEP",
    "SETSTUN",
    "SETBIND",
    "SETATTACKDOWN",
    "SETPOWERDOWN",
    "SETRAREICON",
    "SETSPEEDUP",
    "SETPOWERUP",
    "SETREFRACT",
    "SETMETAL",
    "CLEARMETAL",
    "CHECKSTATUS",
    "CLEARSTATUS",
    "ALLCLEARSTATUS",
    "GETPEBASEWORK",
};
static int g_beNDMWMdlPlayerInfoWork_msgActionValues[] = {
    0,
    1,
    2,
    3,
    4,
    5,
    6,
    7,
    8,
    9,
    0xa,
    0xb,
    0xc,
    0xd,
    0xe,
    0xf,
};

igMetaEnum *MsgAction_GetMetaEnum(void) {
    if (g_beNDMWMdlPlayerInfoWork_msgActionMetaEnum == 0) {
        g_beNDMWMdlPlayerInfoWork_msgActionMetaEnum = (igMetaEnum *)Gap::Core::igMetaEnum::createMetaEnum("MsgAction", g_beNDMWMdlPlayerInfoWork_msgActionNames, g_beNDMWMdlPlayerInfoWork_msgActionValues, 16);
    }
    return g_beNDMWMdlPlayerInfoWork_msgActionMetaEnum;
}

