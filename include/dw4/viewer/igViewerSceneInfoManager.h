#ifndef DW4_VIEWER_IGVIEWERSCENEINFOMANAGER_H
#define DW4_VIEWER_IGVIEWERSCENEINFOMANAGER_H

#include "dw4/insight/igInfoManager.h"
#include "dw4/attrs/igTextureList.h"
#include "dw4/core/igObjectList.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/gui/igBoxComponent.h"
#include "dw4/gui/igGuiComponent.h"
#include "dw4/gui/igGuiComponentList.h"
#include "dw4/gui/igGuiSystem.h"
#include "dw4/gui/igHotKeyEventReceiver.h"
#include "dw4/gui/igRadioGroup.h"
#include "dw4/insight/igFlushRenderer.h"
#include "dw4/viewer/igBoundingBoxRenderer.h"
#include "dw4/viewer/igNormalsRenderer.h"
#include "dw4/viewer/igStatisticsItem.h"
#include "dw4/viewer/igViewManager.h"
#include "dw4/viewer/igViewerGuiFactory.h"
#include "dw4/viewer/igViewerModeChangeMessage.h"
#include "dw4/viewer/igViewerParameters.h"
#include "dw4/viewer/igViewerRenderer.h"
#include "dw4/viewer/igViewerSceneInfoManagerController.h"
#include "dw4/viewer/igViewerStatisticsManager.h"

namespace Gap {
namespace Viewer {
/* The viewer: shows the scenes of the loaded files, with its menus, its view modes and its renderers. 200 bytes. */
class igViewerSceneInfoManager : public igInfoManager {
public:
    enum GUI_VISIBILITY { ALL_VISIBLE, ONLY_STATS, ALL_HIDDEN };
    igSmartPointer<igViewerSceneInfoManagerController> _applicationController; /* +16 */
    igSmartPointer<igViewerParameters> _parameters; /* +20 */
    igSmartPointer<igViewerRenderer> _viewerRenderer; /* +24 */
    igSmartPointer<igBoundingBoxRenderer> _bboxRenderer; /* +28 */
    igSmartPointer<igNormalsRenderer> _normalsRenderer; /* +32 */
    igSmartPointer<igFlushRenderer> _flushRenderer; /* +36 */
    int _clippingCheckFrame;                       /* +40 */
    igSmartPointer<igGuiSystem> _gui;              /* +44 */
    igSmartPointer<igViewerGuiFactory> _guiFactory; /* +48 */
    igSmartPointer<igBoxComponent> _rootComponent; /* +52 */
    igSmartPointer<igGuiComponent> _menuHolder;    /* +56 */
    igSmartPointer<igGuiComponent> _operationBoxHolder; /* +60 */
    igSmartPointer<igBoxComponent> _operationBox;  /* +64 */
    igSmartPointer<igGuiComponent> _timeBoxHolder; /* +68 */
    igSmartPointer<igBoxComponent> _timeBox;       /* +72 */
    igSmartPointer<igBoxComponent> _menuBar;       /* +76 */
    igSmartPointer<igBoxComponent> _viewMenu;      /* +80 */
    igSmartPointer<igBoxComponent> _viewportMenu;  /* +84 */
    igSmartPointer<igBoxComponent> _cameraMenu;    /* +88 */
    igSmartPointer<igGuiComponent> _cameraMenuActiver; /* +92 */
    igSmartPointer<igBoxComponent> _optionMenu;    /* +96 */
    igSmartPointer<igBoxComponent> _disableMenu;   /* +100 */
    igSmartPointer<igBoxComponent> _statMenu;      /* +104 */
    igSmartPointer<igBoxComponent> _timeMenu;      /* +108 */
    igSmartPointer<igBoxComponent> _alchemyMenu;   /* +112 */
    igSmartPointer<igStatisticsItem> _timeStatistic; /* +116 */
    igSmartPointer<igStatisticsItem> _speedStatistic; /* +120 */
    igSmartPointer<igStatisticsItem> _nearPlaneStatistic; /* +124 */
    igSmartPointer<igStatisticsItem> _farPlaneStatistic; /* +128 */
    igSmartPointer<igHotKeyEventReceiver> _hotKeyReceiver; /* +132 */
    igSmartPointer<igViewManager> _viewManager;    /* +136 */
    igSmartPointer<igViewerStatisticsManager> _statManager; /* +140 */
    igSmartPointer<igGuiComponentList> _disableComponents; /* +144 */
    igSmartPointer<igObjectList> _disableViews;    /* +148 */
    igSmartPointer<igRadioGroup> _operationModeGroup; /* +152 */
    igSmartPointer<igObjectList> _references;      /* +156 */
    int _frames;                                   /* +160 */
    char _pad164[4];
    long long _lastStatTime;                       /* +168 */
    GUI_VISIBILITY _guiVisibility;                 /* +176 */
    igSmartPointer<igTextureList> _textureList;    /* +180 */
    igSmartPointer<igViewerModeChangeMessage> _modeChange; /* +184 */
    bool _isCapturingBudget;                       /* +188 */
    char _pad189[3];
    igSmartPointer<igGuiComponent> _hideAllStatisticsMenuItem; /* +192 */
    char _pad196[4];
    IG_OBJECT_DEFINE(igViewerSceneInfoManager)
    static igMetaField *k_name;
    static igMetaField *k_applicationController;
    static igMetaField *k_parameters;
    static igMetaField *k_viewerRenderer;
    static igMetaField *k_bboxRenderer;
    static igMetaField *k_normalsRenderer;
    static igMetaField *k_flushRenderer;
    static igMetaField *k_clippingCheckFrame;
    static igMetaField *k_gui;
    static igMetaField *k_guiFactory;
    static igMetaField *k_rootComponent;
    static igMetaField *k_menuHolder;
    static igMetaField *k_operationBoxHolder;
    static igMetaField *k_operationBox;
    static igMetaField *k_timeBoxHolder;
    static igMetaField *k_timeBox;
    static igMetaField *k_menuBar;
    static igMetaField *k_viewMenu;
    static igMetaField *k_viewportMenu;
    static igMetaField *k_cameraMenu;
    static igMetaField *k_cameraMenuActiver;
    static igMetaField *k_optionMenu;
    static igMetaField *k_disableMenu;
    static igMetaField *k_statMenu;
    static igMetaField *k_timeMenu;
    static igMetaField *k_alchemyMenu;
    static igMetaField *k_timeStatistic;
    static igMetaField *k_speedStatistic;
    static igMetaField *k_nearPlaneStatistic;
    static igMetaField *k_farPlaneStatistic;
    static igMetaField *k_hotKeyReceiver;
    static igMetaField *k_viewManager;
    static igMetaField *k_statManager;
    static igMetaField *k_disableComponents;
    static igMetaField *k_disableViews;
    static igMetaField *k_operationModeGroup;
    static igMetaField *k_references;
    static igMetaField *k_frames;
    static igMetaField *k_lastStatTime;
    static igMetaField *k_guiVisibility;
    static igMetaField *k_textureList;
    static igMetaField *k_modeChange;
    static igMetaField *k_isCapturingBudget;
    static igMetaField *k_hideAllStatisticsMenuItem;
    virtual void registerToInsight();
    virtual void unRegisterFromInsight();
    virtual void begin();
    virtual void end();
    virtual bool appendInfo(igInfo *info);
    virtual void removeAllInfos();
    virtual void update();
    static igMetaEnum *getGUI_VISIBILITYMetaEnum();
    virtual void userResetFields(bool resetPersistent);
    void updateDrawTime();
    void computeTimeFactor();
    void checkClipping();
    void updateGuiVisibility();
    void updateNormalsVisibility();
    void updateBBoxVisibility();
    void updateFlushFrames();
    void selectObject();
    void updateDisable(int index);
    void updateOperationMode();
    void updateCameraMenu();
    void resetView();
    void resetParams();
    void resetPlanes();
    void generateGui();
    void stopCaptureStatisticMaximums();
    void play();
    void stop();
    void switchToRotate();
    void centerOnObject();
    void fitToObject();
    void dumpViewMatrix();
    void toggleGuiVisibility();
    void switchToMaya();
    void toggleWireframe();
    void switchToTranslate();
    void switchToPick();
    void saveHomeView();
    void restoreHomeView();
    void debugZoomOut(); /* our name */
};
}
}

#endif
