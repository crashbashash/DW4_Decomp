#ifndef DW4_SCENEGRAPH_IGLOD_H
#define DW4_SCENEGRAPH_IGLOD_H

#include "dw4/scenegraph/igGroup.h"
#include "dw4/core/igFloatList.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/maths/igVec3f.h"
#include "dw4/scenegraph/igNode.h"

struct igMatrix44f;

namespace Gap {
namespace Sg {
/* A group that shows the one child made for the distance from the camera. 68 bytes. */
class igLod : public igGroup {
public:
    igSmartPointer<igFloatList> _rangeList;        /* +32 */
    igSmartPointer<igNode> _lastRange;             /* +36 */
    int _lastIndex;                                /* +40 */
    float _lastLower;                              /* +44 */
    float _lastUpper;                              /* +48 */
    igVec3f _center;                               /* +52 */
    igSmartPointer<igFloatList> _hysteresisList;   /* +64 */
    IG_OBJECT_DEFINE(igLod)
private:
    static igMetaField *k_rangeList;
public:
    static igMetaField *k_lastRange;
    static igMetaField *k_lastIndex;
    static igMetaField *k_lastLower;
    static igMetaField *k_lastUpper;
    static igMetaField *k_center;
    static igMetaField *k_hysteresisList;
    inline virtual bool isChildrenOrdered() const { return true; }
    inline virtual int getLastSelectedLod() { if (_lastRange == 0) { return -1; } return _lastIndex; }
    virtual void transform(const igMatrix44f &matrix);
    virtual void reset();
    virtual void postFileRead();
    igNode *select(float distance);
};
}
}

#endif
