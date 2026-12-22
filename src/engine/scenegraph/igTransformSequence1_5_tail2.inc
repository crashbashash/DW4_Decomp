namespace Gap {
namespace Sg {

igQuaternionfList *igTransformSequence::getQuaternionList() {
    return _quatList;
}

igVec3fList *igTransformSequence1_5::getTranslationList() {
    return _xlateList;
}

int igTransformSequence1_5::getKeyFrameCount() const {
    return _timeListLong->getCount();
}

void igCompressedAnimationSequenceQS::setTimeAsLong(int i, long long time)
{
    /* matching construct: variant sweep — the address is built in steps on one pointer; indexing the list takes other
     * registers */
    unsigned short *stored;
    int offset = i << 1;
    unsigned char *data = _compressedTimeList->_data;
    data = data + offset;
    stored = (unsigned short *)data;
    *stored = 0;
    if (time < 0) {
        time = -time;
        *stored |= 0x8000;
    }
    *stored |= (time >> 0x17) & 0xFFFF;
}
}
}
