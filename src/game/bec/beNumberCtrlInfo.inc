namespace Gap {
namespace Bec {

igMetaObject *beNumberCtrlInfo::_Meta;

igMetaObject *beNumberCtrlInfo::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beNumberCtrlInfo::retrieveVTablePointer()
{
    beNumberCtrlInfo temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void beNumberCtrlInfo::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beNumberCtrlInfo::arkRegisterInternal()
{
    BecLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        beBaseInfo::arkRegisterInternal,
        beBaseInfo::getClassMeta,
        getClassMetaSafe,
        "beNumberCtrlInfo",
        sizeof(beNumberCtrlInfo),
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

igMetaEnum *beNumberCtrl::Message_Meta;

igMetaEnum *beNumberCtrl::getMessageMetaEnum()
{
    static const char *names[] = { "GETVALUE", "SETVALUE", "SETVALUEDIRECT", "ADDVALUE" };
    static int values[] = { GETVALUE, SETVALUE, SETVALUEDIRECT, ADDVALUE };

    if (Message_Meta == 0)
        Message_Meta = igMetaEnum::createMetaEnum("Message", names, values, 4);
    return Message_Meta;
}
}
}

