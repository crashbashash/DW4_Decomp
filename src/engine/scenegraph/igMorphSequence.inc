namespace Gap {
namespace Sg {

/* Writes the first (last == 0) or the last value of every target to the list. */
void igMorphSequence::clampAll(igFloatList *coefficients, int last) {
    int i;

    if (last == 0) {
        for (i = 0; i < _coefCount; i++) {
            igFloatList *values = _coefList->get(i)->_dataList;
            if (values->getCount() > 0) {
                coefficients->set(i, values->get(0));
            }
        }
    } else {
        for (i = 0; i < _coefCount; i++) {
            igFloatList *values = _coefList->get(i)->_dataList;
            coefficients->set(i, values->get(values->getCount() - 1));
        }
    }
}

/* Finds the keys on either side of a time and how far between them it falls; past the last key a looping
 * sequence runs towards the first one. */
void igMorphSequence::getKeyPoint(int &key, int &nextKey, float &ratio, const igUnsignedIntList *timeList, int keyCount, unsigned int keyTime) {
    unsigned int start;
    if (keyCount <= 0) {
        key = 0;
        nextKey = 0;
        ratio = 0.0f;
        return;
    }
    nextKey = 0;
    while (nextKey < keyCount && keyTime > timeList->get(nextKey)) {
        nextKey += 1;
    }
    if (nextKey >= keyCount) {
        if (_playMode == IG_UTILS_PLAY_MODE_LOOP) {
            key = keyCount - 1;
            nextKey = 0;
            start = timeList->get(key);
            ratio = (float)(keyTime - start) / (float)(_animationDuration - start);
            return;
        }
        nextKey = keyCount - 1;
        key = keyCount - 1;
        ratio = 0.0f;
        return;
    }
    if (nextKey == 0) {
        key = nextKey;
        ratio = 0.0f;
        return;
    }
    key = nextKey - 1;
    start = timeList->get(key);
    ratio = (float)(keyTime - start) / (float)(timeList->get(nextKey) - start);
}

void igMorphSequence::update(igMorphInstance *instance, long long time) {
    update(instance->_coef, time);
}

/* Evaluates every target's weight at a time and writes them to the list. */
void igMorphSequence::update(igFloatList *coefficients, long long time) {
    long long elapsed = time - _keyFrameTimeOffset;
    unsigned int keyTime;
    int key;
    int nextKey;
    float ratio;
    int targetKey;
    int targetNextKey;
    if (elapsed <= 0) {
        clampAll(coefficients, 0);
        return;
    }
    keyTime = (int)(elapsed >> IG_UTILS_LONG_TIME_PRECISION_DROP);
    if (_playMode == IG_UTILS_PLAY_MODE_CLAMP && _animationDuration < keyTime) {
        clampAll(coefficients, 1);
        return;
    }
    if (_playMode == IG_UTILS_PLAY_MODE_BOUNCEONCE && keyTime >= _animationDuration * 2) {
        clampAll(coefficients, 0);
        return;
    }
    if (_playMode == IG_UTILS_PLAY_MODE_BOUNCE || _playMode == IG_UTILS_PLAY_MODE_BOUNCEONCE) {
        unsigned int duration = _animationDuration;
        unsigned int period = duration * 2;
        keyTime = keyTime % period;
        if (duration < keyTime) {
            keyTime = period - keyTime;
        }
    } else {
        keyTime = keyTime % _animationDuration;
    }
    getKeyPoint(key, nextKey, ratio, _timeList, _keyCount, keyTime);
    for (int i = 0; i < _coefCount; i++) {
        igMorphSequenceData *data = _coefList->get(i);
        if (data->_dataList->getCount() > 0) {
            float value;
            float targetRatio;
            if (data->_keyCount > 0) {
                getKeyPoint(targetKey, targetNextKey, targetRatio, data->_timeList, data->_keyCount, keyTime);
            } else {
                targetKey = key;
                targetRatio = ratio;
                targetNextKey = nextKey;
            }
            if (_interpolationMethod == IG_MATH_INTERPOLATION_BEZIER) {
                value = keyBezier(data->_dataList->get(targetKey), data->_interpList->get(targetKey * 2), data->_interpList->get(targetKey * 2 + 1), data->_dataList->get(targetNextKey), targetRatio);
            } else if (_interpolationMethod == IG_MATH_INTERPOLATION_LINEAR) {
                value = keyLerp(data->_dataList->get(targetKey), data->_dataList->get(targetNextKey), targetRatio);
            } else {
                value = data->_dataList->get(targetKey);
            }
            coefficients->set(i, value);
        }
    }
}
}
}
