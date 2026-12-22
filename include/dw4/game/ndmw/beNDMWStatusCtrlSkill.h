#ifndef DW4_GAME_NDMW_BENDMWSTATUSCTRLSKILL_H
#define DW4_GAME_NDMW_BENDMWSTATUSCTRLSKILL_H

#include "dw4/game/ndmw/beNDMWListCtrl.h"
#include "dw4/core/igIntList.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/game/ndmw/beNDMWShinkaCtrl.h"

namespace Gap {
namespace Bec {
/* What a player can do: the Digimon he has been, his skill points and his techniques. 108 bytes. */
class beNDMWStatusCtrlSkill : public beNDMWListCtrl {
public:
    int _skillMenu;                                /* +96 */
    igSmartPointer<beNDMWShinkaCtrl> _shinkaCtrl;  /* +100 */
    igSmartPointer<igIntList> _skillList;          /* +104 */
    IG_OBJECT_DEFINE(beNDMWStatusCtrlSkill)
private:
    static igMetaField *k_skillMenu;
public:
    static igMetaField *k_shinkaCtrl;
    static igMetaField *k_skillList;
    virtual void update();
    void refreshText(int refreshRows, int refreshDescription);
};
}
}

#endif
