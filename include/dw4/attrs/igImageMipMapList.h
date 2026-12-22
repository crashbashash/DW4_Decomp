#ifndef DW4_ATTRS_IGIMAGEMIPMAPLIST_H
#define DW4_ATTRS_IGIMAGEMIPMAPLIST_H

#include "dw4/core/igTObjectList.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/gfx/igImage.h"

namespace Gap {
namespace Attrs {
/* 20 bytes */
class igImageMipMapList : public Core::igTObjectList<igImage> {
public:
    IG_OBJECT_DEFINE(igImageMipMapList)
};
}
}

#endif
