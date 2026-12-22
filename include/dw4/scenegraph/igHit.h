#ifndef DW4_IGHIT_H
#define DW4_IGHIT_H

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
