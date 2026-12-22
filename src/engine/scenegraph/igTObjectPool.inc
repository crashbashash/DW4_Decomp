namespace Gap {
namespace Sg {

/* Makes room for _capabilityIncrease more objects and fills it with new ones. */
void igObjectPool::grow(igObject *(*create)(igMemoryPoolView *pool))
{
    const int capacity = _capabilityIncrease + getCount();
    setCount(capacity);
    igMemoryPoolView *memoryPool = getMemoryPool();
    for (int i = _freeIndex; i < capacity; i++) {
        igObject *object = create(memoryPool);
        set(i, object);
        object->release();
    }
}

/* Moves an object behind the ones in use, where allocate finds it again. */
void igObjectPool::deallocate(igObject *obj)
{
    const int index = find(obj, 0);
    if (index >= 0) {
        if (_resetMode) {
            igObject_ResetFields((igObjectDispatchView *)obj);
        }
        _freeIndex--;
        const int last = _freeIndex;
        if (last != index) {
            swap(last, index);
        }
    }
}
}
}
