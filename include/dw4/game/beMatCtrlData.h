#ifndef DW4_GAME_BEMATCTRLDATA_H
#define DW4_GAME_BEMATCTRLDATA_H

#include "dw4/core/igNamedObject.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/maths/igAABox.h"

namespace Gap {
namespace Bec {
/* One area: its box. Its script has the same name. 16 bytes. */
class beMatCtrlData : public igNamedObject {
public:
    igSmartPointer<igAABox> _chkBox;               /* +12 */
    IG_OBJECT_DEFINE(beMatCtrlData)
private:
    static igMetaField *k_chkBox;
};
}
}

#endif
