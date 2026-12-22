#ifndef DW4_GAME_BEGENERATERITEMDATAONE_H
#define DW4_GAME_BEGENERATERITEMDATAONE_H

#include "dw4/core/igNamedObject.h"
#include "dw4/core/igObjectMacros.h"

namespace Gap {
namespace Bec {
/* One thing an enemy may drop, with its chance in ten thousand. 24 bytes. */
class beGeneraterItemDataOne : public igNamedObject {
public:
    int _id;                                       /* +12 */
    int _rank;                                     /* +16 */
    int _rate;                                     /* +20 */
    IG_OBJECT_DEFINE(beGeneraterItemDataOne)
private:
    static igMetaField *k_id;
public:
    static igMetaField *k_rank;
    static igMetaField *k_rate;
};
}
}

#endif
