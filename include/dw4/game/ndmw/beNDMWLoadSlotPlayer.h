#ifndef DW4_GAME_NDMW_BENDMWLOADSLOTPLAYER_H
#define DW4_GAME_NDMW_BENDMWLOADSLOTPLAYER_H

#include "dw4/core/igObject.h"
#include "dw4/core/igIntList.h"
#include "dw4/core/igMetaObject.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/game/ndmw/beNDMWDegiDataList.h"

namespace Gap {
namespace Bec {
/* A card slot: the saves read from it and the players who use it. 20 bytes. */
class beNDMWLoadSlotPlayer : public igObject {
public:
    int _connectNO;                                /* +8 */
    igSmartPointer<beNDMWDegiDataList> _saveDataList; /* +12 */
    igSmartPointer<igIntList> _accessPlList;       /* +16 */
    IG_OBJECT_DEFINE(beNDMWLoadSlotPlayer)
private:
    static igMetaField *k_connectNO;
public:
    static igMetaField *k_saveDataList;
    static igMetaField *k_accessPlList;
    inline virtual void userInstantiate(bool fromPersistentObject) {
        igObject::userInstantiate(fromPersistentObject);
        getMeta()->getInstanceCount(true);
    }
    inline virtual void userRelease() {
        if (_saveDataList->getCount() > 0) {
            _saveDataList->removeAll();
        }
        if (_accessPlList->getCount() > 0) {
            _accessPlList->removeAll();
        }
        getMeta()->getInstanceCount(true);
        igObject::userRelease();
    }
    void writeToBuffer(char *buffer, int replaceIndex, beNDMWDegiData *replacement);
    void readFromBuffer(const char *buffer);
};
}
}

#endif
