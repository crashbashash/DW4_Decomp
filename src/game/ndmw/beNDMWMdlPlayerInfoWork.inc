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

namespace Gap {
namespace Bec {

beNDMWMdlPlayerInfoWork *beNDMWMdlPlayerInfoWork::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (beNDMWMdlPlayerInfoWork *)_Meta->createInstance(pool);
}

igMetaObject *beNDMWMdlPlayerInfoWork::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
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
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}
}
}

namespace Gap {
namespace Bec {

void beNDMWMdlPlayerInfoWork::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beNDMWMdlPlayerInfoWork::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igIntList::arkRegister, 0 };

    NdmwLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        beNDMWMdlPEBaseInfoWork::arkRegisterInternal,
        beNDMWMdlPEBaseInfoWork::getClassMeta,
        getClassMetaSafe,
        "beNDMWMdlPlayerInfoWork",
        sizeof(beNDMWMdlPlayerInfoWork),
        retrieveVTablePointer,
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
    static FieldFactory instFuncs[] = { (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igFloatMetaField::_instantiateFromPool, (FieldFactory)igBoolMetaField::_instantiateFromPool, (FieldFactory)igBoolMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool };
    static const char *names[] = { "_turnAtkTimer", "_bodyAtkSt0", "_bodyAtkPad", "_bodyAtkTimer", "_isPanel", "_isMainLobby", "_wCheckSt", "_wCheckMode" };
    static igMetaField **enumStorage[] = { &k_turnAtkTimer, &k_bodyAtkSt0, &k_bodyAtkPad, &k_bodyAtkTimer, &k_isPanel, &k_isMainLobby, &k_wCheckSt, &k_wCheckMode };
    static int offsets[] = { 276, 280, 284, 288, 292, 293, 296, 300 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 8);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 0);
        metaField->_metaObject = igIntList::getClassTypeLazy();
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}

namespace Gap {
namespace Bec {

igMetaEnum *beNDMWMdlPEBase::DamageSeq_Meta;

igMetaEnum *beNDMWMdlPEBase::getDamageSeqMetaEnum()
{
    static const char *names[] = { "SQ_SDMG", "SQ_MDMG", "SQ_LDMG", "SQ_DDMG", "SQ_DEAD", "SQ_SDMGC", "SQ_SDMGF", "SQ_SDMGI", "SQ_SDMGT", "SQ_SDMGD" };
    static int values[] = { SQ_SDMG, SQ_MDMG, SQ_LDMG, SQ_DDMG, SQ_DEAD, SQ_SDMGC, SQ_SDMGF, SQ_SDMGI, SQ_SDMGT, SQ_SDMGD };

    if (DamageSeq_Meta == 0)
        DamageSeq_Meta = igMetaEnum::createMetaEnum("DamageSeq", names, values, 10);
    return DamageSeq_Meta;
}
}
}

namespace Gap {
namespace Bec {

igMetaEnum *beNDMWMdlPEBase::StatusName_Meta;

igMetaEnum *beNDMWMdlPEBase::getStatusNameMetaEnum()
{
    static const char *names[] = { "POISON", "ATTACKDOWN", "POWERDOWN", "BIND", "REFRACT", "SPEEDUP", "POWERUP", "METAL", "SLEEP", "STUN", "RARE" };
    static int values[] = { POISON, ATTACKDOWN, POWERDOWN, BIND, REFRACT, SPEEDUP, POWERUP, METAL, SLEEP, STUN, RARE };

    if (StatusName_Meta == 0)
        StatusName_Meta = igMetaEnum::createMetaEnum("StatusName", names, values, 11);
    return StatusName_Meta;
}
}
}

namespace Gap {
namespace Bec {

igMetaEnum *beNDMWMdlPEBase::MsgAction_Meta;

igMetaEnum *beNDMWMdlPEBase::getMsgActionMetaEnum()
{
    static const char *names[] = { "SETPOISON", "SETSLEEP", "SETSTUN", "SETBIND", "SETATTACKDOWN", "SETPOWERDOWN", "SETRAREICON", "SETSPEEDUP", "SETPOWERUP", "SETREFRACT", "SETMETAL", "CLEARMETAL", "CHECKSTATUS", "CLEARSTATUS", "ALLCLEARSTATUS", "GETPEBASEWORK" };
    static int values[] = { SETPOISON, SETSLEEP, SETSTUN, SETBIND, SETATTACKDOWN, SETPOWERDOWN, SETRAREICON, SETSPEEDUP, SETPOWERUP, SETREFRACT, SETMETAL, CLEARMETAL, CHECKSTATUS, CLEARSTATUS, ALLCLEARSTATUS, GETPEBASEWORK };

    if (MsgAction_Meta == 0)
        MsgAction_Meta = igMetaEnum::createMetaEnum("MsgAction", names, values, 16);
    return MsgAction_Meta;
}
}
}

