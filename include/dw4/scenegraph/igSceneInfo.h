#ifndef DW4_SCENEGRAPH_IGSCENEINFO_H
#define DW4_SCENEGRAPH_IGSCENEINFO_H

#include "dw4/core/igInfo.h"
#include "dw4/attrs/igTextureList.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/maths/igVec3f.h"
#include "dw4/scenegraph/igGraphPathList.h"
#include "dw4/scenegraph/igNode.h"
#include "dw4/scenegraph/igNodeList.h"

namespace Gap {
namespace Sg {
/* The scene of a file: its graph, its textures, its cameras and the length of its animation. 64 bytes. */
class igSceneInfo : public igInfo {
public:
    igSmartPointer<igNode> _sceneGraph;            /* +20 */
    igSmartPointer<igTextureList> _textures;       /* +24 */
    igSmartPointer<igGraphPathList> _cameras;      /* +28 */
    long long _animationBegin;                     /* +32 */
    long long _animationEnd;                       /* +40 */
    igVec3f _upVector;                             /* +48 */
    igSmartPointer<igNodeList> _sceneGraphList;    /* +60 */
    IG_OBJECT_DEFINE(igSceneInfo)
    static igMetaField *k_sceneGraph;
    static igMetaField *k_textures;
    static igMetaField *k_cameras;
    static igMetaField *k_animationBegin;
    static igMetaField *k_animationEnd;
    static igMetaField *k_upVector;
private:
    static igMetaField *k_sceneGraphList;
public:
    inline igNode *getSceneGraph() const { return _sceneGraph; }
    inline void setAnimationBegin(long long animationBeginParam) { _animationBegin = animationBeginParam; }
    inline long long getAnimationBegin() const { return _animationBegin; }
    inline void setAnimationEnd(long long animationEndParam) { _animationEnd = animationEndParam; }
    inline long long getAnimationEnd() const { return _animationEnd; }
    virtual void *resolve(const char *key);
    void updateCameraList();
    void updateAnimationTime();
    void updateAnimationTime(igDirectory *dir);
    void setSceneGraph(igNode *sceneGraphParam);
private:
    void appendCameraPaths(igNode *node, igGraphPath *path); /* our name */
};
}
}

#endif
