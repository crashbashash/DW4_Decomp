#ifndef DW4_GAME_BESVFILEFINDAPI_H
#define DW4_GAME_BESVFILEFINDAPI_H

#include "dw4/game/beSaveApi.h"
#include "dw4/core/igObjectMacros.h"

namespace Gap {
namespace Bec {
/* Job on a memory card: looks whether it has a complete save of the game. 84 bytes. */
class beSvFileFindApi : public beSaveApi {
public:
    char _pad64[4];
    int _stage;                                    /* +68 */
    char _pad72[12];
    IG_OBJECT_DEFINE(beSvFileFindApi)
    virtual void userRelease();
    virtual void start(beSvDeliver *deliver);
    virtual bool update();
    virtual void report(beSvDeliver *deliver);
};
}
}

#endif
