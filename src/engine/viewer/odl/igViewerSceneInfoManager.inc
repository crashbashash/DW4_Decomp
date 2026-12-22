static const char *g_igViewerSceneInfoManager_GUI_VISIBILITYNames[] = {
    "ALL_VISIBLE", "ONLY_STATS", "ALL_HIDDEN",
};
static int g_igViewerSceneInfoManager_GUI_VISIBILITYValues[] = {
    0, 1, 2,
};
igMetaEnum *g_igViewerSceneInfoManager_GUI_VISIBILITYMetaEnum;
namespace Gap {
namespace Viewer {

igMetaObject *igViewerSceneInfoManager::_Meta;
igMetaField *igViewerSceneInfoManager::k_name;
igMetaField *igViewerSceneInfoManager::k_applicationController;
igMetaField *igViewerSceneInfoManager::k_parameters;
igMetaField *igViewerSceneInfoManager::k_viewerRenderer;
igMetaField *igViewerSceneInfoManager::k_bboxRenderer;
igMetaField *igViewerSceneInfoManager::k_normalsRenderer;
igMetaField *igViewerSceneInfoManager::k_flushRenderer;
igMetaField *igViewerSceneInfoManager::k_clippingCheckFrame;
igMetaField *igViewerSceneInfoManager::k_gui;
igMetaField *igViewerSceneInfoManager::k_guiFactory;
igMetaField *igViewerSceneInfoManager::k_rootComponent;
igMetaField *igViewerSceneInfoManager::k_menuHolder;
igMetaField *igViewerSceneInfoManager::k_operationBoxHolder;
igMetaField *igViewerSceneInfoManager::k_operationBox;
igMetaField *igViewerSceneInfoManager::k_timeBoxHolder;
igMetaField *igViewerSceneInfoManager::k_timeBox;
igMetaField *igViewerSceneInfoManager::k_menuBar;
igMetaField *igViewerSceneInfoManager::k_viewMenu;
igMetaField *igViewerSceneInfoManager::k_viewportMenu;
igMetaField *igViewerSceneInfoManager::k_cameraMenu;
igMetaField *igViewerSceneInfoManager::k_cameraMenuActiver;
igMetaField *igViewerSceneInfoManager::k_optionMenu;
igMetaField *igViewerSceneInfoManager::k_disableMenu;
igMetaField *igViewerSceneInfoManager::k_statMenu;
igMetaField *igViewerSceneInfoManager::k_timeMenu;
igMetaField *igViewerSceneInfoManager::k_alchemyMenu;
igMetaField *igViewerSceneInfoManager::k_timeStatistic;
igMetaField *igViewerSceneInfoManager::k_speedStatistic;
igMetaField *igViewerSceneInfoManager::k_nearPlaneStatistic;
igMetaField *igViewerSceneInfoManager::k_farPlaneStatistic;
igMetaField *igViewerSceneInfoManager::k_hotKeyReceiver;
igMetaField *igViewerSceneInfoManager::k_viewManager;
igMetaField *igViewerSceneInfoManager::k_statManager;
igMetaField *igViewerSceneInfoManager::k_disableComponents;
igMetaField *igViewerSceneInfoManager::k_disableViews;
igMetaField *igViewerSceneInfoManager::k_operationModeGroup;
igMetaField *igViewerSceneInfoManager::k_references;
igMetaField *igViewerSceneInfoManager::k_frames;
igMetaField *igViewerSceneInfoManager::k_lastStatTime;
igMetaField *igViewerSceneInfoManager::k_guiVisibility;
igMetaField *igViewerSceneInfoManager::k_textureList;
igMetaField *igViewerSceneInfoManager::k_modeChange;
igMetaField *igViewerSceneInfoManager::k_isCapturingBudget;
igMetaField *igViewerSceneInfoManager::k_hideAllStatisticsMenuItem;

igMetaEnum *igViewerSceneInfoManager::getGUI_VISIBILITYMetaEnum() {
    if (g_igViewerSceneInfoManager_GUI_VISIBILITYMetaEnum == 0) {
        g_igViewerSceneInfoManager_GUI_VISIBILITYMetaEnum = igMetaEnum::createMetaEnum("GUI_VISIBILITY", g_igViewerSceneInfoManager_GUI_VISIBILITYNames, g_igViewerSceneInfoManager_GUI_VISIBILITYValues, 3);
    }
    return g_igViewerSceneInfoManager_GUI_VISIBILITYMetaEnum;
}

igViewerSceneInfoManager *igViewerSceneInfoManager::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (igViewerSceneInfoManager *)_Meta->createInstance(pool);
}

igMetaObject *igViewerSceneInfoManager::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *igViewerSceneInfoManager::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igViewerSceneInfoManager::retrieveVTablePointer()
{
    igViewerSceneInfoManager temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}
}
}

namespace Gap {
namespace Viewer {

void igViewerSceneInfoManager::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igViewerSceneInfoManager::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igViewerSceneInfoManagerController::arkRegister, igViewerParameters::arkRegister, igViewerRenderer::arkRegister, igBoundingBoxRenderer::arkRegister, igNormalsRenderer::arkRegister, igFlushRenderer::arkRegister, igGuiSystem::arkRegister, igViewerGuiFactory::arkRegister, igBoxComponent::arkRegister, igGuiComponent::arkRegister, igStatisticsItem::arkRegister, igHotKeyEventReceiver::arkRegister, igViewManager::arkRegister, igViewerStatisticsManager::arkRegister, igGuiComponentList::arkRegister, igObjectList::arkRegister, igRadioGroup::arkRegister, igTextureList::arkRegister, igViewerModeChangeMessage::arkRegister, 0 };

    ViewerLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igInfoManager::arkRegisterInternal,
        igInfoManager::getClassMeta,
        getClassMetaSafe,
        "igViewerSceneInfoManager",
        sizeof(igViewerSceneInfoManager),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void igViewerSceneInfoManager::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igLongMetaField::_instantiateFromPool, (FieldFactory)igEnumMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igBoolMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool };
    static const char *names[] = { "_applicationController", "_parameters", "_viewerRenderer", "_bboxRenderer", "_normalsRenderer", "_flushRenderer", "_clippingCheckFrame", "_gui", "_guiFactory", "_rootComponent", "_menuHolder", "_operationBoxHolder", "_operationBox", "_timeBoxHolder", "_timeBox", "_menuBar", "_viewMenu", "_viewportMenu", "_cameraMenu", "_cameraMenuActiver", "_optionMenu", "_disableMenu", "_statMenu", "_timeMenu", "_alchemyMenu", "_timeStatistic", "_speedStatistic", "_nearPlaneStatistic", "_farPlaneStatistic", "_hotKeyReceiver", "_viewManager", "_statManager", "_disableComponents", "_disableViews", "_operationModeGroup", "_references", "_frames", "_lastStatTime", "_guiVisibility", "_textureList", "_modeChange", "_isCapturingBudget", "_hideAllStatisticsMenuItem" };
    static igMetaField **enumStorage[] = { &k_applicationController, &k_parameters, &k_viewerRenderer, &k_bboxRenderer, &k_normalsRenderer, &k_flushRenderer, &k_clippingCheckFrame, &k_gui, &k_guiFactory, &k_rootComponent, &k_menuHolder, &k_operationBoxHolder, &k_operationBox, &k_timeBoxHolder, &k_timeBox, &k_menuBar, &k_viewMenu, &k_viewportMenu, &k_cameraMenu, &k_cameraMenuActiver, &k_optionMenu, &k_disableMenu, &k_statMenu, &k_timeMenu, &k_alchemyMenu, &k_timeStatistic, &k_speedStatistic, &k_nearPlaneStatistic, &k_farPlaneStatistic, &k_hotKeyReceiver, &k_viewManager, &k_statManager, &k_disableComponents, &k_disableViews, &k_operationModeGroup, &k_references, &k_frames, &k_lastStatTime, &k_guiVisibility, &k_textureList, &k_modeChange, &k_isCapturingBudget, &k_hideAllStatisticsMenuItem };
    static int offsets[] = { 16, 20, 24, 28, 32, 36, 40, 44, 48, 52, 56, 60, 64, 68, 72, 76, 80, 84, 88, 92, 96, 100, 104, 108, 112, 116, 120, 124, 128, 132, 136, 140, 144, 148, 152, 156, 160, 168, 176, 180, 184, 188, 192 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 43);
    {
        igStringMetaField *metaField = (igStringMetaField *)metaObject->getMetaField("_name");
        int metaIndex = metaObject->_metaFields->find(metaField);
        metaField = (igStringMetaField *)metaField->cloneViaMetadata(1);
        metaField->setDefault("Viewer scene manager");
        metaField->_externalEnumStorage = &k_name;
        metaObject->validateAndSetMetaField(metaIndex, metaField);
        metaField->release();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 0);
        metaField->_metaObject = igViewerSceneInfoManagerController::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 1);
        metaField->_metaObject = igViewerParameters::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 2);
        metaField->_metaObject = igViewerRenderer::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 3);
        metaField->_metaObject = igBoundingBoxRenderer::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 4);
        metaField->_metaObject = igNormalsRenderer::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 5);
        metaField->_metaObject = igFlushRenderer::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igIntMetaField *metaField = (igIntMetaField *)metaObject->getIndexedMetaField(start + 6);
        metaField->setDefault(-1);
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 7);
        metaField->_metaObject = igGuiSystem::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 8);
        metaField->_metaObject = igViewerGuiFactory::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 9);
        metaField->_metaObject = igBoxComponent::getClassTypeLazy();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 10);
        metaField->_metaObject = igGuiComponent::getClassTypeLazy();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 11);
        metaField->_metaObject = igGuiComponent::getClassTypeLazy();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 12);
        metaField->_metaObject = igBoxComponent::getClassTypeLazy();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 13);
        metaField->_metaObject = igGuiComponent::getClassTypeLazy();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 14);
        metaField->_metaObject = igBoxComponent::getClassTypeLazy();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 15);
        metaField->_metaObject = igBoxComponent::getClassTypeLazy();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 16);
        metaField->_metaObject = igBoxComponent::getClassTypeLazy();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 17);
        metaField->_metaObject = igBoxComponent::getClassTypeLazy();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 18);
        metaField->_metaObject = igBoxComponent::getClassTypeLazy();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 19);
        metaField->_metaObject = igGuiComponent::getClassTypeLazy();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 20);
        metaField->_metaObject = igBoxComponent::getClassTypeLazy();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 21);
        metaField->_metaObject = igBoxComponent::getClassTypeLazy();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 22);
        metaField->_metaObject = igBoxComponent::getClassTypeLazy();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 23);
        metaField->_metaObject = igBoxComponent::getClassTypeLazy();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 24);
        metaField->_metaObject = igBoxComponent::getClassTypeLazy();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 25);
        metaField->_metaObject = igStatisticsItem::getClassTypeLazy();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 26);
        metaField->_metaObject = igStatisticsItem::getClassTypeLazy();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 27);
        metaField->_metaObject = igStatisticsItem::getClassTypeLazy();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 28);
        metaField->_metaObject = igStatisticsItem::getClassTypeLazy();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 29);
        metaField->_metaObject = igHotKeyEventReceiver::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 30);
        metaField->_metaObject = igViewManager::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 31);
        metaField->_metaObject = igViewerStatisticsManager::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 32);
        metaField->_metaObject = igGuiComponentList::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 33);
        metaField->_metaObject = igObjectList::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 34);
        metaField->_metaObject = igRadioGroup::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 35);
        metaField->_metaObject = igObjectList::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igEnumMetaField *metaField = (igEnumMetaField *)metaObject->getIndexedMetaField(start + 38);
        metaField->setDefault(0);
        metaField->_getMetaEnumFunction = igViewerSceneInfoManager::getGUI_VISIBILITYMetaEnum;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 39);
        metaField->_metaObject = igTextureList::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 40);
        metaField->_metaObject = igViewerModeChangeMessage::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 42);
        metaField->_metaObject = igGuiComponent::getClassTypeLazy();
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}

