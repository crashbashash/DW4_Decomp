#ifndef DW4_GAME_BEDEMOMANAGERWORK_H
#define DW4_GAME_BEDEMOMANAGERWORK_H

#include "dw4/core/igObject.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/game/beDemoKeepMesList.h"

namespace Gap {
namespace Bec {
/* One scene and how far it has got. 16 bytes. */
class beDemoManagerWork : public igObject {
public:
    int _advancec;                                 /* +8 */
    igSmartPointer<beDemoKeepMesList> _keepMesList; /* +12 */
    IG_OBJECT_DEFINE(beDemoManagerWork)
private:
    static igMetaField *k_advancec;
public:
    static igMetaField *k_keepMesList;
};
}
}

#endif
