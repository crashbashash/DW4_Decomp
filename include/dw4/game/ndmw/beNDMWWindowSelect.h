#ifndef DW4_GAME_NDMW_BENDMWWINDOWSELECT_H
#define DW4_GAME_NDMW_BENDMWWINDOWSELECT_H

#include "dw4/game/ndmw/beNDMWWindow.h"
#include "dw4/core/igBoolList.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/core/igStringRef.h"
#include "dw4/maths/igVec3f.h"

namespace Gap {
namespace Bec {
/* A window that lets the player choose a line and gives its number to its parent. 112 bytes. */
class beNDMWWindowSelect : public beNDMWWindow {
public:
    igStringRef _infoName;                         /* +80 */
    int _selectMax;                                /* +84 */
    igVec3f _offsetPos;                            /* +88 */
    int _startPoint;                               /* +100 */
    bool _isNoCancel;                              /* +104 */
    char _pad105[3];
    igSmartPointer<igBoolList> _decideList;        /* +108 */
    IG_ABSTRACT_OBJECT_DEFINE(beNDMWWindowSelect)
private:
    static igMetaField *k_infoName;
public:
    static igMetaField *k_selectMax;
    static igMetaField *k_offsetPos;
    static igMetaField *k_startPoint;
    static igMetaField *k_isNoCancel;
    static igMetaField *k_decideList;
    virtual void update();
    virtual void setup() = 0;
    bool canRequestFO2TOP();
    inline igBoolList *getDecideList() const { return _decideList; }
    inline void setDecideList(igBoolList *decideList) { _decideList = decideList; }
};
}
}

#endif
