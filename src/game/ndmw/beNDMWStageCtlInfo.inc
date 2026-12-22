namespace Gap {
namespace Bec {

igMetaObject *beNDMWStageCtlInfo::_Meta;
}
}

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
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void beNDMWStageCtlInfo::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beNDMWStageCtlInfo::arkRegisterInternal()
{
    NdmwLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        beBaseInfo::arkRegisterInternal,
        beBaseInfo::getClassMeta,
        getClassMetaSafe,
        "beNDMWStageCtlInfo",
        sizeof(beNDMWStageCtlInfo),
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

igMetaEnum *beNDMWStageCtl::Message_Meta;

igMetaEnum *beNDMWStageCtl::getMessageMetaEnum()
{
    static const char *names[] = { "NEXTSTAGE", "PADINPUT", "ISRESETSTART" };
    static int values[] = { NEXTSTAGE, PADINPUT, ISRESETSTART };

    if (Message_Meta == 0)
        Message_Meta = igMetaEnum::createMetaEnum("Message", names, values, 3);
    return Message_Meta;
}
}
}

