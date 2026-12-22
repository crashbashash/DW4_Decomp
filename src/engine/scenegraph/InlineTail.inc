namespace Gap {
namespace Sg {

void igTransformSequence1_5::removeKeyFrame(int n) {
    _timeListLong->remove(n);
    if (_drivenChannels & IG_MATH_TRANSFORM_TRANSLATION) {
        _xlateList->remove(n);
    }
    if ((_drivenChannels & IG_MATH_TRANSFORM_QUATERNION_ROTATION) || (_drivenChannels & IG_MATH_TRANSFORM_EULER_ROTATION)) {
        _quatList->remove(n);
    }
    if (_drivenChannels & IG_MATH_TRANSFORM_SCALE) {
        _scaleList->remove(n);
    }
}

void igTransformSequence1_5::setKeyFrameCount(int n) {
    _timeListLong->setCount(n);
    if (_drivenChannels & IG_MATH_TRANSFORM_TRANSLATION) {
        _xlateList->setCount(n);
    }
    if ((_drivenChannels & IG_MATH_TRANSFORM_QUATERNION_ROTATION) || (_drivenChannels & IG_MATH_TRANSFORM_EULER_ROTATION)) {
        _quatList->setCount(n);
    }
    if (_drivenChannels & IG_MATH_TRANSFORM_SCALE) {
        _scaleList->setCount(n);
    }
}

void igTransformSequence1_5::setTimeAsLong(int i, long long time) {
    _timeListLong->set(i, time);
}

/* A key of a channel the sequence does not drive is ignored. */
void igTransformSequence1_5::setTranslation(int i, const igVec3f *xlate) {
    if (_drivenChannels & IG_MATH_TRANSFORM_TRANSLATION) {
        _xlateList->set(i, *xlate);
    }
}

void igTransformSequence1_5::setQuaternion(int i, const igVec4f *q) {
    if (_drivenChannels & IG_MATH_TRANSFORM_QUATERNION_ROTATION) {
        _quatList->set(i, *q);
    }
}

void igTransformSequence1_5::setEulerRotation(int i, const igVec3f *euler) {
    if (_drivenChannels & IG_MATH_TRANSFORM_EULER_ROTATION) {
        igVec4f &q = _quatList->get(i);
        q.set((*euler)[0], (*euler)[1], (*euler)[2], 0.0f);
    }
}

void igTransformSequence1_5::setScale(int i, const igVec3f *scale) {
    if (_drivenChannels & IG_MATH_TRANSFORM_SCALE) {
        _scaleList->set(i, *scale);
    }
}

long long igTransformSequence1_5::getKeyFrameTimeOffset() const {
    return _keyframeTimeOffset;
}

void igTransformSequence1_5::setDuration(long long duration) {
    _animationDuration = duration;
}

/* Caches the span from the first key to the last while the duration is still unset. */
void igTransformSequence1_5::userPostLoad() {
    if (_animationDuration == -1) {
        if (_timeListLong->getCount()) {
            _animationDuration = _timeListLong->getLast() - _timeListLong->get(0);
        } else {
            _animationDuration = 0;
        }
    }
}

/* Converts a pre-1.5 sequence: the double key times (seconds) become nanosecond longs, and the start time becomes
 * the key-frame offset. */
void igTransformSequence1_5::userMakeConcrete(igMetaObject *sourceObjectType) {
    if (igTransformSequence::_Meta == sourceObjectType) {
        if (_timeList) {
            for (int i = 0; i < _timeList->_count; i++) {
                long long time = (long long)(_timeList->get(i) * 1000000000LL);
                _timeListLong->append(time);
            }
            _timeList->_count = 0;
        }
        if (_startTime >= 0) {
            setKeyFrameTimeOffset((long long)(_startTime * 1000000000LL));
        }
    }
    _interpolationMethod[0] = 1;
    _interpolationMethod[1] = 3;
    _interpolationMethod[2] = 1;
}
}
}

/* Setter for the reflected bool field _uniformTimeEnabled. */

namespace Gap {
namespace Sg {

void igTransformSequence::setUniformTimeState(bool enabled) {
    _uniformTimeEnabled = enabled;
}

void igTransformSequence::reset() {
    _lastTime = 1;
}

bool igTransformSequence::evaluateRotation(float *quaternion, long long time, int *cachedLastTimeFrame, int flags) {
    float matrix[16];
    bool result = ((igTransformSource *)this)->getMatrix(*(igMatrix44f *)matrix, time, cachedLastTimeFrame, flags);
    ((igQuaternionf *)quaternion)->setMatrix(*(igMatrix44f *)matrix);
    return result;
}


void igTransform::setMatrix(const igMatrix44f *matrix)
{
    igMatrix44f_Copy(_m.m, matrix->m);
}
}
}

/* Slot 36, shared by igTransform descendants: store the igTransform::_target field (+96). */

namespace Gap {
namespace Sg {

void igPlanarShadowShader::reset()
{
    _mats->removeAll();
    _geoms->removeAll();
    _blendmats->removeAll();
    _savedBounds = 0;
    _unused = 0;
}
}
}

/* Getter for the reflected `_channels` member (igUnsignedCharMetaField at +56). */


namespace Gap {
namespace Sg {

unsigned char igCompressedAnimationSequenceQS::getComponentChannels() const
{
    return _channels;
}

void igCompressedAnimationSequenceQS::removeTranslationChannel()
{
    _channels &= (unsigned char)~1;
    _compressedTranslationList = 0;
}

int igCompressedAnimationSequenceQS::getScaleCount() const
{
    return 0;
}

const igVec3f *igCompressedAnimationSequenceQS::getScale(int i) const
{
    return 0;
}

void igCompressedAnimationSequenceQS::removeScaleChannel()
{
}

long long igCompressedAnimationSequenceQS::getKeyframeTimeOffset()
{
    return 0;
}

/* Accessor: the sequence's reflected _animationDuration field (igUnsignedLongMetaField, +40). */
unsigned long long igCompressedAnimationSequenceQS::getDuration()
{
    return _animationDuration;
}

/* Setter: stores the sequence length (`_animationDuration`, an igUnsignedLongMetaField of the
 * reflected igCompressedAnimationSequenceQS). */
void igCompressedAnimationSequenceQS::setDuration(unsigned long long duration)
{
    _animationDuration = duration;
}

bool igCompressedAnimationSequenceQS::evaluateRotation(float *quaternion, long long time, int *cachedLastTimeFrame, int flags)
{
    float matrix[16];
    bool result = getMatrix(*(igMatrix44f *)matrix, time, cachedLastTimeFrame, flags);
    ((igQuaternionf *)quaternion)->setMatrix(*(igMatrix44f *)matrix);
    return result;
}
}
}

int igUnsignedIntList_GetMeta(void) {
    return (int)Gap::Core::igUnsignedIntList::getClassMeta();
}

int igCompiledTransform_GetMeta(void) {
    return ((int)g_igCompiledTransform_metaObject);
}

igMetaObject *igCompiledTransformList_GetMeta(void) {
    return g_igCompiledTransformList_metaObject;
}

int igDoubleList_GetMeta(void) {
    return (int)Gap::Core::igDoubleList::getClassMeta();
}

int igDoubleList_GetElementSize(void) {
    return 8;
}

int igIntList_BinaryInsert(igIntList *list, int *value) {
    int lo;
    int hi;
    int mid;
    int key;
    int count;
    int entry;
    count = list->_count;
    hi = count - 1;
    lo = 0;
    while (lo < hi) {
        key = *value;
        mid = (lo + hi) >> 1;
        entry = ((int *)list->_data)[mid];
        if (entry < key) {
            lo = mid + 1;
        } else if (key < entry) {
            hi = mid - 1;
        } else {
            return mid;
        }
    }
    if (!count) {
        return 0;
    }
    return ((int *)list->_data)[lo] < *value ? 1 + lo : lo;
}

int igCompiledTransformList_GetElementMeta(void) {
    return ((int)g_igCompiledTransform_metaObject);
}

void igDoubleList_TrimCapacity(Gap::Core::igDoubleList *list) {
    list->setCapacityToCount();
}
