#ifndef DW4_GAME_BESVPS2MCIMAGE128K_H
#define DW4_GAME_BESVPS2MCIMAGE128K_H

#include "dw4/core/igObject.h"
#include "dw4/core/igObjectMacros.h"

namespace Gap {
namespace Bec {
/* 16 bytes */
class beSvPs2McImage128k : public igObject {
public:
    char *_data;                                   /* +8 */
    int _dataSize;                                 /* +12 */
    IG_OBJECT_DEFINE(beSvPs2McImage128k)
private:
    static igMetaField *k_dataSize;
public:
    static igMetaField *k_data;
    virtual void userInstantiate(bool fromPersistentObject);
    virtual void userRelease();
};
}
}

#endif
