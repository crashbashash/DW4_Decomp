#ifndef DW4_GAME_BELUADATAOBJECT_H
#define DW4_GAME_BELUADATAOBJECT_H

#include "dw4/core/igObject.h"
#include "dw4/core/igObjectMacros.h"

namespace Gap {
namespace Bec {
/* 16 bytes */
class beLuaDataObject : public igObject {
public:
    int _dataSize;                                 /* +8 */
    char *_data;                                   /* +12 */
    IG_OBJECT_DEFINE(beLuaDataObject)
private:
    static igMetaField *k_dataSize;
public:
    static igMetaField *k_data;
    virtual void userRelease();
};
}
}

#endif
