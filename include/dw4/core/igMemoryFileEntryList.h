#ifndef DW4_CORE_IGMEMORYFILEENTRYLIST_H
#define DW4_CORE_IGMEMORYFILEENTRYLIST_H

#include "dw4/core/igTObjectList.h"
#include "dw4/core/igMemoryFileEntry.h"
#include "dw4/core/igObjectMacros.h"

namespace Gap {
namespace Core {
/* 20 bytes */
class igMemoryFileEntryList : public Core::igTObjectList<igMemoryFileEntry> {
public:
    IG_OBJECT_DEFINE(igMemoryFileEntryList)
};
}
}

#endif
