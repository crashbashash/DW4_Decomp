#ifndef DW4_GAME_BESVFORMATAPI_H
#define DW4_GAME_BESVFORMATAPI_H

#include "dw4/game/beSaveApi.h"
#include "dw4/core/igObjectMacros.h"

namespace Gap {
namespace Bec {
/* Job on a memory card: formats it. 64 bytes. */
class beSvFormatApi : public beSaveApi {
public:
    IG_OBJECT_DEFINE(beSvFormatApi)
    virtual void userRelease();
    virtual void start(beSvDeliver *deliver);
    virtual bool update();
    virtual void report(beSvDeliver *deliver);
};
}
}

#endif
