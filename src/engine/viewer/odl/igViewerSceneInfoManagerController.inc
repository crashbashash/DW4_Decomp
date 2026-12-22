namespace Gap {
namespace Viewer {

igMetaObject *igViewerSceneInfoManagerController::_Meta;
igMetaField *igViewerSceneInfoManagerController::k_application;
igMetaField *igViewerSceneInfoManagerController::k_viewerRenderer;

igMetaObject *igViewerSceneInfoManagerController::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *igViewerSceneInfoManagerController::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igViewerSceneInfoManagerController::retrieveVTablePointer()
{
    igViewerSceneInfoManagerController temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igViewerSceneInfoManagerController::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igViewerSceneInfoManagerController::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igViewerSceneInfoManager::arkRegister, igViewerRenderer::arkRegister, 0 };

    ViewerLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igView::arkRegisterInternal,
        igView::getClassMeta,
        getClassMetaSafe,
        "igViewerSceneInfoManagerController",
        sizeof(igViewerSceneInfoManagerController),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void igViewerSceneInfoManagerController::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool };
    static const char *names[] = { "_application", "_viewerRenderer" };
    static igMetaField **enumStorage[] = { &k_application, &k_viewerRenderer };
    static int offsets[] = { 12, 16 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 2);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 0);
        metaField->_metaObject = igViewerSceneInfoManager::getClassTypeLazy();
        metaField->_refCounted = 0;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 1);
        metaField->_metaObject = igViewerRenderer::getClassTypeLazy();
        metaField->_refCounted = 0;
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}

