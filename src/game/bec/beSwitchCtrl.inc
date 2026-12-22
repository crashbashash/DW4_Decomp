namespace Gap {
namespace Bec {

igMetaObject *beSwitchCtrl::_Meta;

beSwitchCtrl *beSwitchCtrl::_instantiateFromPool(igMemoryPoolView *pool)
{
    arkRegister();
    return (beSwitchCtrl *)igMetaObject_CreateInstance(_Meta, pool);
}

igMetaObject *beSwitchCtrl::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject_Create(Memory_GetAllocatorBySelector(kIGMemoryPoolHandleMetaData));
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
    return *(void **)(((char *)&temporary) + g_objectSystem->vtableProbeOffset);
}

void beSwitchCtrl::arkRegister()
{
    igMetaObject_RunStaticInit(arkRegisterInternal);
}

CallbackArray *beSwitchCtrl::arkRegisterInternal()
{
    BecLibrary_MarkRegistered();
    return igMetaObject_RegisterClass(
        false,
        &_Meta,
        Gap::Bec::beBaseInfoManager::arkRegisterInternal,
        Gap::Bec::beBaseInfoManager::getClassMeta,
        (igMetaObjectCallback)getClassMetaSafe,
        "beSwitchCtrl",
        sizeof(beSwitchCtrl),
        (igMetaObjectGetVTableFunction)retrieveVTablePointer,
        0,
        0,
        0
    );
}
}
}

igMetaEnum *g_beStaticInfoCtl_messageMetaEnum;
static const char *g_beStaticInfoCtl_messageNames[] = {
    "GETINFOLIST",
};
static int g_beStaticInfoCtl_messageValues[] = {
    0,
};

igMetaEnum *beStaticInfoCtl_GetMessageEnum(void) {
    if (g_beStaticInfoCtl_messageMetaEnum == 0) {
        g_beStaticInfoCtl_messageMetaEnum = (igMetaEnum *)Gap::Core::igMetaEnum::createMetaEnum("Message", g_beStaticInfoCtl_messageNames, g_beStaticInfoCtl_messageValues, 1);
    }
    return g_beStaticInfoCtl_messageMetaEnum;
}

