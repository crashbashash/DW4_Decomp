#ifndef DW4_SCENEGRAPH_IGACTOR_H
#define DW4_SCENEGRAPH_IGACTOR_H

#include "dw4/scenegraph/igGroup.h"
#include "dw4/core/igMetaField.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/scenegraph/igAnimationDatabase.h"
#include "dw4/scenegraph/igAnimationModifierList.h"
#include "dw4/scenegraph/igAnimationSystem.h"
#include "dw4/scenegraph/igAppearance.h"
#include "dw4/scenegraph/igSg.h"
#include "dw4/maths/igMatrix44f.h"

namespace Gap {
namespace Sg {
/* A figure: draws an appearance in the pose of an animation system. 256 bytes. */
class igActor : public igGroup {
public:
    igSmartPointer<igAnimationSystem> _animationSystem; /* +32 */
    igMatrix44f *_boneMatrixCacheArray;            /* +36 */
    igMatrix44f *_blendMatrixCacheArray;           /* +40 */
    igSmartPointer<igAppearance> _appearance;      /* +44 */
    igSmartPointer<igAnimationDatabase> _animationDatabase; /* +48 */
    igSmartPointer<igAnimationModifierList> _modifierList; /* +52 */
    igMatrix44f _transform;                        /* +56 */
    bool _forceActorCacheUse;                      /* +120 */
    bool _actorCacheUsed;                          /* +121 */
    char _pad122[2];
    igMatrix44f _mvmWhenTraversed;                 /* +124 */
    igMatrix44f _inverseViewWhenTraversed;         /* +188 */
    bool _update;                                  /* +252 */
    bool _render;                                  /* +253 */
    char _pad254[2];
    IG_OBJECT_DEFINE(igActor)
protected:
    static igMetaField *k_animationSystem;
public:
    static igMetaField *k_boneMatrixCacheArray;
    static igMetaField *k_blendMatrixCacheArray;
    static igMetaField *k_appearance;
    static igMetaField *k_animationDatabase;
    static igMetaField *k_modifierList;
    static igMetaField *k_transform;
    static igMetaField *k_forceActorCacheUse;
    static igMetaField *k_actorCacheUsed;
    static igMetaField *k_mvmWhenTraversed;
    static igMetaField *k_inverseViewWhenTraversed;
    static igMetaField *k_update;
    static igMetaField *k_render;
    inline void setAppearance(igAppearance *appearanceParam) { _appearance = appearanceParam; }
    inline void setAnimationDatabase(igAnimationDatabase *animationDatabaseParam) { _animationDatabase = animationDatabaseParam; }
    inline void setModifierList(igAnimationModifierList *modifierListParam) { _modifierList = modifierListParam; }
    inline igAnimationModifierList *getModifierList() const { return _modifierList; }
    inline void setForceActorCacheUse(bool forceActorCacheUseParam) { _forceActorCacheUse = forceActorCacheUseParam; }
    inline bool getForceActorCacheUse() const { return _forceActorCacheUse; }
    inline void setActorCacheUsed(bool actorCacheUsedParam) { _actorCacheUsed = actorCacheUsedParam; }
    inline bool getActorCacheUsed() const { return _actorCacheUsed; }
    inline void setUpdate(bool updateParam) { _update = updateParam; }
    inline bool getUpdate() const { return _update; }
    inline void setRender(bool renderParam) { _render = renderParam; }
    inline bool getRender() const { return _render; }
    inline igAppearance *getAppearance() { return _appearance; }
    inline bool configured() { return _animationSystem != 0; }
    inline igAnimationSystem *getAnimationSystem() { return _animationSystem; }
    inline const igMatrix44f *getTransform() const { return (const igMatrix44f *)((const char *)this + k_transform->_offset); }
    inline virtual IG_TRAVERSAL_RETURN traverse(igCommonTraversal *trav);
    inline virtual bool isTransformable() const { return false; }
    inline igMatrix44f *getBoneMatrixCacheArray() {
        if (_actorCacheUsed) {
            return _boneMatrixCacheArray;
        }
        return _animationSystem->getBoneMatrixArray();
    }
    inline igMatrix44f *getBlendMatrixCacheArray() {
        if (_actorCacheUsed) {
            return _blendMatrixCacheArray;
        }
        return _animationSystem->getBlendMatrixArray();
    }
protected:
    void pushMatrixPalettes(igCommonTraversal *trav);
public:
    void popMatrixPalettes(igCommonTraversal *trav);
    IG_TRAVERSAL_RETURN render(igCommonTraversal *trav);
};
}
}

namespace Gap {
namespace Sg {
class igActor;
class igAnimationSystem;
}
/* The scene search library's: gives the actor another animation system. */
void setAnimationSystem(Sg::igActor *actor, Sg::igAnimationSystem *animationSystem);
}

#endif
