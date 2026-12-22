#ifndef DW4_GFX_IGIMAGEUTILS_H
#define DW4_GFX_IGIMAGEUTILS_H

#include "dw4/core/igObject.h"
#include "dw4/core/igObjectMacros.h"

namespace Gap {
namespace Gfx {
/* The base of the image helpers, with functions for file names. 8 bytes. */
class igImageUtils : public igObject {
public:
    IG_ABSTRACT_OBJECT_DEFINE(igImageUtils)
    static const char *getExt(const char *fName);
    static inline const char *getExtNoDot(const char *fName) { const char *ext = getExt(fName); return ext ? ext + 1 : ext; }
    static const char *getFileName(const char *fName);
};
}
}

#endif
