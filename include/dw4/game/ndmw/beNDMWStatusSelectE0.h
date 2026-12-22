#ifndef DW4_GAME_NDMW_BENDMWSTATUSSELECTE0_H
#define DW4_GAME_NDMW_BENDMWSTATUSSELECTE0_H

#include "dw4/game/ndmw/beNDMWWindowSelect.h"
#include "dw4/core/igObjectMacros.h"

namespace Gap {
namespace Bec {
/* A menu of up to three lines in the message line of the status screen, such as the answers to a question.
 * 112 bytes. */
class beNDMWStatusSelectE0 : public beNDMWWindowSelect {
public:
    IG_OBJECT_DEFINE(beNDMWStatusSelectE0)
    virtual void setup();
};
}
}

#endif
