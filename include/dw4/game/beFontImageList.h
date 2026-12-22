#ifndef DW4_GAME_BEFONTIMAGELIST_H
#define DW4_GAME_BEFONTIMAGELIST_H

#include "dw4/core/igTObjectList.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/game/beFontImage.h"

namespace Gap {
namespace Bec {
/* 20 bytes */
class beFontImageList : public Core::igTObjectList<beFontImage> {
public:
    IG_OBJECT_DEFINE(beFontImageList)
};
}
}

#endif
