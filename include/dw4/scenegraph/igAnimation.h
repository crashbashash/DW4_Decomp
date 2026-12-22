#ifndef DW4_SCENEGRAPH_IGANIMATION_H
#define DW4_SCENEGRAPH_IGANIMATION_H

#include "dw4/core/igNamedObject.h"
#include "dw4/core/igBitMask.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/scenegraph/igAnimationBinding.h"
#include "dw4/scenegraph/igAnimationBindingList.h"
#include "dw4/scenegraph/igAnimationTrack.h"
#include "dw4/scenegraph/igAnimationTrackList.h"
#include "dw4/scenegraph/igAnimationTransitionDefinitionList.h"

namespace Gap {
namespace Sg {
/* A motion for a skeleton: a track for each bone it moves, its length, and how it blends into others. 64 bytes. */
class igAnimation : public igNamedObject {
public:
    int _priority;                                 /* +12 */
    igSmartPointer<igAnimationBindingList> _bindingList; /* +16 */
    igSmartPointer<igAnimationTrackList> _trackList; /* +20 */
    igSmartPointer<igAnimationTransitionDefinitionList> _transitionList; /* +24 */
    char _pad28[4];
    long long _keyFrameTimeOffset;                 /* +32 */
    long long _startTime;                          /* +40 */
    long long _duration;                           /* +48 */
    igSmartPointer<igBitMask> _useAnimationTransBoolArray; /* +56 */
    char _pad60[4];
    IG_OBJECT_DEFINE(igAnimation)
private:
    static igMetaField *k_priority;
public:
    static igMetaField *k_bindingList;
    static igMetaField *k_trackList;
    static igMetaField *k_transitionList;
    static igMetaField *k_keyFrameTimeOffset;
    static igMetaField *k_startTime;
    static igMetaField *k_duration;
    static igMetaField *k_useAnimationTransBoolArray;
    inline void setPriority(int priorityParam) { _priority = priorityParam; }
    inline int getPriority() const { return _priority; }
    inline igAnimationBindingList *getBindingList() const { return _bindingList; }
    inline igAnimationTrackList *getTrackList() const { return _trackList; }
    inline igAnimationTransitionDefinitionList *getTransitionList() const { return _transitionList; }
    inline void setKeyFrameTimeOffset(long long keyFrameTimeOffsetParam) { _keyFrameTimeOffset = keyFrameTimeOffsetParam; }
    inline long long getKeyFrameTimeOffset() const { return _keyFrameTimeOffset; }
    inline void setStartTime(long long startTimeParam) { _startTime = startTimeParam; }
    inline long long getStartTime() const { return _startTime; }
    inline void setDuration(long long durationParam) { _duration = durationParam; }
    inline long long getDuration() const { return _duration; }
    inline void setUseAnimationTransBoolArray(igBitMask *useAnimationTransBoolArrayParam) { _useAnimationTransBoolArray = useAnimationTransBoolArrayParam; }
    inline igBitMask *getUseAnimationTransBoolArray() const { return _useAnimationTransBoolArray; }
    int bind(igAnimationHierarchy *hierarchy, igAnimationBinding *&bindRet);
    int createAndAppendNewBinding(igAnimationHierarchy *hierarchy, igAnimationBinding *&bindRet);
    int getTrackIndex(const char *name);
    int getBinding(const igAnimationHierarchy *hierarchy, igAnimationBinding *&bind) const;
    inline bool getUseAnimationTranslationBool(int track) {
        if (_useAnimationTransBoolArray) {
            return _useAnimationTransBoolArray->getBit((unsigned int)track);
        }
        return false;
    }
    inline igAnimationTrack *getAnimationTrack(int trackIdx) const { return _trackList->get(trackIdx); }
    inline igAnimationTrack *getAnimationTrack(const igAnimationBinding *ab, int bone) const {
        igAnimationTrack *at = 0;
        int trackIdx = ab->getBoneTrackIndex(bone);
        if (trackIdx != -1) {
            at = getAnimationTrack(trackIdx);
        }
        return at;
    }
};
}
}

#endif
