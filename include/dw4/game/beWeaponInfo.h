#ifndef DW4_GAME_BEWEAPONINFO_H
#define DW4_GAME_BEWEAPONINFO_H

#include "dw4/game/beBaseInfo.h"
#include "dw4/core/igNamedObjectList.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/game/beWeaponSeqDataList.h"
#include "dw4/scenegraph/igNodeList.h"

namespace Gap {
namespace Bec {
/* A weapon: its models, the bones they belong to, and the sequences that change while it is held. 40 bytes. */
class beWeaponInfo : public beBaseInfo {
public:
    igSmartPointer<igNodeList> _nodeList;          /* +28 */
    igSmartPointer<igNamedObjectList> _boneNameList; /* +32 */
    igSmartPointer<beWeaponSeqDataList> _seqDataList; /* +36 */
    IG_OBJECT_DEFINE(beWeaponInfo)
    static igMetaField *k_nodeList;
    static igMetaField *k_boneNameList;
    static igMetaField *k_seqDataList;
};
}
}

#endif
