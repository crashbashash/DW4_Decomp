#ifndef DW4_GAME_BEMODELCTRLHITBOX_H
#define DW4_GAME_BEMODELCTRLHITBOX_H

#include "dw4/core/igNamedObject.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/maths/igVec3f.h"

namespace Gap {
namespace Bec {
/* Command of a sequence: a box that hits what it touches, for some frames. 48 bytes. */
class beModelCtrlHITBOX : public igNamedObject {
public:
    int _kind;                                     /* +12 */
    float _start;                                  /* +16 */
    float _length;                                 /* +20 */
    igVec3f _offset;                               /* +24 */
    igVec3f _boxSize;                              /* +36 */
    IG_OBJECT_DEFINE(beModelCtrlHITBOX)
private:
    static igMetaField *k_kind;
public:
    static igMetaField *k_start;
    static igMetaField *k_length;
    static igMetaField *k_offset;
    static igMetaField *k_boxSize;
};
}
}

#endif
