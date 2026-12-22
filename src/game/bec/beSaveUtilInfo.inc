namespace Gap {
namespace Bec {

igMetaObject *beSaveUtilInfo::_Meta;

igMetaObject *beSaveUtilInfo::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beSaveUtilInfo::retrieveVTablePointer()
{
    beSaveUtilInfo temporary;
    return *(void **)(((char *)&temporary) + g_objectSystem->vtableProbeOffset);
}

void beSaveUtilInfo::arkRegister()
{
    igMetaObject_RunStaticInit(arkRegisterInternal);
}

CallbackArray *beSaveUtilInfo::arkRegisterInternal()
{
    BecLibrary_MarkRegistered();
    return igMetaObject_RegisterClass(
        false,
        &_Meta,
        Gap::Bec::beBaseInfo::arkRegisterInternal,
        Gap::Bec::beBaseInfo::getClassMeta,
        (igMetaObjectCallback)getClassMetaSafe,
        "beSaveUtilInfo",
        sizeof(beSaveUtilInfo),
        (igMetaObjectGetVTableFunction)retrieveVTablePointer,
        0,
        0,
        0
    );
}
}
}

igMetaEnum *g_beSaveUtil_messageMetaEnum;
static const char *g_beSaveUtil_messageNames[] = {
    "GENERATE", "REMOVE", "REQUEST_FILEMAKE", "REQUEST_FILEFIND",
    "REQUEST_FORMAT", "REQUEST_USE_CHECK", "REQUEST_READ_MEDIA", "REQUEST_WRITE_MEDIA",
    "REQUEST_GETFREESIZE", "GETDELIVER", "REPORT", "ISBUSY",
    "GETRESULT", "ISRDY", "CHECKMEM", "GETOPERATE",
    "ISUSESAVEPOINT", "XBOX_HD_CAPACHK",
};
static int g_beSaveUtil_messageValues[] = {
    0, 1, 2, 3, 4, 5, 6, 7,
    8, 9, 0xa, 0xb, 0xc, 0xd, 0xe, 0xf,
    0x10, 0x11,
};

igMetaEnum *beSaveUtil_GetMessageEnum(void) {
    if (g_beSaveUtil_messageMetaEnum == 0) {
        g_beSaveUtil_messageMetaEnum = (igMetaEnum *)Gap::Core::igMetaEnum::createMetaEnum("Message", g_beSaveUtil_messageNames, g_beSaveUtil_messageValues, 0x12);
    }
    return g_beSaveUtil_messageMetaEnum;
}

