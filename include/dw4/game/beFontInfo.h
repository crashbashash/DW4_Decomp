#ifndef DW4_GAME_BEFONTINFO_H
#define DW4_GAME_BEFONTINFO_H

#include "dw4/game/beBaseInfo.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/game/beUnicodeObjList.h"

namespace Gap {
namespace Bec {
/* The texts of a display: the characters that can occur, and the cells they are written in. 32 bytes. */
class beFontInfo : public beBaseInfo {
public:
    igSmartPointer<beUnicodeObjList> _unicodeList; /* +28 */
    IG_OBJECT_DEFINE(beFontInfo)
    static igMetaField *k_unicodeList;
};
}
}

#endif
