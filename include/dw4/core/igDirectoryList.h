#ifndef DW4_CORE_IGDIRECTORYLIST_H
#define DW4_CORE_IGDIRECTORYLIST_H

#include "dw4/core/igTObjectList.h"
#include "dw4/core/igObjectMacros.h"

namespace Gap {
namespace Core {
/* 20 bytes */
class igDirectoryList : public Core::igTObjectList<igDirectory> {
public:
    IG_OBJECT_DEFINE(igDirectoryList)
};
}
}

#endif
