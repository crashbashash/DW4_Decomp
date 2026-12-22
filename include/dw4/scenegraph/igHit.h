#ifndef DW4_IGHIT_H
#define DW4_IGHIT_H
#include "dw4/maths/igVec3f.h"

struct igMatrix44f;
namespace Gap {
namespace Sg { class igProbe; class igNodeList; }
namespace Math { class igRay; }
}

/* What an intersection traversal hands its hit function (Alchemy's igSg/igIntersectTraversal.h). */
class igHit {
public:
    int _type;
    Gap::Sg::igProbe *_probe;
    Gap::Sg::igNodeList *_path;
    const igMatrix44f *_modelMat;
    Gap::Math::igRay *_ray;
    float _len;
    igVec3f _pos;                                                                          /* in the world */
    igVec3f _geomPos;                                                                      /* in the geometry */
    igVec3f _normal;
    int _attrIndex;
    int _primIndex;
    int _polyIndex;
};

#endif
