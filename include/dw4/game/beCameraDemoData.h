#ifndef DW4_GAME_BECAMERADEMODATA_H
#define DW4_GAME_BECAMERADEMODATA_H

#include "dw4/core/igObject.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/scenegraph/igGraphPath.h"

namespace Gap {
namespace Bec {
/* The camera of a scene: the path it moves along, and for how long. 32 bytes. */
class beCameraDemoData : public igObject {
public:
    igSmartPointer<igGraphPath> _cameraPath;       /* +8 */
    char _pad12[4];
    long long _endTime;                            /* +16 */
    float _totalSec;                               /* +24 */
    char _pad28[4];
    IG_OBJECT_DEFINE(beCameraDemoData)
private:
    static igMetaField *k_cameraPath;
public:
    static igMetaField *k_endTime;
    static igMetaField *k_totalSec;
};
}
}

#endif
