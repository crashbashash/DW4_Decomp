#ifndef DW4_GAME_BENUMBERCTRLINFOWORK_H
#define DW4_GAME_BENUMBERCTRLINFOWORK_H

#include "dw4/core/igObject.h"
#include "dw4/core/igObjectMacros.h"

namespace Gap {
namespace Bec {
/* The value of a number, the one shown at the moment, and how fast it counts. 20 bytes. */
class beNumberCtrlInfoWork : public igObject {
public:
    int _dispNum;                                  /* +8 */
    int _realNum;                                  /* +12 */
    int _changeNum;                                /* +16 */
    IG_OBJECT_DEFINE(beNumberCtrlInfoWork)
private:
    static igMetaField *k_dispNum;
public:
    static igMetaField *k_realNum;
    static igMetaField *k_changeNum;
};
}
}

#endif
