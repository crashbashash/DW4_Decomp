#ifndef DW4_GAME_BESVFILEMAKEAPI_H
#define DW4_GAME_BESVFILEMAKEAPI_H

#include "dw4/game/beSaveApi.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/game/beSaveMemoryObj.h"
#include "dw4/game/beSvPlatBaseData.h"
#include "dw4/sony/sceMcIconSys.h"

namespace Gap {
namespace Bec {
/* Job on a memory card: makes a new save with its folder and icons. 1048 bytes. */
class beSvFileMakeApi : public beSaveApi {
public:
    igSmartPointer<beSvPlatBaseData> _earlyGamedata; /* +64 */
    igSmartPointer<beSaveMemoryObj> _saveWork;     /* +68 */
    int _imagePass;                                /* +72 */
    int _entryCount;                               /* +76 */
    int _fileIndex;                                /* +80 */
    sceMcIconSys _iconSys;                         /* +84 */
    IG_OBJECT_DEFINE(beSvFileMakeApi)
    static igMetaField *k_earlyGamedata;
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
