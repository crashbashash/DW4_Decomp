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
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void beHitLandDelivInfo::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beHitLandDelivInfo::arkRegisterInternal()
{
    BecLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        beBaseInfo::arkRegisterInternal,
        beBaseInfo::getClassMeta,
        getClassMetaSafe,
        "beHitLandDelivInfo",
        sizeof(beHitLandDelivInfo),
        retrieveVTablePointer,
        0,
        0,
        0
    );
}
}
}

namespace Gap {
namespace Bec {

igMetaEnum *beHitLandDeliv::Message_Meta;

igMetaEnum *beHitLandDeliv::getMessageMetaEnum()
{
    static const char *names[] = { "HITWALL", "HITWALLFULL", "HITFLOORCHECK", "HITFLOORADJUST", "HITFLOOR" };
    static int values[] = { HITWALL, HITWALLFULL, HITFLOORCHECK, HITFLOORADJUST, HITFLOOR };

    if (Message_Meta == 0)
        Message_Meta = igMetaEnum::createMetaEnum("Message", names, values, 5);
    return Message_Meta;
}
}
}

