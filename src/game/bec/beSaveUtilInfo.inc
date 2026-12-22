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
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void beSaveUtilInfo::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beSaveUtilInfo::arkRegisterInternal()
{
    BecLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        beBaseInfo::arkRegisterInternal,
        beBaseInfo::getClassMeta,
        getClassMetaSafe,
        "beSaveUtilInfo",
        sizeof(beSaveUtilInfo),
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

igMetaEnum *beSaveUtil::Message_Meta;

igMetaEnum *beSaveUtil::getMessageMetaEnum()
{
    static const char *names[] = { "GENERATE", "REMOVE", "REQUEST_FILEMAKE", "REQUEST_FILEFIND", "REQUEST_FORMAT", "REQUEST_USE_CHECK", "REQUEST_READ_MEDIA", "REQUEST_WRITE_MEDIA", "REQUEST_GETFREESIZE", "GETDELIVER", "REPORT", "ISBUSY", "GETRESULT", "ISRDY", "CHECKMEM", "GETOPERATE", "ISUSESAVEPOINT", "XBOX_HD_CAPACHK" };
    static int values[] = { GENERATE, REMOVE, REQUEST_FILEMAKE, REQUEST_FILEFIND, REQUEST_FORMAT, REQUEST_USE_CHECK, REQUEST_READ_MEDIA, REQUEST_WRITE_MEDIA, REQUEST_GETFREESIZE, GETDELIVER, REPORT, ISBUSY, GETRESULT, ISRDY, CHECKMEM, GETOPERATE, ISUSESAVEPOINT, XBOX_HD_CAPACHK };

    if (Message_Meta == 0)
        Message_Meta = igMetaEnum::createMetaEnum("Message", names, values, 18);
    return Message_Meta;
}
}
}

