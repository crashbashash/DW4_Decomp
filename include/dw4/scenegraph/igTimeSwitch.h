#ifndef DW4_SCENEGRAPH_IGTIMESWITCH_H
#define DW4_SCENEGRAPH_IGTIMESWITCH_H

#include "dw4/core/igDoubleList.h"
#include "dw4/scenegraph/igGroup.h"

#include "dw4/datapump/igUtils.h"

namespace Gap {
namespace Sg {

/* A list of times, in seconds and in order (alchemy-kit_202309 igSg/igTimeSwitch.h). */
class igSpecialDoubleList : public igDoubleList {
public:
    int findInterval(double time) const;
};

/* The kit's igTimeSwitch: it shows the child whose time the traversal's clock has reached. The game does not
 * register it or the class below. */
class igTimeSwitch : public igGroup {
public:
    static igMetaObject *_Meta;
    static inline igMetaObject *getClassMeta() { return _Meta; }
    igSmartPointer<igSpecialDoubleList> _timeList;                                         /* +32 */
    double _startTime;                                                                     /* +40 */
    int _playMode;                                                                         /* +48 */
    igNode *getNode(const double time);
};

/* The kit's igTimeTransform (igSg/igTimeTransform.h): scales and shifts the time its children are traversed at. */
class igTimeTransform : public igGroup {
public:
    static igMetaObject *_Meta;
    static inline igMetaObject *getClassMeta() { return _Meta; }
    virtual void setScaleAsFloat(float s) = 0;                                             /* slot 35 */
    virtual float getScaleAsFloat() = 0;
    virtual void setBiasAsLong(long long b) = 0;
    virtual long long getBiasAsLong() = 0;
    virtual long long getTransformedTime(long long time) = 0;                              /* slot 39 */
};
}
}

#endif
