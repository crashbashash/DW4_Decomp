#ifndef DW4_GAME_BESELECTCTRLINFORAMDATA_H
#define DW4_GAME_BESELECTCTRLINFORAMDATA_H

#include "dw4/game/beBaseInfoData.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/game/beSelectCtrlInfoWork.h"

namespace Gap {
namespace Bec {
/* One cursor: how many answers there are, whether they stand beside or below each other, and which is chosen.
 * 32 bytes. */
class beSelectCtrlInfoRamData : public beBaseInfoData {
public:
    bool _isTateSelect;                            /* +16 */
    char _pad17[3];
    int _maxSelect;                                /* +20 */
    int _selectNo;                                 /* +24 */
    igSmartPointer<beSelectCtrlInfoWork> _work;    /* +28 */
    IG_OBJECT_DEFINE(beSelectCtrlInfoRamData)
private:
    static igMetaField *k_name;
public:
    static igMetaField *k_isTateSelect;
    static igMetaField *k_maxSelect;
    static igMetaField *k_selectNo;
    static igMetaField *k_work;
};
}
}

#endif
