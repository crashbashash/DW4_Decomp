namespace Gap {
namespace Core {

void igStringRefList::releaseDefaults()
{
    releaseStrings(0, _count);
    _count = 0;
    Parent::releaseDefaults();
}

void igStringRefList::setCount(int newCount)
{
    const int count = _count;
    if (newCount <= count) {
        releaseStrings(newCount, count - newCount);
        _count = newCount;
        return;
    }
    Parent::setCount(newCount);
    memset((char **)_data + count, 0, (newCount - count) * 4);
}
}
}

