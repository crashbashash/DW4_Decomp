namespace Gap {
namespace Bec {

igMetaEnum *beWaterPlain::Message_Meta;

igMetaEnum *beWaterPlain::getMessageMetaEnum()
{
    static const char *names[] = { "MAKEWAVE" };
    static int values[] = { MAKEWAVE };

    if (Message_Meta == 0)
        Message_Meta = igMetaEnum::createMetaEnum("Message", names, values, 1);
    return Message_Meta;
}

igMetaObject *beWaterPlain::_Meta;

beWaterPlain *beWaterPlain::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (beWaterPlain *)_Meta->createInstance(pool);
}

igMetaObject *beWaterPlain::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *beWaterPlain::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beWaterPlain::retrieveVTablePointer()
{
    beWaterPlain temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void beWaterPlain::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beWaterPlain::arkRegisterInternal()
{
    BecLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        beBaseInfoManager::arkRegisterInternal,
        beBaseInfoManager::getClassMeta,
        getClassMetaSafe,
        "beWaterPlain",
        sizeof(beWaterPlain),
        retrieveVTablePointer,
        0,
        0,
        0
    );
}
}
}

