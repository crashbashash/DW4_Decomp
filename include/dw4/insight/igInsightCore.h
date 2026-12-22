#ifndef DW4_INSIGHT_IGINSIGHTCORE_H
#define DW4_INSIGHT_IGINSIGHTCORE_H

#include "dw4/core/igObject.h"
#include "dw4/core/igInfoList.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/core/igTimer.h"
#include "dw4/gfx/igVisualContext.h"
#include "dw4/gfx/igVisualContextTypes.h"
#include "dw4/gui/igClearRenderer.h"
#include "dw4/gui/igEventDispatcher.h"
#include "dw4/gui/igRendererOrderedList.h"
#include "dw4/insight/igInfoManagerOrderedList.h"
#include "dw4/insight/igInsightPluginList.h"
#include "dw4/insight/igInsightScheduler.h"
#include "dw4/insight/igMessenger.h"
#include "dw4/insight/igWindowResizeEventReceiver.h"
#include "dw4/windowinput/igWindow.h"

namespace Gap { namespace Insight { class igViewerDefaults; } }

namespace Gap {
namespace Insight {
/* The frame of a program: its window, its visual context, its managers and renderers, and the main loop. 112 bytes. */
class igInsightCore : public igObject {
public:
    igSmartPointer<igInfoManagerOrderedList> _managerList; /* +8 */
    igSmartPointer<igInsightScheduler> _scheduler; /* +12 */
    igSmartPointer<igInfoList> _infoList;          /* +16 */
    igSmartPointer<igWindow> _window;              /* +20 */
    igSmartPointer<igVisualContext> _visualContext; /* +24 */
    igSmartPointer<igRendererOrderedList> _rendererList; /* +28 */
    igSmartPointer<igEventDispatcher> _dispatcher; /* +32 */
    igSmartPointer<igWindowResizeEventReceiver> _windowResizeReceiver; /* +36 */
    igSmartPointer<igMessenger> _messenger;        /* +40 */
    igSmartPointer<igClearRenderer> _clearRenderer; /* +44 */
    igSmartPointer<igTimer> _timer;                /* +48 */
    int _frames;                                   /* +52 */
    long long _currentTime;                        /* +56 */
    long long _frameTime;                          /* +64 */
    int _currentToWorldTimeFactor;                 /* +72 */
    char _pad76[4];
    long long _worldTime;                          /* +80 */
    long long _traversalTime;                      /* +88 */
    long long _outputTime;                         /* +96 */
    igSmartPointer<igInsightPluginList> _plugins;  /* +104 */
    char _pad108[4];
    IG_OBJECT_DEFINE(igInsightCore)
    inline igInfoList *getInfoList() const { return _infoList; }
    inline void setWindow(igWindow *windowParam) { _window = windowParam; }
    inline igWindow *getWindow() const { return _window; }
    inline igVisualContext *getVisualContext() const { return _visualContext; }
    inline igRendererOrderedList *getRendererList() const { return _rendererList; }
    inline igEventDispatcher *getDispatcher() const { return _dispatcher; }
    inline igWindowResizeEventReceiver *getWindowResizeReceiver() const { return _windowResizeReceiver; }
    inline igMessenger *getMessenger() const { return _messenger; }
    inline int getFrames() const { return _frames; }
    inline long long getCurrentTime() const { return _currentTime; }
    inline long long getFrameTime() const { return _frameTime; }
    inline void setWorldTime(long long worldTimeParam) { _worldTime = worldTimeParam; }
    inline long long getWorldTime() const { return _worldTime; }
private:
    static igMetaField *k_managerList;
public:
    static igMetaField *k_scheduler;
    static igMetaField *k_infoList;
    static igMetaField *k_window;
    static igMetaField *k_visualContext;
    static igMetaField *k_rendererList;
    static igMetaField *k_dispatcher;
    static igMetaField *k_windowResizeReceiver;
    static igMetaField *k_messenger;
    static igMetaField *k_clearRenderer;
    static igMetaField *k_timer;
    static igMetaField *k_frames;
    static igMetaField *k_currentTime;
    static igMetaField *k_frameTime;
    static igMetaField *k_currentToWorldTimeFactor;
    static igMetaField *k_worldTime;
    static igMetaField *k_traversalTime;
    static igMetaField *k_outputTime;
    static igMetaField *k_plugins;
    static void userRegister();
private:
    static void arkRegisterUser();
public:
    static igSmartPointer<igWindow> createWindow(igMemoryPool *pool = 0);
    static igRenderDestinationFormat createRenderDestinationFormat(class igViewerDefaults *vd);
    void registerManager(igInfoManager *manager);
    void unRegisterManager(igInfoManager *manager);
    bool isRegistered(igInfoManager *manager);
    igInfoManager *getManagerByType(igMetaObject *type);
    void schedule(igInfoManager *manager);
    void unschedule(igInfoManager *manager);
    void registerPlugin(igInsightPlugin *plugin);
    void unregisterPlugin(igInsightPlugin *plugin);
    void registerAllPlugins();
    void unregisterAllPlugins();
    void appendInfo(igInfo *info);
    void removeAllInfos();
    void appendRenderer(igRenderer *renderer);
    void removeRenderer(igRenderer *renderer);
    void initializeDrawing();
    void terminateDrawing();
    void begin();
    void end();
    void handleEvents();
    void drawFrame();
    void appendRendererDependency(const void *before, const void *after);
protected:
    virtual void userResetFields(bool resetPersistent);
};
}
}

#endif
