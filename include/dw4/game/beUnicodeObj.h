#ifndef DW4_GAME_BEUNICODEOBJ_H
#define DW4_GAME_BEUNICODEOBJ_H

#include "dw4/core/igNamedObject.h"
#include "dw4/core/igObjectMacros.h"

namespace Gap {
namespace Bec {
/* A text in UTF-16, as names are kept and the font draws them. 16 bytes. */
class beUnicodeObj : public igNamedObject {
public:
    unsigned short *_buffer;                       /* +12 */
    IG_OBJECT_DEFINE(beUnicodeObj)
    virtual void userRelease();
    void allocateBuffer(int length);
private:
    static igMetaField *k_buffer;
};
}
}

#endif
