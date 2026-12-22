#ifndef DW4_GAME_BEMESSENGERWORK_H
#define DW4_GAME_BEMESSENGERWORK_H

#include "dw4/core/igObject.h"
#include "dw4/core/igIntList.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/core/igStringRef.h"
#include "dw4/game/beBaseInfoRamList.h"

namespace Gap {
namespace Bec {
/* A message being sent, and who gets it. 32 bytes. */
class beMessengerWork : public igObject {
public:
    igStringRef _groupName;                        /* +8 */
    igStringRef _infoName;                         /* +12 */
    int _ramNo;                                    /* +16 */
    igStringRef _message;                          /* +20 */
    igSmartPointer<igIntList> _findRamNoList;      /* +24 */
    igSmartPointer<beBaseInfoRamList> _findRamList; /* +28 */
    IG_OBJECT_DEFINE(beMessengerWork)
private:
    static igMetaField *k_groupName;
public:
    static igMetaField *k_infoName;
    static igMetaField *k_ramNo;
    static igMetaField *k_message;
    static igMetaField *k_findRamNoList;
    static igMetaField *k_findRamList;
    const char *getMessage() const { return _message; }
    inline void setGroupName(const char *groupNameParam) { _groupName = groupNameParam; }
    inline void setInfoName(const char *infoNameParam) { _infoName = infoNameParam; }
};
}
}

#endif
