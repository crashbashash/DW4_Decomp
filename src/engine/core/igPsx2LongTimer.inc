#include "dw4/p2/p2timer.h"

namespace Gap {
namespace Core {

long long igPsx2LongTimer::getTimeOfDay() const {
    long long rawTime;

    p2ReadNanoseconds(&rawTime);
    return rawTime;
}

long long igPsx2LongTimer::getResolutionAsLong() const {
    return 0x6C;
}

bool igPsx2LongTimer::_initialized;

void igPsx2LongTimer::initTimer() {
    _initialized = true;
    p2InitTimer();
}

void igPsx2LongTimer::userRegister() {
    initTimer();
}
}
}
