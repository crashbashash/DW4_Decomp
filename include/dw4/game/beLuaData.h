#ifndef DW4_GAME_BELUADATA_H
#define DW4_GAME_BELUADATA_H

#include "dw4/core/igNamedObject.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/game/beLuaDataObject.h"

namespace Gap {
namespace Bec {
/* One compiled script. 16 bytes. */
class beLuaData : public igNamedObject {
public:
    igSmartPointer<beLuaDataObject> _dataObject;   /* +12 */
    IG_OBJECT_DEFINE(beLuaData)
private:
    static igMetaField *k_dataObject;
};
}
}

#endif
