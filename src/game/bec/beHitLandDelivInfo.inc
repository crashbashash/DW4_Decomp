namespace Gap {
namespace Bec {

igMetaObject *beHitLandDelivInfo::_Meta;

igMetaObject *beHitLandDelivInfo::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beHitLandDelivInfo::retrieveVTablePointer()
{
    beHitLandDelivInfo temporary;
    return *(void **)(((char *)&temporary) + g_objectSystem->vtableProbeOffset);
}

void beHitLandDelivInfo::arkRegister()
{
    igMetaObject_RunStaticInit(arkRegisterInternal);
}

CallbackArray *beHitLandDelivInfo::arkRegisterInternal()
{
    BecLibrary_MarkRegistered();
    return igMetaObject_RegisterClass(
        false,
        &_Meta,
        Gap::Bec::beBaseInfo::arkRegisterInternal,
        Gap::Bec::beBaseInfo::getClassMeta,
        (igMetaObjectCallback)getClassMetaSafe,
        "beHitLandDelivInfo",
        sizeof(beHitLandDelivInfo),
        (igMetaObjectGetVTableFunction)retrieveVTablePointer,
        0,
        0,
        0
    );
}
}
}

igMetaEnum *g_beHitLandDelivInfo_messageMetaEnum;
static const char *g_beHitLandDelivInfo_messageNames[] = {
    "HITWALL", "HITWALLFULL", "HITFLOORCHECK", "HITFLOORADJUST",
    "HITFLOOR",
};
static int g_beHitLandDelivInfo_messageValues[] = {
    0, 1, 2, 3, 4,
};

igMetaEnum *beHitLandDelivInfo_GetMessageEnum(void) {
    if (g_beHitLandDelivInfo_messageMetaEnum == 0) {
        g_beHitLandDelivInfo_messageMetaEnum = (igMetaEnum *)Gap::Core::igMetaEnum::createMetaEnum("Message", g_beHitLandDelivInfo_messageNames, g_beHitLandDelivInfo_messageValues, 5);
    }
    return g_beHitLandDelivInfo_messageMetaEnum;
}

