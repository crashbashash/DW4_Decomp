#ifndef DW4_GAME_BESVCONNECTCHECK_H
#define DW4_GAME_BESVCONNECTCHECK_H

#include "dw4/game/beSaveApi.h"
#include "dw4/core/igObjectMacros.h"

namespace Gap {
namespace Bec {
/* Watches the card slots: which hold a card, how much is free on it, and whether a multitap is there. 144 bytes. */
class beSvConnectCheck : public beSaveApi {
public:
    int _freeSizes[8];                             /* +64 */
    int _formats[8];                               /* +96 */
    int _slot;                                     /* +128 */
    char _pad132[4];
    int _free;                                     /* +136 */
    int _format;                                   /* +140 */
    IG_OBJECT_DEFINE(beSvConnectCheck)
    virtual void userInstantiate(bool fromPersistentObject);
    virtual void userRelease();
    virtual void start(beSvDeliver *deliver);
    virtual bool update();
    virtual void report(beSvDeliver *deliver);
    bool probeSlot(int slot);
    int probeSlots(int onlyPresent);
    void pollMultitap(beSvDeliver *deliver);
    void poll();
    int fillDeliver(beSvDeliver *deliver);
};
}
}

#endif
