namespace Gap {
namespace Insight {

igMetaObject *igMessenger::_Meta;
igMetaField *igMessenger::k_dispatcher;

igMetaObject *igMessenger::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *igMessenger::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igMessenger::retrieveVTablePointer()
{
    igMessenger temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igMessenger::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igMessenger::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igMessageDispatcher::arkRegister, 0 };

    InsightLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igObject::arkRegisterInternal,
        igObject::getClassMeta,
        getClassMetaSafe,
        "igMessenger",
        sizeof(igMessenger),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void igMessenger::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igObjectRefMetaField::_instantiateFromPool };
    static const char *names[] = { "_dispatcher" };
    static igMetaField **enumStorage[] = { &k_dispatcher };
    static int offsets[] = { 8 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 1);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 0);
        metaField->_metaObject = igMessageDispatcher::getClassTypeLazy();
        metaField->_construct = 1;
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}
