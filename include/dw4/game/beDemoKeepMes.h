#ifndef DW4_GAME_BEDEMOKEEPMES_H
#define DW4_GAME_BEDEMOKEEPMES_H

#include "dw4/core/igObject.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igStringRef.h"

namespace Gap {
namespace Bec {
/* One step of a scene: a message to send, one to repeat until its answer fits, a choice, or a script to run.
 * 48 bytes. */
class beDemoKeepMes : public igObject {
public:
    int _kind;                                     /* +8 */
    char _pad12[4];
    long long _sendTime;                           /* +16 */
    igStringRef _groupName;                        /* +24 */
    igStringRef _infoName;                         /* +28 */
    int _ramNo;                                    /* +32 */
    igStringRef _message;                          /* +36 */
    igStringRef _mesParam;                         /* +40 */
    char _pad44[4];
    IG_OBJECT_DEFINE(beDemoKeepMes)
private:
    static igMetaField *k_kind;
public:
    static igMetaField *k_sendTime;
    static igMetaField *k_groupName;
    static igMetaField *k_infoName;
    static igMetaField *k_ramNo;
    static igMetaField *k_message;
    static igMetaField *k_mesParam;
    inline void setGroupName(const char *groupNameParam) { _groupName = groupNameParam; }
    inline void setInfoName(const char *infoNameParam) { _infoName = infoNameParam; }
    inline void setMesParam(const char *mesParamParam) { _mesParam = mesParamParam; }
    inline void setMessage(const char *messageParam) { _message = messageParam; }
};
}
}

#endif
