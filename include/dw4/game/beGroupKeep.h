#ifndef DW4_GAME_BEGROUPKEEP_H
#define DW4_GAME_BEGROUPKEEP_H

#include "dw4/scenegraph/igGroup.h"
#include "dw4/core/igObjectMacros.h"

namespace Gap {
namespace Bec {
/* The places of one point of a stage, one for each player. 32 bytes. */
class beGroupKeep : public igGroup {
public:
    IG_OBJECT_DEFINE(beGroupKeep)
};
}
}

#endif
