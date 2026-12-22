namespace Gap {
namespace Viewer {

igMetaObject *igViewManager::_Meta;
igMetaField *igViewManager::k_viewMode;
igMetaField *igViewManager::k_viewModel;
igMetaField *igViewManager::k_synchronizers;
igMetaField *igViewManager::k_homeMatrix;

igMetaObject *igViewManager::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *igViewManager::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igViewManager::retrieveVTablePointer()
{
    igViewManager temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igViewManager::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igViewManager::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igViewMode::arkRegister, igViewModel::arkRegister, igObjectList::arkRegister, 0 };

    ViewerLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igEventReceiver::arkRegisterInternal,
        igEventReceiver::getClassMeta,
        getClassMetaSafe,
        "igViewManager",
        sizeof(igViewManager),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void igViewManager::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igMatrix44fMetaField::_instantiateFromPool };
    static const char *names[] = { "_viewMode", "_viewModel", "_synchronizers", "_homeMatrix" };
    static igMetaField **enumStorage[] = { &k_viewMode, &k_viewModel, &k_synchronizers, &k_homeMatrix };
    static int offsets[] = { 8, 12, 16, 20 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 4);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 0);
        metaField->_metaObject = igViewMode::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 1);
        metaField->_metaObject = igViewModel::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 2);
        metaField->_metaObject = igObjectList::getClassTypeLazy();
        metaField->_construct = 1;
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}

