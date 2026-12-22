#ifndef DW4_GAME_BEFILECHKOBJ_H
#define DW4_GAME_BEFILECHKOBJ_H

#include "dw4/core/igObject.h"
#include "dw4/core/igFile.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igSmartPointer.h"

namespace Gap {
namespace Bec {
/* Tells whether a file exists. 12 bytes. */
class beFileChkObj : public igObject {
public:
    igSmartPointer<igFile> _fd;                    /* +8 */
    IG_OBJECT_DEFINE(beFileChkObj)
private:
    static igMetaField *k_fd;
public:
    bool fileExists(const char *fileName);
};
}
}

#endif
