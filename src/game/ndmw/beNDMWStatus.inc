namespace Gap {
namespace Bec {

igMetaEnum *beNDMWStatus::Message_Meta;

igMetaEnum *beNDMWStatus::getMessageMetaEnum()
{
    static const char *names[] = { "GENERATE", "REMOVE", "UPDATE", "GETSHOPDATA", "ONPREVIEW", "OFPREVIEW", "ISRUN" };
    static int values[] = { GENERATE, REMOVE, UPDATE, GETSHOPDATA, ONPREVIEW, OFPREVIEW, ISRUN };

    if (Message_Meta == 0)
        Message_Meta = igMetaEnum::createMetaEnum("Message", names, values, 7);
    return Message_Meta;
}

igMetaObject *beNDMWStatus::_Meta;
igMetaField *beNDMWStatus::k_windowPro;
igMetaField *beNDMWStatus::k_whoGenerate;
igMetaField *beNDMWStatus::k_subWndNo;

beNDMWStatus *beNDMWStatus::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (beNDMWStatus *)_Meta->createInstance(pool);
}

igMetaObject *beNDMWStatus::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *beNDMWStatus::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beNDMWStatus::retrieveVTablePointer()
{
    beNDMWStatus temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void beNDMWStatus::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beNDMWStatus::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { beNDMWWindow::arkRegister, 0 };

    _libNdmw_Init();
    return igArkRegister(
        false,
        &_Meta,
        beBaseInfoManager::arkRegisterInternal,
        beBaseInfoManager::getClassMeta,
        getClassMetaSafe,
        "beNDMWStatus",
        sizeof(beNDMWStatus),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void beNDMWStatus::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool };
    static const char *names[] = { "_windowPro", "_whoGenerate", "_subWndNo" };
    static igMetaField **enumStorage[] = { &k_windowPro, &k_whoGenerate, &k_subWndNo };
    static int offsets[] = { 32, 36, 40 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 3);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 0);
        metaField->_metaObject = beNDMWWindow::getClassTypeLazy();
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}

