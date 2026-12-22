namespace Gap {
namespace Display {

igMetaObject *igControllerManager::_Meta;
igMetaField *igControllerManager::k_controllers;

igMetaObject *igControllerManager::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *igControllerManager::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void igControllerManager::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igControllerManager::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igControllerList::arkRegister, 0 };

    WindowInputLibrary_MarkRegistered();
    return igArkRegister(
        true,
        &_Meta,
        igEventProducer::arkRegisterInternal,
        igEventProducer::getClassMeta,
        getClassMetaSafe,
        "igControllerManager",
        sizeof(igControllerManager),
        0,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void igControllerManager::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igObjectRefMetaField::_instantiateFromPool };
    static const char *names[] = { "_controllers" };
    static igMetaField **enumStorage[] = { &k_controllers };
    static int offsets[] = { 8 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 1);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 0);
        metaField->_metaObject = igControllerList::getClassTypeLazy();
        metaField->_construct = 1;
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
    _Meta->_abstractProxy = igPsx2ControllerManager::getClassMetaSafe;
}
}
}
