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
    return *(void **)(((char *)&temporary) + g_objectSystem->vtableProbeOffset);
}

void beNumberCtrlInfo::arkRegister()
{
    igMetaObject_RunStaticInit(arkRegisterInternal);
}

CallbackArray *beNumberCtrlInfo::arkRegisterInternal()
{
    BecLibrary_MarkRegistered();
    return igMetaObject_RegisterClass(
        false,
        &_Meta,
        Gap::Bec::beBaseInfo::arkRegisterInternal,
        Gap::Bec::beBaseInfo::getClassMeta,
        (igMetaObjectCallback)getClassMetaSafe,
        "beNumberCtrlInfo",
        sizeof(beNumberCtrlInfo),
        (igMetaObjectGetVTableFunction)retrieveVTablePointer,
        0,
        0,
        0
    );
}
}
}

igMetaEnum *g_beNumberCtrlInfo_messageMetaEnum;
static const char *g_beNumberCtrlInfo_messageNames[] = {
    "GETVALUE", "SETVALUE", "SETVALUEDIRECT", "ADDVALUE",
};
static int g_beNumberCtrlInfo_messageValues[] = {
    0, 1, 2, 3,
};

igMetaEnum *beNumberCtrl_GetMessageEnum(void) {
    if (g_beNumberCtrlInfo_messageMetaEnum == 0) {
        g_beNumberCtrlInfo_messageMetaEnum = (igMetaEnum *)Gap::Core::igMetaEnum::createMetaEnum("Message", g_beNumberCtrlInfo_messageNames, g_beNumberCtrlInfo_messageValues, 4);
    }
    return g_beNumberCtrlInfo_messageMetaEnum;
}

