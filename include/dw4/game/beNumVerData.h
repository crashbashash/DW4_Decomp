#ifndef DW4_GAME_BENUMVERDATA_H
#define DW4_GAME_BENUMVERDATA_H

#include "dw4/core/igObject.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/game/beNumVerInsideDataList.h"

namespace Gap {
namespace Bec {
/* One digit of a number: the corners of the vertex array it uses. 16 bytes. */
class beNumVerData : public igObject {
public:
    int _disp;                                     /* +8 */
    igSmartPointer<beNumVerInsideDataList> _verDataList; /* +12 */
    IG_OBJECT_DEFINE(beNumVerData)
private:
    static igMetaField *k_disp;
public:
    static igMetaField *k_verDataList;
    virtual void userInstantiate(bool fromPersistentObject);
    virtual void userRelease();
};
}
}

#endif
