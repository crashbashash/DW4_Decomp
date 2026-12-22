#ifndef DW4_IGTIMESWITCH_H
#define DW4_IGTIMESWITCH_H

#include "dw4/support/reflected.h"

/* How a clock goes on past its end (alchemy-kit_202309 igUtils). */
enum IG_UTILS_PLAY_MODE {
    IG_UTILS_PLAY_MODE_REPEAT = 0,
    IG_UTILS_PLAY_MODE_CLAMP = 1,
    IG_UTILS_PLAY_MODE_BOUNCE = 2
};

namespace Gap {
namespace Sg {

/* A list of times, in seconds and in order (alchemy-kit_202309 igSg/igTimeSwitch.h). */
class igSpecialDoubleList : public Gap::Core::igDoubleList {
public:
    int findInterval(double time) const;
};

/* The kit's igTimeSwitch: it shows the child whose time the traversal's clock has reached. The game does not
 * register it or the class below. */
class igTimeSwitch : public Gap::Sg::igGroup {
public:
    igSmartPointer<igSpecialDoubleList> _timeList;                                         /* +32 */
    double _startTime;                                                                     /* +40 */
    int _playMode;                                                                         /* +48 */
    igNode *getNode(const double time);
};

/* The kit's igTimeTransform (igSg/igTimeTransform.h): scales and shifts the time its children are traversed at. */
class igTimeTransform : public Gap::Sg::igGroup {
public:
    virtual void setScaleAsFloat(float s) = 0;                                             /* slot 35 */
    virtual float getScaleAsFloat() = 0;
    virtual void setBiasAsLong(long long b) = 0;
    virtual long long getBiasAsLong() = 0;
    virtual long long getTransformedTime(long long time) = 0;                              /* slot 39 */
};
}
}

#endif
