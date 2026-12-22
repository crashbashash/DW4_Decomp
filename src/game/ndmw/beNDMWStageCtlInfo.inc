namespace Gap {
namespace Bec {

igMetaObject *beNDMWStageCtlInfo::_Meta;
}
}
igMetaEnum *g_beNDMWStageCtlInfo_messageMetaEnum;

namespace Gap {
namespace Bec {

igMetaObject *beNDMWStageCtlInfo::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beNDMWStageCtlInfo::retrieveVTablePointer()
{
    beNDMWStageCtlInfo temporary;
    return *(void **)(((char *)&temporary) + g_objectSystem->vtableProbeOffset);
}

void beNDMWStageCtlInfo::arkRegister()
{
    igMetaObject_RunStaticInit(arkRegisterInternal);
}

CallbackArray *beNDMWStageCtlInfo::arkRegisterInternal()
{
    NdmwLibrary_MarkRegistered();
    return igMetaObject_RegisterClass(
        false,
        &_Meta,
        Gap::Bec::beBaseInfo::arkRegisterInternal,
        Gap::Bec::beBaseInfo::getClassMeta,
        (igMetaObjectCallback)getClassMetaSafe,
        "beNDMWStageCtlInfo",
        sizeof(beNDMWStageCtlInfo),
        (igMetaObjectGetVTableFunction)retrieveVTablePointer,
        0,
        0,
        0
    );
}
}
}

static const char *g_beNDMWStageCtlInfo_messageNames[] = {
    "NEXTSTAGE",
    "PADINPUT",
    "ISRESETSTART",
};
static int g_beNDMWStageCtlInfo_messageValues[] = {
    0,
    1,
    2,
};

igMetaEnum *beNDMWStageCtlInfo_GetMessageEnum(void) {
    if (g_beNDMWStageCtlInfo_messageMetaEnum == 0) {
        g_beNDMWStageCtlInfo_messageMetaEnum = (igMetaEnum *)Gap::Core::igMetaEnum::createMetaEnum("Message", g_beNDMWStageCtlInfo_messageNames, g_beNDMWStageCtlInfo_messageValues, 3);
    }
    return g_beNDMWStageCtlInfo_messageMetaEnum;
}

