namespace Gap {
namespace Viewer {

igMetaObject *igActorManager::_Meta;
igMetaField *igActorManager::k_skelOnlys;
igMetaField *igActorManager::k_skelAndSkins;
igMetaField *igActorManager::k_actors;
igMetaField *igActorManager::k_params;
igMetaField *igActorManager::k_travFuncs;
igMetaField *igActorManager::k_actorMetas;
igMetaField *igActorManager::k_viewport;
igMetaField *igActorManager::k_skelViewport;
igMetaField *igActorManager::k_vsim;
igMetaField *igActorManager::k_references;

igActorManager *igActorManager::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (igActorManager *)_Meta->createInstance(pool);
}

igMetaObject *igActorManager::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igActorManager::retrieveVTablePointer()
{
    igActorManager temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}
}
}

namespace Gap {
namespace Viewer {

void igActorManager::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igActorManager::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igAppearanceList::arkRegister, igNodeList::arkRegister, igActorList::arkRegister, igActorManagerParams::arkRegister, igPointerList::arkRegister, igMetaObjectList::arkRegister, igViewportAttr::arkRegister, igViewerSceneInfoManager::arkRegister, igObjectList::arkRegister, 0 };

    ViewerLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igInfoManager::arkRegisterInternal,
        igInfoManager::getClassMeta,
        getClassMetaSafe,
        "igActorManager",
        sizeof(igActorManager),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void igActorManager::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool };
    static const char *names[] = { "_skelOnlys", "_skelAndSkins", "_actors", "_params", "_travFuncs", "_actorMetas", "_viewport", "_skelViewport", "_vsim", "_references" };
    static igMetaField **enumStorage[] = { &k_skelOnlys, &k_skelAndSkins, &k_actors, &k_params, &k_travFuncs, &k_actorMetas, &k_viewport, &k_skelViewport, &k_vsim, &k_references };
    static int offsets[] = { 16, 20, 24, 28, 32, 36, 40, 44, 48, 52 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 10);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 0);
        metaField->_metaObject = igAppearanceList::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 1);
        metaField->_metaObject = igNodeList::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 2);
        metaField->_metaObject = igActorList::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 3);
        metaField->_metaObject = igActorManagerParams::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 4);
        metaField->_metaObject = igPointerList::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 5);
        metaField->_metaObject = igMetaObjectList::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 6);
        metaField->_metaObject = igViewportAttr::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 7);
        metaField->_metaObject = igViewportAttr::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 8);
        metaField->_metaObject = igViewerSceneInfoManager::getClassTypeLazy();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 9);
        metaField->_metaObject = igObjectList::getClassTypeLazy();
        metaField->_construct = 1;
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}

