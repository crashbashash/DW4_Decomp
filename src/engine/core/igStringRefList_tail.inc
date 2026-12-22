static inline int getStringPool(void) {
    int p;
    if (g_stringPool == 0) {
        p = ((int)StringPool_Allocate(0x10));
        if (p != 0) {
            p = ((int)StringPool_Construct((StringPool *)p));
        }
        g_stringPool = (StringPool *)p;
    }
    return (int)g_stringPool;
}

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

