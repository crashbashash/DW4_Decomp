#ifndef DW4_CORE_IGNAMEDOBJECTLIST_H
#define DW4_CORE_IGNAMEDOBJECTLIST_H

#include "dw4/core/igTObjectList.h"
#include "dw4/core/igNamedObject.h"
#include "dw4/core/igObjectMacros.h"

namespace Gap {
namespace Core {
/* 20 bytes */
class igNamedObjectList : public Core::igTObjectList<igNamedObject> {
public:
    IG_OBJECT_DEFINE(igNamedObjectList)
};
}
}

#endif
