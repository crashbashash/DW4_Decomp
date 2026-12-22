#ifndef DW4_GAME_BEBASEINFORAM_H
#define DW4_GAME_BEBASEINFORAM_H

#include "dw4/game/beMemoryPool.h"
#include "dw4/core/igObject.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/game/beBaseInfoDataList.h"

namespace Gap {
namespace Bec {
/* One copy of a beBaseInfo while the game runs: its number, whether it runs, four counters for its steps, and its
 * data with its named timers. 44 bytes. */
class beBaseInfoRam : public igObject {
public:
    int _ramNo;                                    /* +8 */
    beBaseInfo *_parentInfo;                       /* +12 */
    beBaseInfoManager *_parentManager;             /* +16 */
    bool _isRun;                                   /* +20 */
    char _pad21[3];
    int _st0;                                      /* +24 */
    int _st1;                                      /* +28 */
    int _st2;                                      /* +32 */
    int _st3;                                      /* +36 */
    igSmartPointer<beBaseInfoDataList> _dataList;  /* +40 */
    IG_OBJECT_DEFINE(beBaseInfoRam)
    static igMetaField *k_ramNo;
    static igMetaField *k_parentInfo;
    static igMetaField *k_parentManager;
    static igMetaField *k_isRun;
    static igMetaField *k_st0;
    static igMetaField *k_st1;
    static igMetaField *k_st2;
    static igMetaField *k_st3;
    static igMetaField *k_dataList;
    void startTimer(const char *name, long long endTime);
    bool hasTimer(const char *name);
    bool isTimerExpired(const char *name);
    long long getTimerElapsed(const char *name);
    float getTimerFrameDelta(const char *name);
    void setTimerScale(const char *name, float scale);
    void setAllTimerScales(float scale);
    void removeTimer(const char *name);
    void removeAllTimers();
    inline beBaseInfoData *getData(const char *name);
    inline int getRamNo() const { return _ramNo; }
};
}
}

namespace Gap {
namespace Bec {
/* One part of the row's data by name, 0 when it has none; the row gets its data list on first use. */
inline beBaseInfoData *beBaseInfoRam::getData(const char *name) {
    if (_dataList == 0) {
        igSmartPointer<beBaseInfoDataList> list(beBaseInfoDataList::_instantiateRefFromPool(choosePool(kIGMemoryPoolHandleUser1, getMemoryPool())));
        _dataList = list;
    }
    return _dataList->search((igStringMetaField *)igNamedObject::k_name, name);
}

}
}

#endif
