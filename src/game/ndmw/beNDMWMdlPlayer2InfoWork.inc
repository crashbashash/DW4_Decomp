namespace Gap {
namespace Bec {

igMetaObject *beNDMWMdlPlayer2InfoWork::_Meta;
igMetaField *beNDMWMdlPlayer2InfoWork::k_isPowerOn;
igMetaField *beNDMWMdlPlayer2InfoWork::k_timerCount;
igMetaField *beNDMWMdlPlayer2InfoWork::k_bit;
igMetaField *beNDMWMdlPlayer2InfoWork::k_exp;
}
}

namespace Gap {
namespace Bec {

beNDMWMdlPlayer2InfoWork *beNDMWMdlPlayer2InfoWork::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (beNDMWMdlPlayer2InfoWork *)_Meta->createInstance(pool);
}

igMetaObject *beNDMWMdlPlayer2InfoWork::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beNDMWMdlPlayer2InfoWork::retrieveVTablePointer()
{
    beNDMWMdlPlayer2InfoWork temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void beNDMWMdlPlayer2InfoWork::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beNDMWMdlPlayer2InfoWork::arkRegisterInternal()
{
    NdmwLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        beModelCtrlInfoWork::arkRegisterInternal,
        beModelCtrlInfoWork::getClassMeta,
        getClassMetaSafe,
        "beNDMWMdlPlayer2InfoWork",
        sizeof(beNDMWMdlPlayer2InfoWork),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        0
    );
}
}
}

namespace Gap {
namespace Bec {

void beNDMWMdlPlayer2InfoWork::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igBoolMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool };
    static const char *names[] = { "_isPowerOn", "_timerCount", "_bit", "_exp" };
    static igMetaField **enumStorage[] = { &k_isPowerOn, &k_timerCount, &k_bit, &k_exp };
    static int offsets[] = { 236, 240, 244, 248 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 4);
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}

namespace Gap {
namespace Bec {

igMetaEnum *beNDMWMdlPlayer::PanelCloseSeqList_Meta;

igMetaEnum *beNDMWMdlPlayer::getPanelCloseSeqListMetaEnum()
{
    static const char *names[] = { "SQ_SDMG", "SQ_MDMG", "SQ_LDMG", "SQ_DDMG", "SQ_DEAD", "SQ_SLEP", "SQ_STUN" };
    static int values[] = { SQ_SDMG, SQ_MDMG, SQ_LDMG, SQ_DDMG, SQ_DEAD, SQ_SLEP, SQ_STUN };

    if (PanelCloseSeqList_Meta == 0)
        PanelCloseSeqList_Meta = igMetaEnum::createMetaEnum("PanelCloseSeqList", names, values, 7);
    return PanelCloseSeqList_Meta;
}
}
}

