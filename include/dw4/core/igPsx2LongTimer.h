#ifndef DW4_CORE_IGPSX2LONGTIMER_H
#define DW4_CORE_IGPSX2LONGTIMER_H

#include "dw4/core/igLongTimer.h"
#include "dw4/core/igObjectMacros.h"

namespace Gap {
namespace Core {
/* 40 bytes */
class igPsx2LongTimer : public igLongTimer {
public:
    IG_OBJECT_DEFINE(igPsx2LongTimer)
protected:
    virtual long long getTimeOfDay() const;
public:
    virtual long long getResolutionAsLong() const;
    static void userRegister();
private:
    static void arkRegisterUser();
public:
    static void initTimer();
    static bool _initialized;
};
}
}

#endif
