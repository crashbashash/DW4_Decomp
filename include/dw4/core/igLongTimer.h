#ifndef DW4_CORE_IGLONGTIMER_H
#define DW4_CORE_IGLONGTIMER_H

#include "dw4/core/igTimer.h"
#include "dw4/core/igObjectMacros.h"

namespace Gap {
namespace Core {
/* A timer that counts from the platform's clock. 40 bytes. */
class igLongTimer : public igTimer {
public:
    long long _startTime;                          /* +8 */
    long long _additionalTime;                     /* +16 */
    long long _resetTime;                          /* +24 */
    bool _isStopped;                               /* +32 */
    char _pad33[7];
    IG_ABSTRACT_OBJECT_DEFINE(igLongTimer)
private:
    static igMetaField *k_startTime;
    static igMetaField *k_additionalTime;
    static igMetaField *k_resetTime;
    static igMetaField *k_isStopped;
protected:
    virtual long long getTimeOfDay() const = 0;
public:
    inline virtual double getResolutionAsDouble() const { return getDoubleFromLong(getResolutionAsLong()); }
    inline virtual long long getTimeAsLong() const {
        if (_isStopped) {
            return _additionalTime;
        }
        return _additionalTime + getTimeOfDay() - _startTime;
    }
    inline virtual double getTimeAsDouble() const { return getDoubleFromLong(getTimeAsLong()); }
    inline virtual void start() { if (_isStopped) { _isStopped = false; _startTime = getTimeOfDay(); } }
    inline virtual void stop() { if (!_isStopped) { _additionalTime += getTimeOfDay() - _startTime; _isStopped = true; } }
    inline virtual void reset() { _additionalTime = _resetTime; if (!_isStopped) { _startTime = getTimeOfDay(); } }
    inline virtual void resetAndStop() { _isStopped = true; _additionalTime = _resetTime; }
    inline virtual void resetAndStart() { _isStopped = false; _additionalTime = _resetTime; _startTime = getTimeOfDay(); }
    inline virtual void setResetTime(double resetTime) { setResetTime(getLongFromDouble(resetTime)); }
    inline virtual void setResetTime(long long resetTime) { _resetTime = resetTime; }
    inline virtual double getResetTimeAsDouble() const { return getDoubleFromLong(getResetTimeAsLong()); }
    inline virtual long long getResetTimeAsLong() const { return _resetTime; }
    inline virtual bool isStopped() const { return _isStopped; }
};
}
}

#endif
