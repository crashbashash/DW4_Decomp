namespace Gap {
namespace Core {

igInternalMemoryPoolList::igInternalMemoryPoolList()
{
    _size = 64;
    _count = 0;
    _data = (igMemoryPool **)ArkCore->getInitialMemoryPool()->malloc(_size * sizeof(igMemoryPool *));
    memset(_data, 0, _size * sizeof(igMemoryPool *));
}

igInternalMemoryPoolList::~igInternalMemoryPoolList()
{
    if (_data != 0) {
        ArkCore->getInitialMemoryPool()->free(_data);
    }
}

int igInternalMemoryPoolList::find(igMemoryPool *pool) const
{
    int count = _count;
    for (int i = 0; i < count; ++i) {
        if (_data[i] == pool) {
            return i;
        }
    }
    return -1;
}

void igInternalMemoryPoolList::append(igMemoryPool *pool)
{
    if (_count >= _size) {
        _size += 4;
        _data = (igMemoryPool **)ArkCore->getInitialMemoryPool()->realloc(_data, _size * sizeof(igMemoryPool *));
        memset(_data + (_size - 4), 0, 4 * sizeof(igMemoryPool *));
    }
    _data[_count++] = pool;
}

void *igInternalMemoryPoolList::operator new(size_t size)
{
    return ArkCore->getInitialMemoryPool()->malloc(size);
}

void igInternalMemoryPoolList::operator delete(void *ptr)
{
    ArkCore->getInitialMemoryPool()->free(ptr);
}
}
}
