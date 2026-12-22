#ifndef DW4_GAME_BESOUNDINFO_H
#define DW4_GAME_BESOUNDINFO_H

#include "dw4/game/beBaseInfo.h"
#include "dw4/core/igNamedObjectList.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/core/igStringRef.h"

namespace Gap {
namespace Bec {
/* The sounds of a stage and the files they come from. 40 bytes. */
class beSoundInfo : public beBaseInfo {
public:
    igSmartPointer<igNamedObjectList> _fnameList;  /* +28 */
    igStringRef _dataType;                         /* +32 */
    short _baseVolume;                             /* +36 */
    short _sndfVolume;                             /* +38 */
    IG_OBJECT_DEFINE(beSoundInfo)
    static igMetaField *k_fnameList;
    static igMetaField *k_dataType;
    static igMetaField *k_baseVolume;
    static igMetaField *k_sndfVolume;
};
}
}

#endif
