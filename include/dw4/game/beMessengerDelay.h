#ifndef DW4_GAME_BEMESSENGERDELAY_H
#define DW4_GAME_BEMESSENGERDELAY_H

#include "dw4/core/igObject.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/core/igStringRef.h"
#include "dw4/game/beMessengerArgData.h"

namespace Gap {
namespace Bec {
/* A message that waits for its time. 48 bytes. */
class beMessengerDelay : public igObject {
public:
    bool _isUse;                                   /* +8 */
    char _pad9[7];
    long long _sendTime;                           /* +16 */
    igStringRef _groupName;                        /* +24 */
    igStringRef _infoName;                         /* +28 */
    int _ramNo;                                    /* +32 */
    igStringRef _message;                          /* +36 */
    igSmartPointer<beMessengerArgData> _argData;   /* +40 */
    char _pad44[4];
    IG_OBJECT_DEFINE(beMessengerDelay)
private:
    static igMetaField *k_isUse;
public:
    static igMetaField *k_sendTime;
    static igMetaField *k_groupName;
    static igMetaField *k_infoName;
    static igMetaField *k_ramNo;
    static igMetaField *k_message;
    static igMetaField *k_argData;
    void clear();
    inline void setGroupName(const char *groupNameParam) { _groupName = groupNameParam; }
    inline void setInfoName(const char *infoNameParam) { _infoName = infoNameParam; }
};
}
}

#endif
