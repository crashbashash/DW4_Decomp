#ifndef DW4_GFX_IGPSX2CLUT_H
#define DW4_GFX_IGPSX2CLUT_H

#include "dw4/gfx/igClut.h"
#include "dw4/core/igObjectMacros.h"

namespace Gap {
namespace Gfx {
/* A colour table with its handle in the visual context. 40 bytes. */
class igPsx2Clut : public igClut {
public:
    int _id;                                       /* +32 */
    int _refCount_;                                /* +36 */
    IG_OBJECT_DEFINE(igPsx2Clut)
private:
    static igMetaField *k_id;
    static igMetaField *k_refCount;
};
}
}

#endif
