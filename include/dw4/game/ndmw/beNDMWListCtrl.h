#ifndef DW4_GAME_NDMW_BENDMWLISTCTRL_H
#define DW4_GAME_NDMW_BENDMWLISTCTRL_H

#include "dw4/game/ndmw/beNDMWWindowCtrl.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/maths/igVec3f.h"

namespace Gap {
namespace Bec {
/* A list with pages of twelve lines, turned with left and right. 96 bytes. */
class beNDMWListCtrl : public beNDMWWindowCtrl {
public:
    int _nowPage;                                  /* +84 */
    int _maxPage;                                  /* +88 */
    int _cursor;                                   /* +92 */
    IG_ABSTRACT_OBJECT_DEFINE(beNDMWListCtrl)
private:
    static igMetaField *k_nowPage;
public:
    static igMetaField *k_maxPage;
    static igMetaField *k_cursor;
    virtual void presentPageArrows(igVec3f leftArrowPos, igVec3f rightArrowPos);
    virtual bool prevPage();
    virtual bool nextPage();
};
}
}

#endif
