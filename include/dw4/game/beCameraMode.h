#ifndef DW4_GAME_BECAMERAMODE_H
#define DW4_GAME_BECAMERAMODE_H

#include "dw4/viewer/igViewMode.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/scenegraph/igCamera.h"
#include "dw4/scenegraph/igGraphPath.h"

namespace Gap {
namespace Bec {
/* What the viewer looks through: moves the view along the path of the present camera. 120 bytes. */
class beCameraMode : public igViewMode {
public:
    igSmartPointer<igGraphPath> _cameraPath;       /* +76 */
    igSmartPointer<igCamera> _camera;              /* +80 */
    igInsightCore *_insight;                       /* +84 */
    long long _svWorldTimeL;                       /* +88 */
    long long _nowTimeL;                           /* +96 */
    long long _timeLength;                         /* +104 */
    bool _isEnd;                                   /* +112 */
    bool _isFreeze;                                /* +113 */
    char _pad114[6];
    IG_OBJECT_DEFINE(beCameraMode)
    static igMetaField *k_cameraPath;
    static igMetaField *k_camera;
    static igMetaField *k_insight;
    static igMetaField *k_svWorldTimeL;
    static igMetaField *k_nowTimeL;
    static igMetaField *k_timeLength;
    static igMetaField *k_isEnd;
    static igMetaField *k_isFreeze;
    inline long long getNowTimeL() const { return _nowTimeL; }
    virtual void transform(float deltaTime);
    virtual void start();
    virtual void stop();
    void setCameraPath(igGraphPath *cameraPath);
};
}
}

#endif
