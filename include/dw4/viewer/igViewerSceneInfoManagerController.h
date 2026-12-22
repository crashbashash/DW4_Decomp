#ifndef DW4_VIEWER_IGVIEWERSCENEINFOMANAGERCONTROLLER_H
#define DW4_VIEWER_IGVIEWERSCENEINFOMANAGERCONTROLLER_H

#include "dw4/gui/igView.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/gui/igModel.h"
#include "dw4/gui/igNotifyEvent.h"
#include "dw4/viewer/igViewerParameters.h"

namespace Gap {
namespace Viewer {
/* Acts on changes of the viewer's settings. 20 bytes. */
class igViewerSceneInfoManagerController : public igView {
public:
    igViewerSceneInfoManager *_application;        /* +12 */
    igViewerRenderer *_viewerRenderer;             /* +16 */
    IG_OBJECT_DEFINE(igViewerSceneInfoManagerController)
    inline void setApplication(igViewerSceneInfoManager *applicationParam) { _application = applicationParam; }
    inline void setViewerRenderer(igViewerRenderer *viewerRendererParam) { _viewerRenderer = viewerRendererParam; }
    static igMetaField *k_application;
    static igMetaField *k_viewerRenderer;
    virtual int isCompatible(igModel *model) { return model->isOfType(Gap::Viewer::igViewerParameters::getClassMeta()); }
    virtual void notify(const igNotifyEvent &event);
};
}
}

#endif
