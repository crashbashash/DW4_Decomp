#ifndef DW4_GAME_BESELECTCTRLINFOWORK_H
#define DW4_GAME_BESELECTCTRLINFOWORK_H

#include "dw4/core/igObject.h"
#include "dw4/core/igBoolList.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/core/igStringRef.h"
#include "dw4/maths/igVec3f.h"

namespace Gap {
namespace Bec {
/* 36 bytes */
class beSelectCtrlInfoWork : public igObject {
public:
    igVec3f _offsetPos;                            /* +8 */
    int _selectMax;                                /* +20 */
    bool _isCancel;                                /* +24 */
    char _pad25[3];
    igStringRef _svSeqName;                        /* +28 */
    igSmartPointer<igBoolList> _decideList;        /* +32 */
    IG_OBJECT_DEFINE(beSelectCtrlInfoWork)
private:
    static igMetaField *k_offsetPos;
public:
    static igMetaField *k_selectMax;
    static igMetaField *k_isCancel;
    static igMetaField *k_svSeqName;
    static igMetaField *k_decideList;
};
}
}

#endif
