#ifndef DW4_GAME_BEBINDATAOBJECT_H
#define DW4_GAME_BEBINDATAOBJECT_H

#include "dw4/game/beBaseInfoData.h"
#include "dw4/core/igObjectMacros.h"

namespace Gap {
namespace Bec {
/* A block of raw data and its size. The base of the two kinds of sound data. 24 bytes. */
class beBinDataObject : public beBaseInfoData {
public:
    char *_dataBuffer;                             /* +16 */
    int _dataSize;                                 /* +20 */
    IG_ABSTRACT_OBJECT_DEFINE(beBinDataObject)
private:
    static igMetaField *k_dataBuffer;
public:
    static igMetaField *k_dataSize;
    virtual void userRelease();
};
}
}

#endif
