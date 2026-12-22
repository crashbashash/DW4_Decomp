#ifndef DW4_MOVIE_IGTEXTUREBINDATTRLIST_H
#define DW4_MOVIE_IGTEXTUREBINDATTRLIST_H

#include "dw4/core/igTObjectList.h"
#include "dw4/attrs/igTextureBindAttr.h"
#include "dw4/core/igObjectMacros.h"

namespace Gap {
/* 20 bytes */
class igTextureBindAttrList : public Core::igTObjectList<igTextureBindAttr> {
public:
    IG_OBJECT_DEFINE(igTextureBindAttrList)
};
}

#endif
