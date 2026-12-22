namespace Gap {
namespace Sg {

/* The child shown at a time, in seconds. The first call starts the clock. */
igNode *igTimeSwitch::getNode(const double time)
{
    int count;
    double elapsed;
    double duration;
    double cycles;
    int cycle;
    double position;
    if (_startTime < 0.0) {
        _startTime = time;
    }
    count = _childList->_count;
    if (count == 0) {
        return 0;
    }
    elapsed = time - _startTime;
    if (elapsed < 0.0) {
        elapsed = 0.0;
    }
    duration = _timeList->get(count - 1);
    cycles = elapsed / duration;
    cycle = (int)floor(cycles);
    switch (_playMode) {
    case IG_UTILS_PLAY_MODE_REPEAT:
        position = duration * (cycles - cycle);
        break;
    case IG_UTILS_PLAY_MODE_CLAMP:
        cycles = elapsed;
        if (cycle > 1) {
            cycles = duration;
        }
        /* fall through */
    case IG_UTILS_PLAY_MODE_BOUNCE:
        if (cycle % 2 != 0) {
            position = duration - duration * (cycles - cycle);
        } else {
            position = duration * (cycles - cycle);
        }
        break;
    default:
        position = duration * (cycles - cycle);
        break;
    }
    return _childList->get(_timeList->findInterval(position));
}

/* The index of the last time not after the one given, or, past the end, one more than the last. */
int igSpecialDoubleList::findInterval(double time) const
{
    int low;
    int high;
    int middle;
    int count;
    low = 0;
    count = _count;
    high = count - 1;
    while (low < high) {
        middle = (high + low + 1) >> 1;
        if (time < get(middle)) {
            high = middle - 1;
        } else {
            low = middle;
        }
    }
    if (count != 0) {
        if (get(low) < time) {
            low += 1;
        }
    }
    return low;
}
}
}
