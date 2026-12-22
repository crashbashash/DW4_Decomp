namespace Gap {
namespace Bec {

igMetaObject *beSwitchCtrl::_Meta;

beSwitchCtrl *beSwitchCtrl::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (beSwitchCtrl *)_Meta->createInstance(pool);
}

igMetaObject *beSwitchCtrl::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *beSwitchCtrl::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beSwitchCtrl::retrieveVTablePointer()
{
    beSwitchCtrl temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void beSwitchCtrl::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beSwitchCtrl::arkRegisterInternal()
{
    BecLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        beBaseInfoManager::arkRegisterInternal,
        beBaseInfoManager::getClassMeta,
        getClassMetaSafe,
        "beSwitchCtrl",
        sizeof(beSwitchCtrl),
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

igMetaEnum *beStaticInfoCtl::Message_Meta;

igMetaEnum *beStaticInfoCtl::getMessageMetaEnum()
{
    static const char *names[] = { "GETINFOLIST" };
    static int values[] = { GETINFOLIST };

    if (Message_Meta == 0)
        Message_Meta = igMetaEnum::createMetaEnum("Message", names, values, 1);
    return Message_Meta;
}
}
}

