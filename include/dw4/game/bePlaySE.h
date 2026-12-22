#ifndef DW4_GAME_BEPLAYSE_H
#define DW4_GAME_BEPLAYSE_H

#include "dw4/core/igObject.h"
#include "dw4/core/igObjectMacros.h"

namespace Gap {
namespace Bec {
/* An effect that has just been played, so that the same one does not start twice at once. 24 bytes. */
class bePlaySE : public igObject {
public:
    int _id;                                       /* +8 */
    char _pad12[4];
    long long _time;                               /* +16 */
    IG_OBJECT_DEFINE(bePlaySE)
private:
    static igMetaField *k_id;
public:
    static igMetaField *k_time;
};
}
}

#endif
