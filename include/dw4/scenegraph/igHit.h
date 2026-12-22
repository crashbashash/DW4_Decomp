#ifndef DW4_IGHIT_H
#define DW4_IGHIT_H

/* What an intersection traversal hands its hit function (Alchemy's igSg/igIntersectTraversal.h). */
class igHit {
public:
    int _type;
    Gap::Sg::igProbe *_probe;
    Gap::Sg::igNodeList *_path;
    const igMatrix44f *_modelMat;
    ::igRay *_ray;
    float _len;
};

#endif
