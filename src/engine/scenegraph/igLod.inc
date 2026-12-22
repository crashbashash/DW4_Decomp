namespace Gap {
namespace Sg {

/* The child whose range the (squared) distance falls in, or none; the last one answers for as long as the distance
 * stays inside its range, which the hysteresis list widens on both sides. */
igNode *igLod::select(float distance)
{
    int lo;
    int hi;
    int count;
    float *ranges;
    int childCount;
    const float lower = _lastLower;
    if (!(distance < lower) && distance < _lastUpper) {
        return _lastRange;
    }
    {
        igNodeList *children = _childList;
        igFloatList *rangeList = _rangeList;
        count = rangeList->_count;
        if (children != 0) {
            childCount = children->_count;
        } else {
            childCount = 0;
        }
        ranges = (float *)rangeList->_data;
        if (distance < lower) {
            lo = _lastIndex;
            goto below;
            do {
                lo--;
below:
                hi = lo + 1;
                if (lo < 0) {
                    break;
                }
            } while (distance < ranges[lo]);
            _lastIndex = lo;
        } else {
            hi = _lastIndex + 2;
            goto above;
            do {
                hi++;
above:
                lo = hi - 1;
                if (!(count > hi)) {
                    break;
                }
            } while (!(distance < ranges[hi]));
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
            _lastUpper = 3.40282347e+38f;
        }
        if (_hysteresisList != 0) {
            igFloatList *hysteresis = _hysteresisList;
            const int hysteresisCount = hysteresis->_count;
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

void igLod::userPostLoad()
{
    igGroup::userPostLoad();
    reset();
}

void igLod::transform(const igMatrix44f &matrix)
{
    igGroup::transform(matrix);
    Vec3f_TransformProjective(_center.vec, _center.vec, matrix.m);
}
}
}
