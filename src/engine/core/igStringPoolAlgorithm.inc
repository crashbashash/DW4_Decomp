namespace Gap {
namespace Core {

igStringPoolAlgorithm::igStringPoolAlgorithm(igInternalStringPool *pool, unsigned int size) {
    _pool = pool;
    _count = 0;
    _powerOfTwo = 0;
    _capacity = size;
    _items = (igStringPoolItem **)pool->getMemoryPool()->malloc(size * sizeof(igStringPoolItem *));
    _emptyPages = 0;
}

igStringPoolAlgorithm::~igStringPoolAlgorithm() {
    igMemory::igFree((Gap::igMemoryRef)_items);
}

igSemaphore *igStringPoolAlgorithm::_objectLock;

void igStringPoolAlgorithm::enableLock(bool enable) {
    if (enable) {
        if (_objectLock == 0) {
            igMemoryPool *pool = Memory_GetCurrentAllocator();
            pool = g_useOwnerAllocator ? pool : igGetMemoryPool(kIGMemoryPoolHandleSystem);
            igSemaphore *semaphore = igSemaphore::_instantiateFromPool(pool);
            semaphore->activate();
            _objectLock = semaphore;
        }
    } else {
        igSemaphore *held = _objectLock;
        if (held != 0) {
            _objectLock = 0;
            held->release();
        }
    }
}

/* Every access holds the lock, once enableLock has made it. */
static inline void lock(igSemaphore *const &objectLock)
{
    if (objectLock != 0) {
        igResult waitResult = objectLock->obtainResource(true);
    }
}

static inline void unlock(igSemaphore *const &objectLock)
{
    if (objectLock != 0) {
        igResult signalResult = objectLock->releaseResource();
    }
}

/* The interned `string`, with a reference added, or null. */
const char *igStringPoolAlgorithm::containsString(const char *string) {
    unsigned int position = 0;
    const char *location = 0;
    lock(_objectLock);
    searchForString(string, &location, &position);
    unlock(_objectLock);
    return location;
}

/* Enters a new string, which containsString did not find: its item `id` is told the container its text lies in, and goes
 * into the list of items, which is sorted by text. The search for the text `mem` finds nothing here either; it gives the
 * position where the item belongs. */
igStringPoolItem *igStringPoolAlgorithm::setString(igStringPoolItem *id, igStringPoolContainer *storage, const char *mem) {
    unsigned int position;
    const char *location;
    lock(_objectLock);
    id->set(storage);
    position = 0;
    location = 0;
    searchForString(mem, &location, &position);
    insert(id, position);
    unlock(_objectLock);
    return id;
}

void igStringPoolAlgorithm::destruct(igStringPoolItemId id) {
    unsigned int position;
    const char *location;
    lock(_objectLock);
    position = 0;
    location = 0;
    searchForString(id->getString(), &location, &position);
    remove(position);
    unlock(_objectLock);
}

/* Keeps the first empty container and deletes the ones after it. */
void igStringPoolAlgorithm::reportEmptyContainer(igStringPoolContainer *page) {
    lock(_objectLock);
    if (_emptyPages > 0) {
        if (page == _pool->getContainer()) {
            _pool->setContainer(_pool->getContainer()->getNext());
        } else {
            page->getPrevious()->setNext(page->getNext());
        }
        delete page;
    } else {
        _emptyPages++;
    }
    unlock(_objectLock);
}

/* Binary search by falling powers of two. A match gets a reference; otherwise `position` is where the string goes. */
bool igStringPoolAlgorithm::searchForString(const char *string, const char **location, unsigned int *position) {
    unsigned int low = 0;
    for (unsigned int step = _powerOfTwo; step != 0; step >>= 1) {
        unsigned int middle = low + step;
        if (_count >= middle) {
            igStringPoolItem *item = _items[middle - 1];
            const char *text = item->getString();
            int order = strcmp(string, text);
            if (order == 0) {
                item->ref();
                *location = text;
                *position = middle - 1;
                return true;
            }
            if (order > 0) {
                low = middle;
            }
        }
    }
    *position = low;
    return false;
}

void igStringPoolAlgorithm::remove(unsigned int position) {
    igStringPoolItem **slot = _items + position;
    --_count;
    memmove(slot, slot + 1, (_count - position) * sizeof(igStringPoolItem *));
    if (_count < _powerOfTwo) _powerOfTwo >>= 1;
}

void igStringPoolAlgorithm::insert(igStringPoolItem *item, unsigned int position) {
    unsigned int step;

    unsigned int capacity = _capacity;
    if (_count == capacity) {
        unsigned int grown = capacity * 2;
        _items = (igStringPoolItem **)igMemory::igRealloc((Gap::igMemoryRef)_items, grown * sizeof(igStringPoolItem *));
        _capacity = grown;
    }
    igStringPoolItem **slot = _items + position;
    memmove(slot + 1, slot, (_count - position) * sizeof(igStringPoolItem *));
    _items[position] = item;
    _count = _count + 1;
    step = _powerOfTwo;
    unsigned int doubled = step * 2;
    if (doubled <= _count) {
        doubled = step != 0 ? doubled : 1;
        _powerOfTwo = doubled;
    }
}

void *igStringPoolAlgorithm::operator new(unsigned int size, igMemoryPool *mp)
{
    return mp->malloc(size);
}

void igStringPoolAlgorithm::operator delete(void *ptr)
{
    igMemory::igFree(ptr);
}
}
}
