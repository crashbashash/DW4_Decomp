#ifndef DW4_GFX_IGEXTERNALIMAGEENTRY_H
#define DW4_GFX_IGEXTERNALIMAGEENTRY_H

#include "dw4/core/igExternalDirEntry.h"
#include "dw4/core/igCore.h"
#include "dw4/core/igObjectMacros.h"

namespace Gap {
namespace Gfx {
/* A reference to an image file outside the .igb file. 44 bytes. */
class igExternalImageEntry : public igExternalDirEntry {
public:
    IG_OBJECT_DEFINE(igExternalImageEntry)
    virtual bool load(Core::igResolveFunction *userFunction);
    bool loadWork(igImage *image);
    virtual void initDefaults();
};
}
}

#endif
