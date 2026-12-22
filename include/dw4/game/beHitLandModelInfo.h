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
