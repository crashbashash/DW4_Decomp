#ifndef DW4_GAME_BECRIHANDLE_H
#define DW4_GAME_BECRIHANDLE_H

#include "dw4/core/igNamedObject.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/game/beCriAudio.h"
#include "dw4/game/beCriVolume.h"

namespace Gap {
namespace Bec {
/* One voice: what it plays, how loud and how important it is. An unimportant one gives way when all are busy.
 * 40 bytes. */
class beCriHandle : public igNamedObject {
public:
    igSmartPointer<beCriAudio> _audio;             /* +12 */
    igSmartPointer<beCriVolume> _volume;           /* +16 */
    char _pad20[4];
    long long _playID;                             /* +24 */
    short _type;                                   /* +32 */
    short _priority;                               /* +34 */
    char _pad36[4];
    IG_OBJECT_DEFINE(beCriHandle)
private:
    static igMetaField *k_audio;
public:
    static igMetaField *k_volume;
    static igMetaField *k_playID;
    static igMetaField *k_type;
    static igMetaField *k_priority;
};
}
}

#endif
