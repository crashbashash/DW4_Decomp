#ifndef DW4_CORE_IGPLUGINREPOSITORYLIST_H
#define DW4_CORE_IGPLUGINREPOSITORYLIST_H

#include "dw4/core/igTObjectList.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igPluginRepository.h"

namespace Gap {
namespace Core {
/* 20 bytes */
class igPluginRepositoryList : public Core::igTObjectList<igPluginRepository> {
public:
    IG_OBJECT_DEFINE(igPluginRepositoryList)
};
}
}

#endif
