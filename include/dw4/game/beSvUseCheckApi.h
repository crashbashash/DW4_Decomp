#ifndef DW4_GAME_BESVUSECHECKAPI_H
#define DW4_GAME_BESVUSECHECKAPI_H

#include "dw4/game/beSaveApi.h"
#include "dw4/core/igObjectMacros.h"

namespace Gap {
namespace Bec {
/* Job on a memory card: tells whether a card is there, and whether it is formatted. 76 bytes. */
class beSvUseCheckApi : public beSaveApi {
public:
    int _cardType;                                 /* +64 */
    char _pad68[4];
    int _format;                                   /* +72 */
    IG_OBJECT_DEFINE(beSvUseCheckApi)
    virtual void userRelease();
    virtual void start(beSvDeliver *deliver);
    virtual bool update();
    virtual void report(beSvDeliver *deliver);
};
}
}

#endif
