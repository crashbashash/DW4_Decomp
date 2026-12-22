#ifndef DW4_CORE_IGTIMER_H
#define DW4_CORE_IGTIMER_H

#include "dw4/core/igObject.h"
#include "dw4/core/igObjectMacros.h"

namespace Gap {
namespace Core {
/* A clock that can be stopped, started and reset. Times are in nanoseconds, or in seconds as a double. 8 bytes. */
class igTimer : public igObject {
public:
    IG_ABSTRACT_OBJECT_DEFINE(igTimer)
    virtual double getResolutionAsDouble() const = 0;
    virtual long long getResolutionAsLong() const = 0;
    virtual double getTimeAsDouble() const = 0;
    virtual long long getTimeAsLong() const = 0;
    virtual void start() = 0;
    virtual void stop() = 0;
    virtual void reset() = 0;
    virtual void resetAndStop() = 0;
    virtual void resetAndStart() = 0;
    virtual void setResetTime(double resetTime) = 0;
    virtual void setResetTime(long long resetTime) = 0;
    virtual double getResetTimeAsDouble() const = 0;
    virtual long long getResetTimeAsLong() const = 0;
    virtual bool isStopped() const = 0;
    static inline long long getLongFromDouble(double time) { return (long long)(1000000000.0 * time); }
    static inline double getDoubleFromLong(long long time) { return (double)(time / 1000000000) + (double)(time % 1000000000) / 1000000000.0; }
};
}
}

/* The timer the core starts with; the kit's igTimer::_GlobalTimer. */
extern igTimer *g_globalTimer;

#endif
