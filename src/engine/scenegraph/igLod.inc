namespace Gap {
namespace Sg {

/* The child whose range the (squared) distance falls in, or none; the last one answers for as long as the distance
 * stays inside its range, which the hysteresis list widens on both sides.
 *
 * _rangeList holds where each child begins, as a square: child i serves from ranges[i] to ranges[i + 1]. `lo` is the
 * child found, -1 before the first, and `hi` the one after it; the search starts at the last one. */
igNode *igLod::select(float distance)
{
    int lo;
    int hi;
    const float lower = _lastLower;
    if (!(distance < lower) && distance < _lastUpper) {
        return _lastRange;
    }
    {
        igNodeList *children = _childList;
        igFloatList *rangeList = _rangeList;
        int count = rangeList->getCount();
        int childCount;
        if (children != 0) {
            childCount = children->getCount();
        } else {
            childCount = 0;
        }
        float *ranges = (float *)rangeList->_data;
        if (distance < lower) {
            lo = _lastIndex;
            while ((hi = lo + 1, lo >= 0) && distance < ranges[lo]) {
                lo--;
            }
            _lastIndex = lo;
        } else {
            hi = _lastIndex + 2;
            while (hi < count && !(distance < ranges[hi])) {
                hi++;
            }
            lo = hi - 1;
            _lastIndex = lo;
        }
        if (lo >= 0) {
            _lastLower = ranges[lo];
            if (childCount > lo) {
                _lastRange = getChild(lo);
            } else {
                _lastRange = 0;
            }
        } else {
            _lastLower = 0.0f;
            _lastRange = 0;
        }
        if (count > hi) {
            _lastUpper = ranges[hi];
        } else {
            _lastUpper = FLT_MAX;
        }
        /* the hysteresis is a plain distance w, so a limit r^2 becomes (r - w)^2 below and (r + w)^2 above */
        if (_hysteresisList != 0) {
            igFloatList *hysteresis = _hysteresisList;
            const int hysteresisCount = hysteresis->getCount();
            if (hysteresisCount > lo && lo >= 0) {
                float width;
                float root = sqrtf(_lastLower);
                width = hysteresis->get(lo);
                _lastLower += width * width - 2.0f * width * root;
            }
            if (hysteresisCount > hi) {
                float width;
                float root = sqrtf(_lastUpper);
                width = _hysteresisList->get(hi);
                _lastUpper += width * width + 2.0f * width * root;
            }
        }
    }
    return _lastRange;
}

void igLod::reset()
{
    _lastRange = 0;
    _lastIndex = -1;
    _lastLower = 0;
    _lastUpper = 0;
}

void igLod::postFileRead()
{
    igGroup::postFileRead();
    reset();
}

void igLod::transform(const igMatrix44f &matrix)
{
    igGroup::transform(matrix);
    _center.transformPoint(_center, matrix);
}
}
}
