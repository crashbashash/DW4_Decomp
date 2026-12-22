namespace Gap {
namespace Core {

igInternalMemoryPoolList::igInternalMemoryPoolList()
{
    _size = 64;
    _count = 0;
    _data = (igMemoryPoolView **)g_objectSystem->bootstrapPool->malloc(_size * sizeof(igMemoryPoolView *));
    memset(_data, 0, _size * sizeof(igMemoryPoolView *));
}

igInternalMemoryPoolList::~igInternalMemoryPoolList()
{
    if (_data != 0) {
        g_objectSystem->bootstrapPool->free(_data);
    }
}

int igInternalMemoryPoolList::find(igMemoryPoolView *pool) const
{
    int count = _count;
    for (int i = 0; i < count; ++i) {
        if (_data[i] == pool) {
            return i;
        }
    }
    return -1;
}

/* A full list grows by four slots; every slot past the count is null. */
void igInternalMemoryPoolList::append(igMemoryPoolView *pool)
{
    if (_count >= _size) {
        _size += 4;
        _data = (igMemoryPoolView **)g_objectSystem->bootstrapPool->realloc(_data, _size * sizeof(igMemoryPoolView *));
        memset(_data + (_size - 4), 0, 4 * sizeof(igMemoryPoolView *));
    }
    _data[_count++] = pool;
}

void *igInternalMemoryPoolList::operator new(size_t size)
{
    return g_objectSystem->bootstrapPool->malloc(size);
}

void igInternalMemoryPoolList::operator delete(void *ptr)
{
    g_objectSystem->bootstrapPool->free(ptr);
}
}
}
