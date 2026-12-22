#ifndef DW4_SCENEGRAPH_IGANIMATIONBINDING_H
#define DW4_SCENEGRAPH_IGANIMATIONBINDING_H

#include "dw4/core/igObject.h"
#include "dw4/core/igBitMask.h"
#include "dw4/core/igIntList.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/scenegraph/igAnimationHierarchy.h"

namespace Gap {
namespace Sg {
/* Which track of an animation moves which bone of a hierarchy. 28 bytes. */
class igAnimationBinding : public igObject {
public:
    igSmartPointer<igAnimationHierarchy> _hierarchy; /* +8 */
    int *_boneTrackIdxArray;                       /* +12 */
    int _bindCount;                                /* +16 */
    igSmartPointer<igIntList> _chainSwapList;      /* +20 */
    igSmartPointer<igBitMask> _reflectTrack;       /* +24 */
    IG_OBJECT_DEFINE(igAnimationBinding)
protected:
    static igMetaField *k_hierarchy;
public:
    static igMetaField *k_boneTrackIdxArray;
    static igMetaField *k_bindCount;
    static igMetaField *k_chainSwapList;
    static igMetaField *k_reflectTrack;
    inline const int *getBoneTrackIdxArray() const { return _boneTrackIdxArray; }
    inline void setBindCount(int bindCountParam) { _bindCount = bindCountParam; }
    inline int getBindCount() const { return _bindCount; }
    inline const igIntList *getChainSwapList() const { return _chainSwapList; }
    inline void setReflectTrack(igBitMask *reflectTrackParam) { _reflectTrack = reflectTrackParam; }
    inline igBitMask *getReflectTrack() const { return _reflectTrack; }
    bool configure(igAnimationHierarchy *hierarchy);
    inline bool configured() const { if (_hierarchy) { return true; } return false; }
    inline int getBoneTrackIndex(int bone) const { return _boneTrackIdxArray[bone]; }
    inline bool isReflected() const { if (_reflectTrack) { return true; } return false; }
    inline igAnimationHierarchy *getHierarchy() const { return _hierarchy; }
    inline void setBoneTrackIndex(int bone, int trackIndex) { _boneTrackIdxArray[bone] = trackIndex; }
    int getBoneReflectionType(int boneIndex) const;
};
}
}

#endif
