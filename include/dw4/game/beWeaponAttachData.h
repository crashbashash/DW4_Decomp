#ifndef DW4_GAME_BEWEAPONATTACHDATA_H
#define DW4_GAME_BEWEAPONATTACHDATA_H

#include "dw4/core/igObject.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/game/igAppearanceListList.h"

namespace Gap {
namespace Bec {
/* What has been put on one player's figure, to take it off again. 16 bytes. */
class beWeaponAttachData : public igObject {
public:
    igSmartPointer<Gap::Bec::igModelViewMatrixBoneSelectList> _boneSelectList; /* +8 */
    igSmartPointer<igAppearanceListList> _appearanceListList; /* +12 */
    IG_OBJECT_DEFINE(beWeaponAttachData)
    static igMetaField *k_boneSelectList;
    static igMetaField *k_appearanceListList;
};
}
}

#endif
