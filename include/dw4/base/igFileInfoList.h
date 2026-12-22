#ifndef DW4_BASE_IGFILEINFOLIST_H
#define DW4_BASE_IGFILEINFOLIST_H

#include "dw4/core/igTObjectList.h"
#include "dw4/core/igObjectMacros.h"

namespace Gap {
namespace Opt {
/* 20 bytes */
class igFileInfoList : public Core::igTObjectList<igFileInfo> {
public:
    IG_OBJECT_DEFINE(igFileInfoList)
};
}
}

#endif
