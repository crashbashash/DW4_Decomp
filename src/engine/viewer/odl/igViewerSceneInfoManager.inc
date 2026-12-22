static const char *g_igViewerSceneInfoManager_GUI_VISIBILITYNames[] = {
    "ALL_VISIBLE", "ONLY_STATS", "ALL_HIDDEN",
};
static int g_igViewerSceneInfoManager_GUI_VISIBILITYValues[] = {
    0, 1, 2,
};
Gap::Core::igMetaEnum *g_igViewerSceneInfoManager_GUI_VISIBILITYMetaEnum;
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
        g_igViewerSceneInfoManager_GUI_VISIBILITYMetaEnum = Gap::Core::igMetaEnum::createMetaEnum("GUI_VISIBILITY", g_igViewerSceneInfoManager_GUI_VISIBILITYNames, g_igViewerSceneInfoManager_GUI_VISIBILITYValues, 3);
    }
    return g_igViewerSceneInfoManager_GUI_VISIBILITYMetaEnum;
}

igViewerSceneInfoManager *igViewerSceneInfoManager::_instantiateFromPool(igMemoryPoolView *pool)
{
    arkRegister();
    return (igViewerSceneInfoManager *)igMetaObject_CreateInstance(_Meta, pool);
}

igMetaObject *igViewerSceneInfoManager::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject_Create(Memory_GetAllocatorBySelector(kIGMemoryPoolHandleMetaData));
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
    return *(void **)(((char *)&temporary) + g_objectSystem->vtableProbeOffset);
}
}
}

namespace Gap {
namespace Viewer {

void igViewerSceneInfoManager::arkRegister()
{
    igMetaObject_RunStaticInit(arkRegisterInternal);
}

CallbackArray *igViewerSceneInfoManager::arkRegisterInternal()
{
    static igMetaObjectCallback regFunctions[] = { Gap::Viewer::igViewerSceneInfoManagerController::arkRegister, Gap::Viewer::igViewerParameters::arkRegister, Gap::Viewer::igViewerRenderer::arkRegister, Gap::Viewer::igBoundingBoxRenderer::arkRegister, Gap::Viewer::igNormalsRenderer::arkRegister, Gap::Insight::igFlushRenderer::arkRegister, Gap::Gui::igGuiSystem::arkRegister, Gap::Viewer::igViewerGuiFactory::arkRegister, Gap::Gui::igBoxComponent::arkRegister, Gap::Gui::igGuiComponent::arkRegister, Gap::Viewer::igStatisticsItem::arkRegister, Gap::Gui::igHotKeyEventReceiver::arkRegister, Gap::Viewer::igViewManager::arkRegister, Gap::Viewer::igViewerStatisticsManager::arkRegister, Gap::Gui::igGuiComponentList::arkRegister, Gap::Core::igObjectList::arkRegister, Gap::Gui::igRadioGroup::arkRegister, Gap::Attrs::igTextureList::arkRegister, Gap::Viewer::igViewerModeChangeMessage::arkRegister, 0 };

    ViewerLibrary_MarkRegistered();
    return igMetaObject_RegisterClass(
        false,
        &_Meta,
        Gap::Insight::igInfoManager::arkRegisterInternal,
        Gap::Insight::igInfoManager::getClassMeta,
        (igMetaObjectCallback)getClassMetaSafe,
        "igViewerSceneInfoManager",
        sizeof(igViewerSceneInfoManager),
        (igMetaObjectGetVTableFunction)retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void igViewerSceneInfoManager::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igIntMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igIntMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igLongMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igEnumMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igBoolMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool };
    static const char *names[] = { "_applicationController", "_parameters", "_viewerRenderer", "_bboxRenderer", "_normalsRenderer", "_flushRenderer", "_clippingCheckFrame", "_gui", "_guiFactory", "_rootComponent", "_menuHolder", "_operationBoxHolder", "_operationBox", "_timeBoxHolder", "_timeBox", "_menuBar", "_viewMenu", "_viewportMenu", "_cameraMenu", "_cameraMenuActiver", "_optionMenu", "_disableMenu", "_statMenu", "_timeMenu", "_alchemyMenu", "_timeStatistic", "_speedStatistic", "_nearPlaneStatistic", "_farPlaneStatistic", "_hotKeyReceiver", "_viewManager", "_statManager", "_disableComponents", "_disableViews", "_operationModeGroup", "_references", "_frames", "_lastStatTime", "_guiVisibility", "_textureList", "_modeChange", "_isCapturingBudget", "_hideAllStatisticsMenuItem" };
    static igMetaField **enumStorage[] = { &k_applicationController, &k_parameters, &k_viewerRenderer, &k_bboxRenderer, &k_normalsRenderer, &k_flushRenderer, &k_clippingCheckFrame, &k_gui, &k_guiFactory, &k_rootComponent, &k_menuHolder, &k_operationBoxHolder, &k_operationBox, &k_timeBoxHolder, &k_timeBox, &k_menuBar, &k_viewMenu, &k_viewportMenu, &k_cameraMenu, &k_cameraMenuActiver, &k_optionMenu, &k_disableMenu, &k_statMenu, &k_timeMenu, &k_alchemyMenu, &k_timeStatistic, &k_speedStatistic, &k_nearPlaneStatistic, &k_farPlaneStatistic, &k_hotKeyReceiver, &k_viewManager, &k_statManager, &k_disableComponents, &k_disableViews, &k_operationModeGroup, &k_references, &k_frames, &k_lastStatTime, &k_guiVisibility, &k_textureList, &k_modeChange, &k_isCapturingBudget, &k_hideAllStatisticsMenuItem };
    static int offsets[] = { 16, 20, 24, 28, 32, 36, 40, 44, 48, 52, 56, 60, 64, 68, 72, 76, 80, 84, 88, 92, 96, 100, 104, 108, 112, 116, 120, 124, 128, 132, 136, 140, 144, 148, 152, 156, 160, 168, 176, 180, 184, 188, 192 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = igMetaObject_GetFieldCount(metaObject);

    igMetaObject_CreateFields(metaObject, instFuncs, 43);
    {
        igStringMetaField *metaField = (igStringMetaField *)igMetaObject_FindFieldByName(metaObject, "_name");
        int metaIndex = ((__internalNonRefCountedObjectList *)metaObject->_metaFields)->find(metaField);
        metaField = (igStringMetaField *)metaField->cloneViaMetadata(1);
        metaField->setDefault("Viewer scene manager");
        metaField->_externalEnumStorage = (int)&k_name;
        igMetaObject_FinalizeAndReplaceField(metaObject, metaIndex, (::igMetaField *)metaField);
        metaField->release();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 0);
        metaField->_metaObject = (int)Gap::Viewer::igViewerSceneInfoManagerController::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 1);
        metaField->_metaObject = (int)Gap::Viewer::igViewerParameters::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 2);
        metaField->_metaObject = (int)Gap::Viewer::igViewerRenderer::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 3);
        metaField->_metaObject = (int)Gap::Viewer::igBoundingBoxRenderer::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 4);
        metaField->_metaObject = (int)Gap::Viewer::igNormalsRenderer::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 5);
        metaField->_metaObject = (int)Gap::Insight::igFlushRenderer::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igIntMetaField *metaField = (igIntMetaField *)igMetaObject_GetFieldAt(metaObject, start + 6);
        metaField->setDefault(-1);
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 7);
        metaField->_metaObject = (int)Gap::Gui::igGuiSystem::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 8);
        metaField->_metaObject = (int)Gap::Viewer::igViewerGuiFactory::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 9);
        metaField->_metaObject = (int)Gap::Gui::igBoxComponent::getClassTypeLazy();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 10);
        metaField->_metaObject = (int)Gap::Gui::igGuiComponent::getClassTypeLazy();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 11);
        metaField->_metaObject = (int)Gap::Gui::igGuiComponent::getClassTypeLazy();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 12);
        metaField->_metaObject = (int)Gap::Gui::igBoxComponent::getClassTypeLazy();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 13);
        metaField->_metaObject = (int)Gap::Gui::igGuiComponent::getClassTypeLazy();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 14);
        metaField->_metaObject = (int)Gap::Gui::igBoxComponent::getClassTypeLazy();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 15);
        metaField->_metaObject = (int)Gap::Gui::igBoxComponent::getClassTypeLazy();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 16);
        metaField->_metaObject = (int)Gap::Gui::igBoxComponent::getClassTypeLazy();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 17);
        metaField->_metaObject = (int)Gap::Gui::igBoxComponent::getClassTypeLazy();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 18);
        metaField->_metaObject = (int)Gap::Gui::igBoxComponent::getClassTypeLazy();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 19);
        metaField->_metaObject = (int)Gap::Gui::igGuiComponent::getClassTypeLazy();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 20);
        metaField->_metaObject = (int)Gap::Gui::igBoxComponent::getClassTypeLazy();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 21);
        metaField->_metaObject = (int)Gap::Gui::igBoxComponent::getClassTypeLazy();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 22);
        metaField->_metaObject = (int)Gap::Gui::igBoxComponent::getClassTypeLazy();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 23);
        metaField->_metaObject = (int)Gap::Gui::igBoxComponent::getClassTypeLazy();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 24);
        metaField->_metaObject = (int)Gap::Gui::igBoxComponent::getClassTypeLazy();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 25);
        metaField->_metaObject = (int)Gap::Viewer::igStatisticsItem::getClassTypeLazy();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 26);
        metaField->_metaObject = (int)Gap::Viewer::igStatisticsItem::getClassTypeLazy();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 27);
        metaField->_metaObject = (int)Gap::Viewer::igStatisticsItem::getClassTypeLazy();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 28);
        metaField->_metaObject = (int)Gap::Viewer::igStatisticsItem::getClassTypeLazy();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 29);
        metaField->_metaObject = (int)Gap::Gui::igHotKeyEventReceiver::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 30);
        metaField->_metaObject = (int)Gap::Viewer::igViewManager::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 31);
        metaField->_metaObject = (int)Gap::Viewer::igViewerStatisticsManager::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 32);
        metaField->_metaObject = (int)Gap::Gui::igGuiComponentList::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 33);
        metaField->_metaObject = (int)Gap::Core::igObjectList::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 34);
        metaField->_metaObject = (int)Gap::Gui::igRadioGroup::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 35);
        metaField->_metaObject = (int)Gap::Core::igObjectList::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igEnumMetaField *metaField = (igEnumMetaField *)igMetaObject_GetFieldAt(metaObject, start + 38);
        metaField->setDefault(0);
        *(void (**)())&metaField->_getMetaEnumFunction = (void (*)())Gap::Viewer::igViewerSceneInfoManager::getGUI_VISIBILITYMetaEnum;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 39);
        metaField->_metaObject = (int)Gap::Attrs::igTextureList::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 40);
        metaField->_metaObject = (int)Gap::Viewer::igViewerModeChangeMessage::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 42);
        metaField->_metaObject = (int)Gap::Gui::igGuiComponent::getClassTypeLazy();
    }
    igMetaObject_NameFields(metaObject, names, enumStorage, offsets, start);
}
}
}

