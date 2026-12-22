#ifndef DW4_VIEWER_IGVIEWMODEL_H
#define DW4_VIEWER_IGVIEWMODEL_H

#include "dw4/gui/igModel.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/maths/igMatrix44f.h"
#include "dw4/maths/igVec3f.h"

namespace Gap {
namespace Viewer {
/* Where the camera is and what it sees. 176 bytes. */
class igViewModel : public igModel {
public:
    igMatrix44f _viewMatrix;                       /* +12 */
    float _ratio;                                  /* +76 */
    float _hfov;                                   /* +80 */
    float _nearPlane;                              /* +84 */
    float _farPlane;                               /* +88 */
    igVec3f _position;                             /* +92 */
    igVec3f _direction;                            /* +104 */
    igVec3f _viewUpVector;                         /* +116 */
    igVec3f _viewLeftVector;                       /* +128 */
    igVec3f _sceneUpVector;                        /* +140 */
    long long _drawTime;                           /* +152 */
    igVec3f _selectedCenter;                       /* +160 */
    float _selectedLength;                         /* +172 */
    IG_OBJECT_DEFINE(igViewModel)
    static igMetaField *k_viewMatrix;
    static igMetaField *k_ratio;
    static igMetaField *k_hfov;
    static igMetaField *k_nearPlane;
    static igMetaField *k_farPlane;
    static igMetaField *k_position;
    static igMetaField *k_direction;
    static igMetaField *k_viewUpVector;
    static igMetaField *k_viewLeftVector;
    static igMetaField *k_sceneUpVector;
    static igMetaField *k_drawTime;
    static igMetaField *k_selectedCenter;
    static igMetaField *k_selectedLength;
};
}
}

#endif
