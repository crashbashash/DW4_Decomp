#ifndef DW4_GAME_BEBASEINFODATA_H
#define DW4_GAME_BEBASEINFODATA_H

#include "dw4/core/igNamedObject.h"
#include "dw4/core/igObjectMacros.h"

namespace Gap {
namespace Bec {
/* The base of the named records that a beBaseInfo or a beBaseInfoRam carries. 16 bytes. */
class beBaseInfoData : public igNamedObject {
public:
    int _version;                                  /* +12 */
    IG_ABSTRACT_OBJECT_DEFINE(beBaseInfoData)
private:
    static igMetaField *k_version;
};
}
}

#endif
