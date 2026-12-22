#ifndef DW4_SCENEGRAPH_IGCAMERA_H
#define DW4_SCENEGRAPH_IGCAMERA_H

#include "dw4/scenegraph/igNode.h"
#include "dw4/core/igObjectMacros.h"

namespace Gap {
namespace Sg {
/* A camera: its field of view and its near and far plane. Its place comes from the transforms above it. 56 bytes. */
class igCamera : public igNode {
public:
    enum CameraType { CameraPoint, CameraTarget };
    CameraType _cameraType;                        /* +28 */
    bool _deadfield1;                              /* +32 */
    char _pad33[3];
    float _deadfield2;                             /* +36 */
    float _deadfield3;                             /* +40 */
    float _horizontalFieldOfView;                  /* +44 */
    float _nearPlane;                              /* +48 */
    float _farPlane;                               /* +52 */
    IG_OBJECT_DEFINE(igCamera)
    static igMetaEnum *getCameraTypeMetaEnum();
private:
    static igMetaEnum *CameraType_Meta;
public:
    static igMetaField *k_cameraType;
    static igMetaField *k_deadfield1;
    static igMetaField *k_deadfield2;
    static igMetaField *k_deadfield3;
protected:
    static igMetaField *k_horizontalFieldOfView;
public:
    static igMetaField *k_nearPlane;
    static igMetaField *k_farPlane;
    inline float getFarPlane() const { return _farPlane; }
    inline void setFarPlane(const float farPlane) { _farPlane = farPlane; }
    inline float getNearPlane() const { return _nearPlane; }
    inline void setNearPlane(const float nearPlane) { _nearPlane = nearPlane; }
    inline virtual bool isTransformable() const { return false; }
    inline virtual void activate() {}
    inline virtual void deactivate() {}
};
}
}

#endif
