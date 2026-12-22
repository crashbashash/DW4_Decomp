namespace Gap {
namespace Core {

int igMemoryDictionary::getCapacity()
{
    return _capacity;
}

void igMemoryDictionary::setCapacity(int capacity)
{
    _capacity = capacity;
}

void igMemoryDictionary::activate()
{
    _memoryEntries->setCapacity(_capacity * 2);
    _memoryEntries->setCount(_capacity * 2);
    reset();
}

void igMemoryDictionary::deactivate()
{
    _memoryEntries->setCount(0);
    _memoryEntries->setCapacity(0);
    _count = 0;
    _cachedIndex = 0;
}

bool igMemoryDictionary::isActive() const
{
    return _capacity != 0;
}

void igMemoryDictionary::reset()
{
    int size = _memoryEntries->getCount() / 2;
    MemoryEntry *entry = (MemoryEntry *)_memoryEntries->getArray();
    _memoryEntries->setAll(0);
    _count = 0;
    _cachedIndex = 0;
    for (int i = 0; i < size; i++) {
        entry->poolIndex = kUnusedEntry;
        entry++;
    }
}

int igMemoryDictionary::getCount() const
{
    return _count;
}

/* The pool the block at `address` came from; the entry found last is looked at first. */
igResult igMemoryDictionary::find(const void *address, int &poolIndex)
{
    const MemoryEntry *entry = &((const MemoryEntry *)_memoryEntries->getArray())[_cachedIndex];
    if (entry->address == address) {
        poolIndex = entry->poolIndex;
        return g_resultSuccess;
    }
    int index = hash(address);
    int size = _memoryEntries->getCount() / 2;
    int tries = 0;
    igResult result = g_resultFailure;
    entry = &((const MemoryEntry *)_memoryEntries->getArray())[index];
    do {
        if (entry->address == address) {
            poolIndex = entry->poolIndex;
            result = g_resultSuccess;
            _cachedIndex = index;
            break;
        }
        if (entry->poolIndex == kUnusedEntry) {
            break;
        }
        index++;
        if (index >= size) {
            entry = (const MemoryEntry *)_memoryEntries->getArray();
            index = 0;
        } else {
            entry++;
        }
        tries++;
    } while (tries < size);
    return result;
}

igResult igMemoryDictionary::add(const void *address, int poolIndex)
{
    int tries = 0;
    int size = _memoryEntries->getCount() / 2;
    int maxTries = size / 2;
    if (size != 0) {
        int index = hash(address);
        igUnsignedIntListNoClean *entries = _memoryEntries;
        MemoryEntry *entry = &((MemoryEntry *)entries->getArray())[index];
        do {
            if (entry->address == address) {
                entry->poolIndex = poolIndex;
                return g_resultSuccess;
            }
            if (entry->address == 0) {
                entry->address = address;
                entry->poolIndex = poolIndex;
                _count++;
                if (tries >= maxTries) {
                    return rehash(size * 2);
                }
                return g_resultSuccess;
            }
            index++;
            if (index >= size) {
                entry = (MemoryEntry *)entries->getArray();
                index = 0;
            } else {
                entry++;
            }
            tries++;
        } while (tries < size);
    }
    return g_resultFailure;
}

igResult igMemoryDictionary::remove(const void *address)
{
    int tries = 0;
    int size = _memoryEntries->getCount() / 2;
    if (size != 0) {
        int index = hash(address);
        MemoryEntry *entry = (MemoryEntry *)_memoryEntries->getArray() + index;
        MemoryEntry *next;
        for (;;) {
            index++;
            next = entry + 1;
            if (index >= size) {
                next = (MemoryEntry *)_memoryEntries->getArray();
                index = 0;
            }
            if (entry->address == address) {
                entry->address = 0;
                _count--;
                if (next->poolIndex == kUnusedEntry) {
                    entry->poolIndex = kUnusedEntry;
                } else {
                    entry->poolIndex = kRemovedEntry;
                }
                break;
            }
            if (entry->poolIndex == kUnusedEntry) {
                return g_resultFailure;
            }
            tries++;
            entry = next;
            if (tries >= size) {
                return g_resultFailure;
            }
        }
    }
    return g_resultSuccess;
}

int igMemoryDictionary::hash(const void *address) const
{
    unsigned int capacity = _capacity;
    if (capacity != 0) {
        return (unsigned int)address % capacity;
    }
    return 0;
}

/* Gives the dictionary `size` entries and enters the present ones again. */
igResult igMemoryDictionary::rehash(int size)
{
    igSmartPointer<igUnsignedIntListNoClean> previous(_memoryEntries.p, kRetainReference);
    int count = previous->getCount();
    const MemoryEntry *entry = (const MemoryEntry *)previous->getArray();
    _capacity = size;
    _cachedIndex = 0;
    _memoryEntries = igUnsignedIntListNoClean::_instantiateRefFromPool(getMemoryPool());
    _memoryEntries->setCapacity(_capacity * 2);
    if (_memoryEntries->getArray() == 0) {
        return g_resultFailure;
    }
    _memoryEntries->setCount(_capacity * 2);
    _memoryEntries->setAll(0);
    _count = 0;
    for (int i = 0; i < count; i += 2, entry++) {
        if (entry->address != 0) {
            add(entry->address, entry->poolIndex);
        }
    }
    return g_resultSuccess;
}

void igMemoryDirEntry::setMemType(igMetaField *type)
{
    __internalObjectList *l;
    int i;
    int n;
    igObjectDispatchView *o;
    igMetaObject *r;

    _memType = (int)type;
    if (type != 0) {
        l = (__internalObjectList *)igMetaField::getMetaFieldTypes();
        n = l->_count;
        for (i = 0; i < n; i++) {
            o = ((igObjectDispatchView **)l->_data)[i];
            r = o->GetMeta();
            if (r == type->getMeta()) {
                _memTypeIndex = i;
                return;
            }
        }
    }
}
}
}

