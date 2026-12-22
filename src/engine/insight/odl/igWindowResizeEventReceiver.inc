namespace Gap {
namespace Insight {

igMetaObject *igWindowResizeEventReceiver::_Meta;
igMetaField *igWindowResizeEventReceiver::k_insightCore;

igMetaObject *igWindowResizeEventReceiver::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *igWindowResizeEventReceiver::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igWindowResizeEventReceiver::retrieveVTablePointer()
{
    igWindowResizeEventReceiver temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igWindowResizeEventReceiver::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igWindowResizeEventReceiver::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igInsightCore::arkRegister, 0 };

    InsightLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igEventReceiver::arkRegisterInternal,
        igEventReceiver::getClassMeta,
        getClassMetaSafe,
        "igWindowResizeEventReceiver",
        sizeof(igWindowResizeEventReceiver),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void igWindowResizeEventReceiver::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igObjectRefMetaField::_instantiateFromPool };
    static const char *names[] = { "_insightCore" };
    static igMetaField **enumStorage[] = { &k_insightCore };
    static int offsets[] = { 8 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 1);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 0);
        metaField->_metaObject = igInsightCore::getClassTypeLazy();
        metaField->_refCounted = 0;
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}
