#ifndef DW4_SCENEGRAPH_IGANIMATIONCOMBINERBONEINFO_H
#define DW4_SCENEGRAPH_IGANIMATIONCOMBINERBONEINFO_H

#include "dw4/core/igObject.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/maths/igVec3f.h"
#include "dw4/maths/igVec4f.h"
#include "dw4/scenegraph/igAnimationState.h"
#include "dw4/scenegraph/igTransformSource.h"

namespace Gap {
namespace Sg {
/* What one animation state does to one bone: the source of its motion, its priority and its last value. 60 bytes. */
class igAnimationCombinerBoneInfo : public igObject {
public:
    int _lastKeyframe;                             /* +8 */
    igSmartPointer<igAnimationState> _animationState; /* +12 */
    igSmartPointer<igTransformSource> _transformSource; /* +16 */
    igVec4f _constantQuaternion;                   /* +20 */
    igVec3f _constantTranslation;                  /* +36 */
    int _priority;                                 /* +48 */
    bool _useAnimationTranslation;                 /* +52 */
    char _pad53[3];
    int _reflect;                                  /* +56 */
    IG_OBJECT_DEFINE(igAnimationCombinerBoneInfo)
    static igMetaField *k_lastKeyframe;
protected:
    static igMetaField *k_animationState;
public:
    static igMetaField *k_transformSource;
    static igMetaField *k_constantQuaternion;
    static igMetaField *k_constantTranslation;
    static igMetaField *k_priority;
    static igMetaField *k_useAnimationTranslation;
    static igMetaField *k_reflect;
    inline void setAnimationState(igAnimationState *animationStateParam) { _animationState = animationStateParam; }
    inline void setTransformSource(igTransformSource *transformSourceParam) { _transformSource = transformSourceParam; }
    inline const igTransformSource *getTransformSource() const { return _transformSource; }
    inline void setPriority(int priorityParam) { _priority = priorityParam; }
    inline int getPriority() const { return _priority; }
    inline void setLastKeyframe(int lastKeyframeParam) { _lastKeyframe = lastKeyframeParam; }
    inline int getLastKeyframe() const { return _lastKeyframe; }
    inline void setReflect(int reflectParam) { _reflect = reflectParam; }
    inline int getReflect() const { return _reflect; }
    inline igAnimationState *getAnimationState() { return _animationState; }
    inline void reset() {
        _animationState = (igAnimationState *)0;
        _transformSource = (igTransformSource *)0;
        _constantQuaternion.set(0.0f, 0.0f, 0.0f, 0.0f);
        _constantTranslation.set(0.0f, 0.0f, 0.0f);
        _priority = 0;
        _useAnimationTranslation = 0;
        _lastKeyframe = 1;
        _reflect = -1;
    }
    inline void configure(igAnimationState *animationState, igTransformSource *transformSource, int priority, bool useAnimationTranslation) {
        _animationState = animationState;
        _transformSource = transformSource;
        _priority = priority;
        _useAnimationTranslation = useAnimationTranslation;
    }
    inline void configure(igAnimationState *animationState, const igVec4f *constantQuaternion, const igVec3f *constantTranslation, int priority) {
        _animationState = animationState;
        _constantQuaternion = *constantQuaternion;
        _constantTranslation = *constantTranslation;
        _priority = priority;
    }
    inline void setConstantTranslation(const igVec3f *translation) { _constantTranslation = *translation; }
    inline void setConstantTranslation(float tx, float ty, float tz) {
        _constantTranslation[0] = tx;
        _constantTranslation[1] = ty;
        _constantTranslation[2] = tz;
    }
};
}
}

#endif
