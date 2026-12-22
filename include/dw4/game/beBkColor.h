#ifndef DW4_GAME_BEBKCOLOR_H
#define DW4_GAME_BEBKCOLOR_H

#include "dw4/game/beBaseInfoManager.h"
#include "dw4/core/igObjectMacros.h"

namespace Gap {
namespace Bec {
/* Sets the background colour of a stage. 36 bytes. */
class beBkColor : public beBaseInfoManager {
public:
    bool _isClear;                                 /* +32 */
    char _pad33[3];
    IG_OBJECT_DEFINE(beBkColor)
    static igMetaField *k_isClear;
    virtual igMetaObject *getInfoMeta();
    virtual void updateRam(beBaseInfoRam *ram);
    virtual void prepare();
};
}
}

#endif
