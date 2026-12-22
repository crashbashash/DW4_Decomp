#ifndef DW4_SCENEGRAPH_IGANIMATIONMODIFIER_H
#define DW4_SCENEGRAPH_IGANIMATIONMODIFIER_H

#include "dw4/core/igObject.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/scenegraph/igTransform.h"

namespace Gap {
namespace Sg {
/* Moves one bone by a transform of its own, before, after or in place of its animation. 20 bytes. */
class igAnimationModifier : public igObject {
public:
    enum ModifierType { kPre, kPost, kOverride, kOverrideOrientation };
    int _boneIndex;                                /* +8 */
    igSmartPointer<igTransform> _transform;        /* +12 */
    ModifierType _type;                            /* +16 */
    IG_OBJECT_DEFINE(igAnimationModifier)
    static igMetaEnum *getModifierTypeMetaEnum();
private:
    static igMetaEnum *ModifierType_Meta;
protected:
    static igMetaField *k_boneIndex;
public:
    static igMetaField *k_transform;
    static igMetaField *k_type;
    inline void setBoneIndex(int boneIndexParam) { _boneIndex = boneIndexParam; }
    inline int getBoneIndex() const { return _boneIndex; }
    inline void setTransform(igTransform *transformParam) { _transform = transformParam; }
    inline igTransform *getTransform() const { return _transform; }
    inline void setType(ModifierType typeParam) { _type = typeParam; }
    inline ModifierType getType() const { return _type; }
};
}
}

#endif
