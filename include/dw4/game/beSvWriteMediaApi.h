#ifndef DW4_GAME_BESVWRITEMEDIAAPI_H
#define DW4_GAME_BESVWRITEMEDIAAPI_H

#include "dw4/game/beSaveApi.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/game/beSaveMemoryObj.h"
#include "dw4/game/beSvPlatBaseData.h"

namespace Gap {
namespace Bec {
/* Job on a memory card: writes the save into both copies of its file. 76 bytes. */
class beSvWriteMediaApi : public beSaveApi {
public:
    igSmartPointer<beSvPlatBaseData> _nowGamedata; /* +64 */
    igSmartPointer<beSaveMemoryObj> _saveWork;     /* +68 */
    int _imagePass;                                /* +72 */
    IG_OBJECT_DEFINE(beSvWriteMediaApi)
    static igMetaField *k_nowGamedata;
    static igMetaField *k_saveWork;
    virtual void userInstantiate(bool fromPersistentObject);
    virtual void userRelease();
    virtual void start(beSvDeliver *deliver);
    virtual bool update();
    virtual void report(beSvDeliver *deliver);
};
}
}

#endif
