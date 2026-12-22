#ifndef DW4_GAME_BEMODELCTRLSCEFFECT_H
#define DW4_GAME_BEMODELCTRLSCEFFECT_H

#include "dw4/game/beModelCtrlSubComBase.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igStringRef.h"
#include "dw4/maths/igVec3f.h"

namespace Gap {
namespace Bec {
/* An effect that starts beside a model, at its frame of the sequence. 60 bytes. */
class beModelCtrlSCEffect : public beModelCtrlSubComBase {
public:
    int _geneRamNo;                                /* +20 */
    igStringRef _modelName;                        /* +24 */
    igStringRef _seqName;                          /* +28 */
    igVec3f _offset;                               /* +32 */
    igVec3f _rotation;                             /* +44 */
    bool _isSeqDead;                               /* +56 */
    bool _isPositionLock;                          /* +57 */
    char _pad58[2];
    IG_OBJECT_DEFINE(beModelCtrlSCEffect)
    static igMetaField *k_geneRamNo;
    static igMetaField *k_modelName;
    static igMetaField *k_seqName;
    static igMetaField *k_offset;
    static igMetaField *k_rotation;
    static igMetaField *k_isSeqDead;
    static igMetaField *k_isPositionLock;
    virtual bool start(beBaseInfoRam *ram, int frames);
    virtual void stop(beBaseInfoRam *ram);
    inline void setModelName(const char *modelNameParam) { _modelName = modelNameParam; }
    inline void setSeqName(const char *seqNameParam) { _seqName = seqNameParam; }
};
}
}

#endif
