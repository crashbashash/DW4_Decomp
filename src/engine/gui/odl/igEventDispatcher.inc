namespace Gap {
namespace Gui {

igMetaObject *igEventDispatcher::_Meta;
igMetaField *igEventDispatcher::k_receivers;
igMetaField *igEventDispatcher::k_controllerManager;

igMetaObject *igEventDispatcher::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *igEventDispatcher::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igEventDispatcher::retrieveVTablePointer()
{
    igEventDispatcher temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igEventDispatcher::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igEventDispatcher::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igEventReceiverOrderedList::arkRegister, igControllerManager::arkRegister, 0 };

    GuiLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igInterfaceManager::arkRegisterInternal,
        igInterfaceManager::getClassMeta,
        getClassMetaSafe,
        "igEventDispatcher",
        sizeof(igEventDispatcher),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void igEventDispatcher::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool };
    static const char *names[] = { "_receivers", "_controllerManager" };
    static igMetaField **enumStorage[] = { &k_receivers, &k_controllerManager };
    static int offsets[] = { 12, 16 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 2);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 0);
        metaField->_metaObject = igEventReceiverOrderedList::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 1);
        metaField->_metaObject = igControllerManager::getClassTypeLazy();
        metaField->_construct = 1;
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}
