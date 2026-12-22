#ifndef DW4_GAME_BEMODELCTRLINFOHITBODY_H
#define DW4_GAME_BEMODELCTRLINFOHITBODY_H

#include "dw4/core/igObject.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/maths/igAABoxList.h"
#include "dw4/maths/igVec3fList.h"

struct igMatrix44f;

namespace Gap {
namespace Bec {
/* The boxes in which one model can be hit, moved along with it. 48 bytes. */
class beModelCtrlInfoHitBody : public igObject {
public:
    bool _isFirst;                                 /* +8 */
    char _pad9[7];
    long long _calcTime;                           /* +16 */
    int _count;                                    /* +24 */
    igAABoxList *_orgAABoxList;                    /* +28 */
    igSmartPointer<igVec3fList> _AABoxMinList;     /* +32 */
    igSmartPointer<igVec3fList> _AABoxMaxList;     /* +36 */
    igSmartPointer<igAABoxList> _AABoxList;        /* +40 */
    char _pad44[4];
    IG_OBJECT_DEFINE(beModelCtrlInfoHitBody)
private:
    static igMetaField *k_isFirst;
public:
    static igMetaField *k_calcTime;
    static igMetaField *k_count;
    static igMetaField *k_orgAABoxList;
    static igMetaField *k_AABoxMinList;
    static igMetaField *k_AABoxMaxList;
    static igMetaField *k_AABoxList;
    igAABoxList *getAABoxList(beBaseInfoRam *ram, const igMatrix44f *matrix, long long time);
};
}
}

#endif
