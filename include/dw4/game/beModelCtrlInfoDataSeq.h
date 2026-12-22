#ifndef DW4_GAME_BEMODELCTRLINFODATASEQ_H
#define DW4_GAME_BEMODELCTRLINFODATASEQ_H

#include "dw4/game/beBaseInfoData.h"
#include "dw4/core/igNamedObjectList.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igSmartPointer.h"

namespace Gap {
namespace Bec {
/* The sequences of a kind of model. 20 bytes. */
class beModelCtrlInfoDataSeq : public beBaseInfoData {
public:
    igSmartPointer<igNamedObjectList> _dataList;   /* +16 */
    IG_OBJECT_DEFINE(beModelCtrlInfoDataSeq)
private:
    static igMetaField *k_name;
public:
    static igMetaField *k_dataList;
};
}
}

#endif
