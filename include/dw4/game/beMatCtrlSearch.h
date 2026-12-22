#ifndef DW4_GAME_BEMATCTRLSEARCH_H
#define DW4_GAME_BEMATCTRLSEARCH_H

#include "dw4/core/igObject.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/game/beMatCtrlSearchList.h"

namespace Gap {
namespace Bec {
/* A branch of the search for areas: boxes that lie in one strip of the stage. 28 bytes. */
class beMatCtrlSearch : public igObject {
public:
    float _minX;                                   /* +8 */
    float _maxX;                                   /* +12 */
    int _matNO;                                    /* +16 */
    beMatCtrlSearch *_parent;                      /* +20 */
    igSmartPointer<beMatCtrlSearchList> _memberList; /* +24 */
    IG_OBJECT_DEFINE(beMatCtrlSearch)
private:
    static igMetaField *k_minX;
public:
    static igMetaField *k_maxX;
    static igMetaField *k_matNO;
    static igMetaField *k_parent;
    static igMetaField *k_memberList;
};
}
}

#endif
