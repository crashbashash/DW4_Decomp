#ifndef DW4_VIEWER_IGVIEWERWRAPPER_H
#define DW4_VIEWER_IGVIEWERWRAPPER_H
#include "dw4/insight/igInsightCore.h"
#include "dw4/viewer/igActorManager.h"
#include "dw4/viewer/igLogoRenderer.h"
#include "dw4/viewer/igViewerDataPumpManager.h"

#include "dw4/core/igSmartPointer.h"

namespace Gap {
namespace Viewer {

/* A viewer on a window: the Insight core with the managers of its scenes, actors and data pumps, and the logo it
 * shows first. */
class igViewerWrapper {
public:
    igSmartPointer<Insight::igInsightCore> _insight;
    igSmartPointer<igViewerSceneInfoManager> _sceneInfoManager;
    igSmartPointer<igActorManager> _actorManager;
    igSmartPointer<igViewerDataPumpManager> _dpManager;
    bool _logo;
    igSmartPointer<igLogoRenderer> _logoRenderer;
    igSmartPointer<Display::igWindow> _window;

    igViewerWrapper(Display::igWindow *win);
    ~igViewerWrapper();
    void initializeDrawing();
    void terminateDrawing();
    /* Handles the window's events; false when the viewer has been closed. */
    bool handleEvents();
    void drawFrame();
    void removeAllInfos();
    void resetParams();
};
}
}

#endif
