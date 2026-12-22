#ifndef DW4_GAME_BESVREADMEDIAAPI_H
#define DW4_GAME_BESVREADMEDIAAPI_H

#include "dw4/game/beSaveApi.h"
#include "dw4/core/igObjectList.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/game/beSaveDataDeliver.h"
#include "dw4/game/beSvPlatBaseData.h"

namespace Gap {
namespace Bec {
/* Job on a memory card: reads both copies of the save and takes the first that is sound. 88 bytes. */
class beSvReadMediaApi : public beSaveApi {
public:
    beSaveDataDeliver *_gameData;                  /* +64 */
    igSmartPointer<beSvPlatBaseData> _outputGamedata; /* +68 */
    int _oneSvDataSize;                            /* +72 */
    igSmartPointer<beSaveDataDeliver> _lodeData;   /* +76 */
    igSmartPointer<igObjectList> _loadWorkList;    /* +80 */
    int _readPass;                                 /* +84 */
    IG_OBJECT_DEFINE(beSvReadMediaApi)
    static igMetaField *k_outputGamedata;
    static igMetaField *k_gameData;
    static igMetaField *k_oneSvDataSize;
    static igMetaField *k_lodeData;
    static igMetaField *k_loadWorkList;
    virtual void userInstantiate(bool fromPersistentObject);
    virtual void userRelease();
    virtual void start(beSvDeliver *deliver);
    virtual bool update();
    virtual void report(beSvDeliver *deliver);
};
}
}

#endif
