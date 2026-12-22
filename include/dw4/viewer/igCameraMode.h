#ifndef DW4_VIEWER_IGCAMERAMODE_H
#define DW4_VIEWER_IGCAMERAMODE_H

#include "dw4/viewer/igViewMode.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/scenegraph/igCamera.h"
#include "dw4/scenegraph/igGraphPath.h"

namespace Gap {
namespace Viewer {
/* The view through a camera of the scene. 84 bytes. */
class igCameraMode : public igViewMode {
public:
    igSmartPointer<igGraphPath> _cameraPath;       /* +76 */
    igSmartPointer<igCamera> _camera;              /* +80 */
    IG_OBJECT_DEFINE(igCameraMode)
    static igMetaField *k_cameraPath;
    static igMetaField *k_camera;
    virtual void transform(float deltaTime);
    virtual void start();
    virtual void stop();
    void setCameraPath(igGraphPath *cameraPath);
};
}
}

#endif
