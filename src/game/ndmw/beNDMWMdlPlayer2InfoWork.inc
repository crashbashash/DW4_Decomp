namespace Gap {
namespace Bec {

igMetaObject *beNDMWMdlPlayer2InfoWork::_Meta;
igMetaField *beNDMWMdlPlayer2InfoWork::k_isPowerOn;
igMetaField *beNDMWMdlPlayer2InfoWork::k_timerCount;
igMetaField *beNDMWMdlPlayer2InfoWork::k_bit;
igMetaField *beNDMWMdlPlayer2InfoWork::k_exp;
}
}
igMetaEnum *g_beNDMWMdlPlayer2InfoWork_panelCloseSeqListMetaEnum;

namespace Gap {
namespace Bec {

beNDMWMdlPlayer2InfoWork *beNDMWMdlPlayer2InfoWork::_instantiateFromPool(igMemoryPoolView *pool)
{
    arkRegister();
    return (beNDMWMdlPlayer2InfoWork *)igMetaObject_CreateInstance(_Meta, pool);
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
    return *(void **)(((char *)&temporary) + g_objectSystem->vtableProbeOffset);
}

void beNDMWMdlPlayer2InfoWork::arkRegister()
{
    igMetaObject_RunStaticInit(arkRegisterInternal);
}

CallbackArray *beNDMWMdlPlayer2InfoWork::arkRegisterInternal()
{
    NdmwLibrary_MarkRegistered();
    return igMetaObject_RegisterClass(
        false,
        &_Meta,
        Gap::Bec::beModelCtrlInfoWork::arkRegisterInternal,
        Gap::Bec::beModelCtrlInfoWork::getClassMeta,
        (igMetaObjectCallback)getClassMetaSafe,
        "beNDMWMdlPlayer2InfoWork",
        sizeof(beNDMWMdlPlayer2InfoWork),
        (igMetaObjectGetVTableFunction)retrieveVTablePointer,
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
    static FieldFactory instFuncs[] = { (FieldFactory)Gap::Core::igBoolMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igIntMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igIntMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igIntMetaField::_instantiateFromPool };
    static const char *names[] = { "_isPowerOn", "_timerCount", "_bit", "_exp" };
    static igMetaField **enumStorage[] = { &k_isPowerOn, &k_timerCount, &k_bit, &k_exp };
    static int offsets[] = { 236, 240, 244, 248 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = igMetaObject_GetFieldCount(metaObject);

    igMetaObject_CreateFields(metaObject, instFuncs, 4);
    igMetaObject_NameFields(metaObject, names, enumStorage, offsets, start);
}
}
}

static const char *g_beNDMWMdlPlayer2InfoWork_panelCloseSeqListNames[] = {
    "SQ_SDMG",
    "SQ_MDMG",
    "SQ_LDMG",
    "SQ_DDMG",
    "SQ_DEAD",
    "SQ_SLEP",
    "SQ_STUN",
};
static int g_beNDMWMdlPlayer2InfoWork_panelCloseSeqListValues[] = {
    0,
    1,
    2,
    3,
    4,
    5,
    6,
};

igMetaEnum *PanelCloseSeqList_GetMetaEnum(void) {
    if (g_beNDMWMdlPlayer2InfoWork_panelCloseSeqListMetaEnum == 0) {
        g_beNDMWMdlPlayer2InfoWork_panelCloseSeqListMetaEnum = (igMetaEnum *)Gap::Core::igMetaEnum::createMetaEnum("PanelCloseSeqList", g_beNDMWMdlPlayer2InfoWork_panelCloseSeqListNames, g_beNDMWMdlPlayer2InfoWork_panelCloseSeqListValues, 7);
    }
    return g_beNDMWMdlPlayer2InfoWork_panelCloseSeqListMetaEnum;
}

