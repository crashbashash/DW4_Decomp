#ifndef DW4_VIEWER_IGVIEWERPARAMETERS_H
#define DW4_VIEWER_IGVIEWERPARAMETERS_H

#include "dw4/gui/igModel.h"
#include "dw4/core/igBitMask.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/maths/igMatrix44f.h"
#include "dw4/maths/igVec2f.h"
#include "dw4/maths/igVec3f.h"
#include "dw4/scenegraph/igGraphPath.h"
#include "dw4/scenegraph/igGraphPathList.h"
#include "dw4/scenegraph/igGroup.h"

namespace Gap {
namespace Viewer {
/* The viewer's settings: camera, lights, sorting and what is shown. 264 bytes. */
class igViewerParameters : public igModel {
public:
    enum OPERATION_MODE { PICK = 0, ROTATE = 1, FLY = 2, MAYA = 3 };
    enum TIME_OPERATION { STOP, PLAY, PLAY_BACK };
    enum LOOP_MODE { LOOP, BOUNCE, CONTINUOUS };
    igSmartPointer<igGroup> _scene;                /* +12 */
    igVec3f _upVector;                             /* +16 */
    float _ratio;                                  /* +28 */
    float _hfov;                                   /* +32 */
    float _nearPlane;                              /* +36 */
    float _farPlane;                               /* +40 */
    igMatrix44f _projectionMatrix;                 /* +44 */
    igMatrix44f _viewMatrix;                       /* +108 */
    char _pad172[4];
    long long _drawTime;                           /* +176 */
    bool _sortTexture;                             /* +184 */
    bool _sortTransparent;                         /* +185 */
    bool _sortTransparentDistance;                 /* +186 */
    char _pad187[1];
    int _transparencyMode;                         /* +188 */
    bool _useSceneLights;                          /* +192 */
    bool _useHeadLight;                            /* +193 */
    bool _useHeadLightSpecular;                    /* +194 */
    bool _alphaTest;                               /* +195 */
    bool _alphaTestForce;                          /* +196 */
    bool _backFaceCulling;                         /* +197 */
    bool _backFaceCullingForce;                    /* +198 */
    bool _wireframe;                               /* +199 */
    bool _wireframeForce;                          /* +200 */
    bool _flatShading;                             /* +201 */
    bool _flatShadingForce;                        /* +202 */
    char _pad203[1];
    igSmartPointer<igBitMask> _disables;           /* +204 */
    bool _showGui;                                 /* +208 */
    bool _showBoundingBox;                         /* +209 */
    bool _showNormals;                             /* +210 */
    bool _flushFrames;                             /* +211 */
    int _operationMode;                            /* +212 */
    int _firstCameraMode;                          /* +216 */
    igSmartPointer<igGraphPathList> _cameras;      /* +220 */
    long long _beginTime;                          /* +224 */
    long long _endTime;                            /* +232 */
    igSmartPointer<igGraphPath> _selectedObject;   /* +240 */
    int _timeOperation;                            /* +244 */
    int _loopMode;                                 /* +248 */
    float _speed;                                  /* +252 */
    igVec2f _cursorPosition;                       /* +256 */
    IG_OBJECT_DEFINE(igViewerParameters)
    static igMetaField *k_scene;
    static igMetaField *k_upVector;
    static igMetaField *k_ratio;
    static igMetaField *k_hfov;
    static igMetaField *k_nearPlane;
    static igMetaField *k_farPlane;
    static igMetaField *k_projectionMatrix;
    static igMetaField *k_viewMatrix;
    static igMetaField *k_drawTime;
    static igMetaField *k_sortTexture;
    static igMetaField *k_sortTransparent;
    static igMetaField *k_sortTransparentDistance;
    static igMetaField *k_transparencyMode;
    static igMetaField *k_useSceneLights;
    static igMetaField *k_useHeadLight;
    static igMetaField *k_useHeadLightSpecular;
    static igMetaField *k_alphaTest;
    static igMetaField *k_alphaTestForce;
    static igMetaField *k_backFaceCulling;
    static igMetaField *k_backFaceCullingForce;
    static igMetaField *k_wireframe;
    static igMetaField *k_wireframeForce;
    static igMetaField *k_flatShading;
    static igMetaField *k_flatShadingForce;
    static igMetaField *k_disables;
    static igMetaField *k_showGui;
    static igMetaField *k_showBoundingBox;
    static igMetaField *k_showNormals;
    static igMetaField *k_flushFrames;
    static igMetaField *k_operationMode;
    static igMetaField *k_firstCameraMode;
    static igMetaField *k_cameras;
    static igMetaField *k_beginTime;
    static igMetaField *k_endTime;
    static igMetaField *k_selectedObject;
    static igMetaField *k_timeOperation;
    static igMetaField *k_loopMode;
    static igMetaField *k_speed;
    static igMetaField *k_cursorPosition;
};
}
}

#endif
