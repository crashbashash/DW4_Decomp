#ifndef DW4_CORE_IGLIBRARYLIST_H
#define DW4_CORE_IGLIBRARYLIST_H

#include "dw4/core/igTObjectList.h"
#include "dw4/core/igLibrary.h"
#include "dw4/core/igObjectMacros.h"

namespace Gap {
namespace Core {
/* 20 bytes */
class igLibraryList : public Core::igTObjectList<igLibrary> {
public:
    IG_OBJECT_DEFINE(igLibraryList)
};
}
}

#endif
