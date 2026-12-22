#ifndef DW4_SCENEGRAPH_IGANIMATIONCOMBINER_H
#define DW4_SCENEGRAPH_IGANIMATIONCOMBINER_H

#include "dw4/scenegraph/igAnimationSystem.h"
#include "dw4/core/igIntList.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/scenegraph/igAnimationCombinerBoneInfoListList.h"
#include "dw4/scenegraph/igAnimationState.h"
#include "dw4/scenegraph/igAnimationStateList.h"

class igVec4f;
struct igMatrix44f;

namespace Gap {
namespace Sg {
/* Makes one pose from the animations that play at the same time: the states with their priorities and blends, bone by
 * bone. 96 bytes. */
class igAnimationCombiner : public igAnimationSystem {
public:
    long long _animationStateTime;                 /* +16 */
    long long _lastCleanStatesTime;                /* +24 */
    long long _cleanStatesTimeThreshold;           /* +32 */
    long long _cleanStatesTransitionMargin;        /* +40 */
    igSmartPointer<igAnimationCombinerBoneInfoListList> _boneInfoListList; /* +48 */
    igSmartPointer<igIntList> _boneInfoListBase;   /* +52 */
    igSmartPointer<igAnimationStateList> _animationStateList; /* +56 */
    igVec4f *_resultQuaternionArray;               /* +60 */
    igMatrix44f *_animationCacheMatrixArray;       /* +64 */
    char _pad68[4];
    long long _cacheTime;                          /* +72 */
    bool _cacheValid;                              /* +80 */
    bool _hierarchyUpdated;                        /* +81 */
    char _pad82[2];
    igMatrix44f *_boneMatrixArray;                 /* +84 */
    igMatrix44f *_blendMatrixArray;                /* +88 */
    char _pad92[4];
    IG_OBJECT_DEFINE(igAnimationCombiner)
private:
    static igMetaField *k_animationStateTime;
public:
    static igMetaField *k_lastCleanStatesTime;
    static igMetaField *k_cleanStatesTimeThreshold;
    static igMetaField *k_cleanStatesTransitionMargin;
protected:
    static igMetaField *k_boneInfoListList;
public:
    static igMetaField *k_boneInfoListBase;
    static igMetaField *k_animationStateList;
    static igMetaField *k_resultQuaternionArray;
    static igMetaField *k_animationCacheMatrixArray;
    static igMetaField *k_cacheTime;
    static igMetaField *k_cacheValid;
    static igMetaField *k_hierarchyUpdated;
    static igMetaField *k_boneMatrixArray;
    static igMetaField *k_blendMatrixArray;
    inline void setCacheTime(long long cacheTimeParam) { _cacheTime = cacheTimeParam; }
    inline long long getCacheTime() const { return _cacheTime; }
    inline void setAnimationStateTime(long long animationStateTimeParam) { _animationStateTime = animationStateTimeParam; }
    inline void setCleanStatesTimeThreshold(long long cleanStatesTimeThresholdParam) { _cleanStatesTimeThreshold = cleanStatesTimeThresholdParam; }
    inline long long getCleanStatesTimeThreshold() const { return _cleanStatesTimeThreshold; }
    inline void setCleanStatesTransitionMargin(long long cleanStatesTransitionMarginParam) { _cleanStatesTransitionMargin = cleanStatesTransitionMarginParam; }
    inline long long getCleanStatesTransitionMargin() const { return _cleanStatesTransitionMargin; }
    virtual void postFileRead();
    virtual void userRelease();
    virtual igMatrix44f *update(igTraversal *traversal, igActor *actor);
    virtual bool configured() const;
    inline virtual bool getHierarchyUpdated() const { return _hierarchyUpdated; }
    inline virtual void setHierarchyUpdated(bool flag) { _hierarchyUpdated = flag; }
    inline virtual igMatrix44f *getBoneMatrixArray() { return _boneMatrixArray; }
    inline virtual igMatrix44f *getBoneMatrix(unsigned int index) { return &_boneMatrixArray[index]; }
    inline virtual igMatrix44f *getBlendMatrixArray() { return _blendMatrixArray; }
    inline virtual igMatrix44f *getBlendMatrix(unsigned int index) { return &_blendMatrixArray[index]; }
    int updateAnimStates(long long time);
    long long getAnimationStateTime();
    inline void setCacheValid(bool cacheValidParam) { _cacheValid = cacheValidParam; }
    igAnimationState *determineBase(igAnimationState *state, igAnimationTransitionDefinition **definition);
    inline int getBoneListBase(int bone) { return _boneInfoListBase->get(bone); }
    inline void setBoneListBase(int bone, int baseIndex) { _boneInfoListBase->set(bone, baseIndex); setCacheValid(false); }
    void recomputeBoneListBases();
    void addBoneInfo(igAnimationCombinerBoneInfo *cbi, int bone);
    bool endCycleMatchTarget(igAnimationState *target);
    bool add(igAnimation *animation, igAnimationState::CombineMode combineMode, igAnimationState::TransitionMode transitionMode, igAnimationState::Status status);
    bool add(igAnimation *animation, igAnimationState::CombineMode combineMode, igAnimationState::TransitionMode transitionMode, igAnimationState::Status status, const int *priorities, bool priorityPerBone);
    bool add(igAnimation *animation, igAnimationState::CombineMode combineMode, igAnimationState::TransitionMode transitionMode, igAnimationState::Status status, const int *priorities, bool priorityPerBone, igAnimationBinding *binding);
    bool add(igAnimation *animation, igAnimationState::CombineMode combineMode, igAnimationState::TransitionMode transitionMode, igAnimationState::Status status, const int *priorities, bool priorityPerBone, long long blendDuration, float startRatio, float endRatio, long long animationStartTime);
    bool remove(igAnimationState *removalState);
    bool removeAll();
    bool addPausedFromCacheMatrix(igAnimationCombiner *srcCmb);
protected:
    void cleanStates();
public:
    void finishAllBaseStates(igAnimationState *target);
    static void userRegister();
    static void userUnregister();
private:
    static void arkRegisterUser();
public:
    static void _classDestructor();
    static igSmartPointer<igAnimationCombinerBoneInfoPool> boneInfoPool;
    static igSmartPointer<igAnimationStatePool> statePool;
    static igSmartPointer<igAnimation> pausedDummyAnim;
};
}
}

#endif
