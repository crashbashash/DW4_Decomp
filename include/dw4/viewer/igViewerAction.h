#ifndef DW4_VIEWER_IGVIEWERACTION_H
#define DW4_VIEWER_IGVIEWERACTION_H

#include "dw4/gui/igAction.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/viewer/igViewerFunction.h"

namespace Gap {
namespace Viewer {
/* 24 bytes */
class igViewerAction : public igAction {
public:
    igViewerSceneInfoManager *_ref;                /* +8 */
    igViewerFunction _function;                    /* +12 */
    IG_OBJECT_DEFINE(igViewerAction)
    static igMetaField *k_ref;
    static igMetaField *k_function;
    virtual void doIt();
};
}
}

#endif
