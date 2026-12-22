namespace Gap {
namespace Opt {

igMetaObject *igMessageInterface::_Meta;
igMetaField *igMessageInterface::k_messages;

igMetaObject *igMessageInterface::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *igMessageInterface::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igMessageInterface::retrieveVTablePointer()
{
    igMessageInterface temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igMessageInterface::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igMessageInterface::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igMessageList::arkRegister, 0 };

    BaseLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igInterface::arkRegisterInternal,
        igInterface::getClassMeta,
        getClassMetaSafe,
        "igMessageInterface",
        sizeof(igMessageInterface),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void igMessageInterface::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igObjectRefMetaField::_instantiateFromPool };
    static const char *names[] = { "_messages" };
    static igMetaField **enumStorage[] = { &k_messages };
    static int offsets[] = { 32 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 1);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 0);
        metaField->_metaObject = igMessageList::getClassTypeLazy();
        metaField->_construct = 1;
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}
