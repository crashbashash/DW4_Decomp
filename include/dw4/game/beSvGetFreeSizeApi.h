#ifndef DW4_GAME_BESVGETFREESIZEAPI_H
#define DW4_GAME_BESVGETFREESIZEAPI_H

#include "dw4/game/beSaveApi.h"
#include "dw4/core/igObjectMacros.h"

namespace Gap {
namespace Bec {
/* Job on a memory card: finds out how much is free. 88 bytes. */
class beSvGetFreeSizeApi : public beSaveApi {
public:
    int _memNeed;                                  /* +64 */
    int _memCapa;                                  /* +68 */
    int _fileCapa;                                 /* +72 */
    int _cardType;                                 /* +76 */
    int _freeKb;                                   /* +80 */
    int _format;                                   /* +84 */
    IG_OBJECT_DEFINE(beSvGetFreeSizeApi)
    static igMetaField *k_memNeed;
    static igMetaField *k_memCapa;
    static igMetaField *k_fileCapa;
    virtual void userInstantiate(bool fromPersistentObject);
    virtual void userRelease();
    virtual void start(beSvDeliver *deliver);
    virtual bool update();
    virtual void report(beSvDeliver *deliver);
};
}
}

#endif
