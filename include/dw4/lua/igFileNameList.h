#ifndef DW4_LUA_IGFILENAMELIST_H
#define DW4_LUA_IGFILENAMELIST_H

#include "dw4/core/igTObjectList.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/lua/igFileName.h"

namespace Gap {
/* 20 bytes */
class igFileNameList : public Core::igTObjectList<igFileName> {
public:
    IG_OBJECT_DEFINE(igFileNameList)
};
}

#endif
