namespace Gap {
namespace Viewer {

igMetaObject *igViewerAction::_Meta;
igMetaField *igViewerAction::k_ref;
igMetaField *igViewerAction::k_function;

igViewerAction *igViewerAction::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (igViewerAction *)_Meta->createInstance(pool);
}

igMetaObject *igViewerAction::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igViewerAction::retrieveVTablePointer()
{
    igViewerAction temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igViewerAction::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igViewerAction::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igViewerSceneInfoManager::arkRegister, 0 };

    ViewerLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igAction::arkRegisterInternal,
        igAction::getClassMeta,
        getClassMetaSafe,
        "igViewerAction",
        sizeof(igViewerAction),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void igViewerAction::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igStructMetaField::_instantiateFromPool };
    static const char *names[] = { "_ref", "_function" };
    static igMetaField **enumStorage[] = { &k_ref, &k_function };
    static int offsets[] = { 8, 12 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 2);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 0);
        metaField->_metaObject = igViewerSceneInfoManager::getClassTypeLazy();
        metaField->_refCounted = 0;
    }
    {
        igStructMetaField *metaField = (igStructMetaField *)metaObject->getIndexedMetaField(start + 1);
        metaField->_size = 12;
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}

