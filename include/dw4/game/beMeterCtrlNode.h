#ifndef DW4_GAME_BEMETERCTRLNODE_H
#define DW4_GAME_BEMETERCTRLNODE_H

#include "dw4/scenegraph/igGroup.h"
#include "dw4/core/igLongList.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/maths/igVec3f.h"
#include "dw4/scenegraph/igSg.h"

namespace Gap {
namespace Bec {
/* Draws a bar or a number: its model once for the bar, or once for each digit. 52 bytes. */
class beMeterCtrlNode : public igGroup {
public:
    bool _isMeter;                                 /* +32 */
    char _pad33[3];
    igSmartPointer<igLongList> _timeList;          /* +36 */
    igVec3f _numberOffset;                         /* +40 */
    IG_OBJECT_DEFINE(beMeterCtrlNode)
    static igMetaField *k_isMeter;
    static igMetaField *k_timeList;
    static igMetaField *k_numberOffset;
    Gap::Sg::IG_TRAVERSAL_RETURN traverse(igCommonTraversal *traversal, beMeterCtrlNode *data);
    static void userRegister();
private:
    static Gap::Sg::IG_TRAVERSAL_RETURN traversalFunction(igTraversal *traversal, igObject *node);
public:
    static void arkRegisterUser();
    inline const igVec3f &getNumberOffset() const { return _numberOffset; }
};
}
}

#endif
