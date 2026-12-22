namespace Gap {
namespace Bec {

igMetaObject *beWaterPlainInfo::_Meta;

igMetaObject *beWaterPlainInfo::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beWaterPlainInfo::retrieveVTablePointer()
{
    beWaterPlainInfo temporary;
    return *(void **)(((char *)&temporary) + g_objectSystem->vtableProbeOffset);
}

void beWaterPlainInfo::arkRegister()
{
    igMetaObject_RunStaticInit(arkRegisterInternal);
}

CallbackArray *beWaterPlainInfo::arkRegisterInternal()
{
    BecLibrary_MarkRegistered();
    return igMetaObject_RegisterClass(
        false,
        &_Meta,
        Gap::Bec::beBaseInfo::arkRegisterInternal,
        Gap::Bec::beBaseInfo::getClassMeta,
        (igMetaObjectCallback)getClassMetaSafe,
        "beWaterPlainInfo",
        sizeof(beWaterPlainInfo),
        (igMetaObjectGetVTableFunction)retrieveVTablePointer,
        0,
        0,
        0
    );
}
}
}

igMetaEnum *g_beWaterPlainInfo_messageMetaEnum;
static const char *g_beWaterPlainInfo_messageNames[] = {
    "MAKEWAVE",
};
static int g_beWaterPlainInfo_messageValues[] = {
    0,
};

igMetaEnum *beWaterPlain_GetMessageEnum(void) {
    if (g_beWaterPlainInfo_messageMetaEnum == 0) {
        g_beWaterPlainInfo_messageMetaEnum = (igMetaEnum *)Gap::Core::igMetaEnum::createMetaEnum("Message", g_beWaterPlainInfo_messageNames, g_beWaterPlainInfo_messageValues, 1);
    }
    return g_beWaterPlainInfo_messageMetaEnum;
}

