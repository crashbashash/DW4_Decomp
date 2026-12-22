namespace Gap {
namespace Sg {

/* Takes over a sequence's keys in 16 bits each: a component as its place in the channel's range, a time as sign and
 * magnitude in units of 2^23 ns. */
void igCompressedAnimationSequenceQS::configure(igTransformSequence1_5 *transSeq)
{
    float minimum;
    float range;
    int count = transSeq->getKeyFrameCount();
    unsigned char channels = transSeq->getComponentChannels();
    minimum = 0.0f;
    range = 0.0f;
    _animationDuration = transSeq->getDuration();
    _playMode = transSeq->_playMode;
    _channels = channels;
    if (channels & IG_MATH_TRANSFORM_TRANSLATION) {
        _interpolationMethod[0] = transSeq->getInterpolationMethod(IG_MATH_TRANSFORM_TRANSLATION);
    }
    if (channels & IG_MATH_TRANSFORM_QUATERNION_ROTATION) {
        _interpolationMethod[1] = transSeq->getInterpolationMethod(IG_MATH_TRANSFORM_QUATERNION_ROTATION);
    }
    if (channels & IG_MATH_TRANSFORM_TRANSLATION) {
        if (_compressedTranslationList == 0) {
            igMemoryPoolView *pool = getMemoryPool();
            _compressedTranslationList.release();
            _compressedTranslationList.p = igUnsignedShortList::_instantiateFromPool(pool);
        }
        _compressedTranslationList->setCount(count * 3);
        _compressedTranslationList->setCapacityToCount();
        igCompressVec3fList(transSeq->getTranslationList(), (unsigned short *)_compressedTranslationList->_data, &minimum, &range);
        _translationBase = minimum;
        _translationRangeOverMaxUShort = (1.0f / 65535.0f) * range;
    }
    if (channels & IG_MATH_TRANSFORM_QUATERNION_ROTATION) {
        if (_compressedQuaternionList == 0) {
            igMemoryPoolView *pool = getMemoryPool();
            _compressedQuaternionList.release();
            _compressedQuaternionList.p = igUnsignedShortList::_instantiateFromPool(pool);
        }
        _compressedQuaternionList->setCount(count * 4);
        _compressedQuaternionList->setCapacityToCount();
        igCompressVec4fList(transSeq->getQuaternionList(), (short *)_compressedQuaternionList->_data, &minimum, &range);
        _quaternionBase = minimum;
        _quaternionRangeOverMaxUShort = (1.0f / 65535.0f) * range;
    }
    if (_compressedTimeList == 0) {
        igMemoryPoolView *pool = getMemoryPool();
        _compressedTimeList.release();
        _compressedTimeList.p = igUnsignedShortList::_instantiateFromPool(pool);
    }
    _compressedTimeList->setCount(count);
    _compressedTimeList->setCapacityToCount();
    for (int i = 0; i < count; i++) {
        setTimeAsLong(i, transSeq->getTimeAsLong(i));
    }
}
}
}
