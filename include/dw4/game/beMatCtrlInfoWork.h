#ifndef DW4_GAME_BEMATCTRLINFOWORK_H
#define DW4_GAME_BEMATCTRLINFOWORK_H

#include "dw4/core/igObject.h"
#include "dw4/core/igBoolList.h"
#include "dw4/core/igIntListList.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igSmartPointer.h"

namespace Gap {
namespace Bec {
/* Who stands in which area, now and a frame ago, and which areas are switched off. 16 bytes. */
class beMatCtrlInfoWork : public igObject {
public:
    igSmartPointer<igBoolList> _runFlagList;       /* +8 */
    igSmartPointer<igIntListList> _matOnPlLists;   /* +12 */
    IG_OBJECT_DEFINE(beMatCtrlInfoWork)
private:
    static igMetaField *k_runFlagList;
public:
    static igMetaField *k_matOnPlLists;
};
}
}

#endif
