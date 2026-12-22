namespace Gap {
namespace Core {
/* For a list made before the object system runs: after igObject's constructor with `boot`, the default constructor runs on the same
 * object. The list starts with room for four pointers. */
__internalNonRefCountedObjectList::__internalNonRefCountedObjectList(bool boot) : igObject(boot)
{
    new (this, 0) __internalNonRefCountedObjectList;
    _data = (igObject **)getMemoryPool()->malloc(16);
}

__internalNonRefCountedObjectList::__internalNonRefCountedObjectList()
{
    _data = 0;
    _count = 0;
}

__internalNonRefCountedObjectList::__internalNonRefCountedObjectList(const __internalNonRefCountedObjectList &other) : igObject(other)
{
    _count = other._count;
    if (other._data) {
        int size = _count * sizeof(igObject *);

        _data = (igObject **)getMemoryPool()->malloc(size);
        memcpy(_data, other._data, size);
    } else {
        _data = 0;
    }
}

void __internalNonRefCountedObjectList::__bootstrapDestruct()
{
    if (_data != 0) {
        getMemoryPool()->free(_data);
    }
    igObject::__bootstrapDestruct();
}

enum { kFirstCapacity = 4, kLargestGrowth = 512 };

/* Makes room for more than `capacity` objects: it doubles to 512, then grows by 512. The new places are empty. */
void __internalNonRefCountedObjectList::setCapacity(int capacity)
{
    if (capacity >= getCapacity()) {
        unsigned int old = _data == 0 ? 0 : ((Gap::igMemoryRef)_data)->getSize() / sizeof(igObject *);
        unsigned int size = old;

        if (old == 0) {
            size = kFirstCapacity;
        }
        while (capacity >= (int)size) {
            if ((int)size < kLargestGrowth) {
                size *= 2;
            } else {
                size += kLargestGrowth;
            }
        }
        _data = (igObject **)realloc(_data, size * sizeof(igObject *));
        char *cleared = (char *)_data;
        cleared += old * sizeof(igObject *);
        memset(cleared, 0, (size - old) * sizeof(igObject *));
    }
}

igObject *__internalNonRefCountedObjectList::search(igStringMetaField *field, const char *name) const
{
    for (int i = 0; i < _count; i++) {
        if (strcmp(field->get(_data[i]), name) == 0) {
            return _data[i];
        }
    }
    return 0;
}

int __internalNonRefCountedObjectList::find(const igObject *obj) const
{
    igObject **data = _data;
    int count = _count;

    for (int i = 0; i < count; i++) {
        if (data[i] == obj) {
            return i;
        }
    }
    return -1;
}

void __internalNonRefCountedObjectList::clean()
{
    for (int i = _count; i < getCapacity(); i++) {
        _data[i] = 0;
    }
}

void __internalNonRefCountedObjectList::insert(int index, igObject *obj)
{
    int count = _count;

    if (count >= getCapacity()) {
        setCapacity(count);
    }
    for (int i = _count; i > index; i--) {
        _data[i] = _data[i - 1];
    }
    _data[index] = obj;
    _count++;
}

void __internalNonRefCountedObjectList::setCount(int cnt)
{
    if (cnt >= getCapacity()) {
        setCapacity(cnt);
    }
    _count = cnt;
}

int __internalNonRefCountedObjectList::remove(int index)
{
    if (index < _count) {
        for (int i = index; i < _count - 1; i++) {
            _data[i] = _data[i + 1];
        }
        _count--;
        return index;
    }
    return -1;
}

int __internalNonRefCountedObjectList::append(igObject *obj)
{
    int count = _count;

    if (count >= getCapacity()) {
        setCapacity(count);
    }
    _data[_count] = obj;
    return _count++;
}

void __internalNonRefCountedObjectList::set(int index, igObject *obj)
{
    if (index >= getCapacity()) {
        setCapacity(index);
    }
    _data[index] = obj;
}

__internalObjectList::__internalObjectList(bool boot) : __internalNonRefCountedObjectList(boot)
{
}

__internalObjectList::__internalObjectList()
{
}

__internalObjectList::__internalObjectList(const __internalObjectList &other) : __internalNonRefCountedObjectList(other)
{
}

void __internalObjectList::__bootstrapDestruct()
{
    setCount(0);
    __internalNonRefCountedObjectList::__bootstrapDestruct();
}

void __internalObjectList::insert(int index, igObject *obj)
{
    igObject::ref(obj);
    __internalNonRefCountedObjectList::insert(index, obj);
}

void __internalObjectList::setCount(int cnt)
{
    int i = _count;

    if (cnt < i) {
        for (i--; i >= cnt; i--) {
            igObject::release(_data[i]);
        }
    }
    __internalNonRefCountedObjectList::setCount(cnt);
}

int __internalObjectList::append(igObject *obj)
{
    igObject::ref(obj);
    return __internalNonRefCountedObjectList::append(obj);
}

void __internalObjectList::set(int index, igObject *obj)
{
    igObject::ref(obj);
    igObject::release(_data[index]);
    __internalNonRefCountedObjectList::set(index, obj);
}
}
}
