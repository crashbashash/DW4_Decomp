#ifndef DW4_GAME_BESVSTARTAPI_H
#define DW4_GAME_BESVSTARTAPI_H

#include "dw4/game/beSaveApi.h"
#include "dw4/core/igObjectMacros.h"

namespace Gap {
namespace Bec {
/* Begins the work with the memory cards. 64 bytes. */
class beSvStartApi : public beSaveApi {
public:
    IG_OBJECT_DEFINE(beSvStartApi)
    static igMetaField *k_orderType;
    virtual void userInstantiate(bool fromPersistentObject);
    virtual void userRelease();
    virtual void start(beSvDeliver *deliver);
    virtual bool update();
    virtual void report(beSvDeliver *deliver);
};
}
}

#endif
