#ifndef DW4_GAME_BEMODELCTRLAIDATA_H
#define DW4_GAME_BEMODELCTRLAIDATA_H

#include "dw4/core/igNamedObject.h"
#include "dw4/core/igObjectMacros.h"

namespace Gap {
namespace Bec {
/* What an enemy may do at some distance from its target: a sequence, the direction, for how long and how likely.
 * 24 bytes. */
class beModelCtrlAIData : public igNamedObject {
public:
    float _dirRadian;                              /* +12 */
    float _time;                                   /* +16 */
    int _limit;                                    /* +20 */
    IG_OBJECT_DEFINE(beModelCtrlAIData)
private:
    static igMetaField *k_dirRadian;
public:
    static igMetaField *k_time;
    static igMetaField *k_limit;
};
}
}

#endif
