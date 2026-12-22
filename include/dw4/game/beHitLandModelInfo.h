#ifndef DW4_GAME_BEHITLANDMODELINFO_H
#define DW4_GAME_BEHITLANDMODELINFO_H

#include "dw4/game/beBaseInfo.h"
#include "dw4/core/igObjectList.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/scenegraph/igSwitch.h"

namespace Gap {
namespace Bec {
/* Some walls or floors of a stage. Each named piece can be switched on and off, as doors are. 44 bytes. */
class beHitLandModelInfo : public beBaseInfo {
public:
    /* _kind and beHitLandModelOrder::_kind: what a model is hit as, and what an order looks for. The names are the original's,
     * from the GameCube program. */
    enum KIND {
        NOKIND = 0,
        LAND = 0x001,
        WALL = 0x002,
        PCWALL = 0x004,          /* only players ask for it */
        ENEWALL = 0x008,         /* only enemies ask for it */
        IS_CHRMDL = 0x400,       /* a model's own: the parts are beCopyTransforms, whose boxes move with their source */
        CANYON = 0x800,          /* an order with it leaves out the models with it: shots fly over the edge of a pit */
        IN_BOX = 0x1000,         /* what checkWallFull asks for */
        CHKTYPE_LW_MASK = 0x1FF
    };
    igSmartPointer<igObjectList> _nameList;        /* +28 */
    igSmartPointer<igSwitch> _switchgraph;         /* +32 */
    igSmartPointer<igSwitch> _checkSwitch;         /* +36 */
    int _kind;                                     /* +40 */
    IG_OBJECT_DEFINE(beHitLandModelInfo)
    static igMetaField *k_switchgraph;
    static igMetaField *k_checkSwitch;
    static igMetaField *k_nameList;
    static igMetaField *k_kind;
};
}
}

#endif
