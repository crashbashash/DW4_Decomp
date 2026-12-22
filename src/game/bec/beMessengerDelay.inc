namespace Gap {
namespace Bec {

igMetaObject *beMessengerDelay::_Meta;
igMetaField *beMessengerDelay::k_isUse;
igMetaField *beMessengerDelay::k_sendTime;
igMetaField *beMessengerDelay::k_groupName;
igMetaField *beMessengerDelay::k_infoName;
igMetaField *beMessengerDelay::k_ramNo;
igMetaField *beMessengerDelay::k_message;
igMetaField *beMessengerDelay::k_argData;

beMessengerDelay *beMessengerDelay::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (beMessengerDelay *)_Meta->createInstance(pool);
}

igMetaObject *beMessengerDelay::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beMessengerDelay::retrieveVTablePointer()
{
    beMessengerDelay temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void beMessengerDelay::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beMessengerDelay::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { beMessengerArgData::arkRegister, 0 };

    BecLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igObject::arkRegisterInternal,
        igObject::getClassMeta,
        getClassMetaSafe,
        "beMessengerDelay",
        sizeof(beMessengerDelay),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void beMessengerDelay::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igBoolMetaField::_instantiateFromPool, (FieldFactory)igLongMetaField::_instantiateFromPool, (FieldFactory)igStringMetaField::_instantiateFromPool, (FieldFactory)igStringMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igStringMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool };
    static const char *names[] = { "_isUse", "_sendTime", "_groupName", "_infoName", "_ramNo", "_message", "_argData" };
    static igMetaField **enumStorage[] = { &k_isUse, &k_sendTime, &k_groupName, &k_infoName, &k_ramNo, &k_message, &k_argData };
    static int offsets[] = { 8, 16, 24, 28, 32, 36, 40 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 7);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 6);
        metaField->_metaObject = beMessengerArgData::getClassTypeLazy();
        metaField->_construct = 1;
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}

