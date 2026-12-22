#ifndef DW4_GAME_BESVENDAPI_H
#define DW4_GAME_BESVENDAPI_H

#include "dw4/game/beSaveApi.h"
#include "dw4/core/igObjectMacros.h"

namespace Gap {
namespace Bec {
/* Ends the work with the memory cards. 64 bytes. */
class beSvEndApi : public beSaveApi {
public:
    IG_OBJECT_DEFINE(beSvEndApi)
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
