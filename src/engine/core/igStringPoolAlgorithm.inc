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
    igSemaphore *semaphore;
    igSemaphore *held;
    if (enable) {
        if (_objectLock == 0) {
            igMemoryPool *pool = Memory_GetCurrentAllocator();
            pool = g_useOwnerAllocator != 0 ? pool : igGetMemoryPool(kIGMemoryPoolHandleSystem);
            semaphore = igSemaphore::_instantiateFromPool(pool);
            semaphore->activate();
            _objectLock = semaphore;
        }
    } else {
        held = _objectLock;
        if (held != 0) {
            _objectLock = 0;
            held->release();
        }
    }
}

/* The interned `string`, with a reference added, or null. */
const char *igStringPoolAlgorithm::containsString(const char *string) {
    unsigned int position = 0;
    const char *location = 0;
    if (_objectLock != 0) {
        igResult waitResult = _objectLock->obtainResource(true);
    }
    searchForString(string, &location, &position);
    if (_objectLock != 0) {
        igResult signalResult = _objectLock->releaseResource();
    }
    return location;
}

/* Enters the new item of text `mem`. */
igStringPoolItem *igStringPoolAlgorithm::setString(igStringPoolItem *id, igStringPoolContainer *storage, const char *mem) {
    unsigned int position;
    const char *location;
    if (_objectLock != 0) {
        igResult waitResult = _objectLock->obtainResource(true);
    }
    id->set(storage);
    position = 0;
    location = 0;
    searchForString(mem, &location, &position);
    insert(id, position);
    if (_objectLock != 0) {
        igResult signalResult = _objectLock->releaseResource();
    }
    return id;
}

void igStringPoolAlgorithm::destruct(igStringPoolItemId id) {
    unsigned int position;
    const char *location;
    if (_objectLock != 0) {
        igResult waitResult = _objectLock->obtainResource(true);
    }
    position = 0;
    location = 0;
    searchForString(id->getString(), &location, &position);
    remove(position);
    if (_objectLock != 0) {
        igResult signalResult = _objectLock->releaseResource();
    }
}

/* Keeps the first empty container and deletes the ones after it. */
void igStringPoolAlgorithm::reportEmptyContainer(igStringPoolContainer *page) {
    if (_objectLock != 0) {
        igResult waitResult = _objectLock->obtainResource(true);
    }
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
    if (_objectLock != 0) {
        igResult signalResult = _objectLock->releaseResource();
    }
}

/* Binary search by falling powers of two. A match gets a reference; otherwise `position` is where the string goes. */
bool igStringPoolAlgorithm::searchForString(const char *string, const char **location, unsigned int *position) {
    unsigned int low;
    unsigned int step;
    unsigned int middle;
    igStringPoolItem *item;
    const char *text;
    int order;
    low = 0;
    for (step = _powerOfTwo; step != 0; step >>= 1) {
        middle = low + step;
        if (_count >= middle) {
            item = _items[middle - 1];
            text = item->getString();
            order = strcmp(string, text);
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
    unsigned int capacity;
    igStringPoolItem **slot;
    unsigned int grown;
    unsigned int step;
    unsigned int doubled;

    capacity = _capacity;
    if (_count == capacity) {
        grown = capacity * 2;
        _items = (igStringPoolItem **)igMemory::igRealloc((Gap::igMemoryRef)_items, grown * sizeof(igStringPoolItem *));
        _capacity = grown;
    }
    slot = _items + position;
    memmove(slot + 1, slot, (_count - position) * sizeof(igStringPoolItem *));
    _items[position] = item;
    _count = _count + 1;
    step = _powerOfTwo;
    doubled = step * 2;
    if (doubled <= _count) {
        doubled = (step != 0) ? doubled : 1;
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

igStringPoolContainer::igStringPoolContainer(igStringPoolContainer *previous, igStringPoolAlgorithm *items, unsigned int size) {
    _items = items;
    _next = 0;
    _previous = previous;
    _poolSize = size;
    _memoryPool = 0;
    _endOfMemoryPool = 0;
    _firstFreeBlock = 0;
    _maxAvailableSize = -1;
    _empty = true;
    initPool();
}

igStringPoolContainer::~igStringPoolContainer() {
    destroyPool();
}

/* Room for an item and `nonPaddedSize` bytes of text in the first container of the chain that has it, or in a new one
 * at its end. */
char *igStringPoolContainer::mallocString(unsigned int nonPaddedSize, igStringPoolContainer **pool, igStringPoolItem **id) {
    unsigned int bytes;
    char *block;
    igStringPoolContainer *container;
    unsigned int size;

    bytes = ((nonPaddedSize + 3) & ~3) + sizeof(igStringPoolItem);
    block = 0;
    container = this;
    for (;;) {
        int largest = container->_maxAvailableSize;
        if (!(largest >= 0 && bytes > (unsigned int)largest)) {
            block = container->reserveMemory(bytes);
        }
        if (block != 0) break;
        if (container->_next == 0) {
            size = _poolSize;
            if (size < bytes) {
                size = bytes;
            }
            container->_next = new (_items->getStringPool()->getMemoryPool()) igStringPoolContainer(container, _items, size);
        }
        container = container->_next;
    }
    *pool = container;
    container->_empty = false;
    *id = (igStringPoolItem *)block;
    return block + sizeof(igStringPoolItem);
}

/* Takes back an item without references. */
void igStringPoolContainer::internalRelease(const igStringPoolItem *id) {
    _items->destruct(id);
    freeMemory((char *)id, strlen(id->getString()) + sizeof(igStringPoolItem) + 1);
    if (_empty) {
        _items->reportEmptyContainer(this);
    }
}

/* The words before a free block's end. */
struct FreeBlockFooter {
    unsigned short next;
    unsigned short size;
};

void igStringPoolContainer::initPool() {
    _memoryPool = (char *)_items->getStringPool()->getMemoryPool()->malloc(_poolSize);
    _firstFreeBlock = _memoryPool + _poolSize;
    _endOfMemoryPool = _memoryPool + _poolSize;
    {
        FreeBlockFooter *end = (FreeBlockFooter *)_firstFreeBlock;
        end[-1].size = _poolSize >> 2;
        end[-1].next = 0;
    }
}

void igStringPoolContainer::destroyPool()
{
    igMemory::igFree((Gap::igMemoryRef)_memoryPool);
}

/* First fit, from the front of the block. */
char *igStringPoolContainer::reserveMemory(unsigned int paddedSize) {
    unsigned short wanted;
    unsigned short largest;
    unsigned short size;
    char *previous;
    char *block;
    unsigned short next;
    FreeBlockFooter *footer;
    char *memory;
    block = _firstFreeBlock;
    wanted = (paddedSize >> 2) & 0xFFFF;
    largest = 0;
    previous = 0;
    while (block != 0) {
        footer = (FreeBlockFooter *)(block - 4);
        size = footer->size;
        next = footer->next;
        if (size > largest) {
            largest = size;
        }
        if (!(wanted > size)) {
            memory = block - size * 4;
            if (wanted == size) {
                if (previous != 0) {
                    footer = (FreeBlockFooter *)(previous - 4);
                    if (next == 0) {
                        footer->next = 0;
                    } else {
                        footer->next += next;
                    }
                }
                if (block == _firstFreeBlock) {
                    if (next != 0) {
                        _firstFreeBlock = _firstFreeBlock + next * 4;
                    } else {
                        _firstFreeBlock = 0;
                    }
                }
            } else {
                footer->size -= wanted;
            }
            _maxAvailableSize = -1;
            return memory;
        }
        previous = block;
        if (next == 0) {
            block = 0;
        } else {
            block = block + next * 4;
        }
    }
    _maxAvailableSize = largest * 4;
    return 0;
}

/* Joins two free blocks that touch and returns the size of the whole; `previous` is the free block before them. */
int igStringPoolContainer::collapseFreeBlocks(char *previous, char *first, char *second) {
    if (first == _firstFreeBlock) {
        _firstFreeBlock = second;
    }
    {
        FreeBlockFooter *footer = (FreeBlockFooter *)first - 1;
        if (previous) {
            ((FreeBlockFooter *)previous)[-1].next += footer->next;
        }
        ((FreeBlockFooter *)second)[-1].size += footer->size;
        return ((FreeBlockFooter *)second)[-1].size * 4;
    }
}

/* Puts a block into the chain, in address order, and joins it with the free blocks beside it. */
void igStringPoolContainer::freeMemory(char *memory, unsigned int nonPaddedSize) {
    unsigned short words = (nonPaddedSize + 3) >> 2;
    int size = words * 4;
    char *end = memory + size;
    char *previous = 0;
    char *next = _firstFreeBlock;
    char *beforePrevious = 0;
    if (next == 0 || end < next) {
        _firstFreeBlock = end;
    } else {
        unsigned short link;
        for (next = _firstFreeBlock; next < end; next += link * 4) {
            link = ((FreeBlockFooter *)(next - 4))->next;
            beforePrevious = previous;
            previous = next;
            if (link == 0) {
                next = 0;
                break;
            }
        }
    }
    FreeBlockFooter *footer = (FreeBlockFooter *)(end - 4);
    footer->size = words;
    footer->next = next == 0 ? 0 : (next - end) >> 2;
    if (previous != 0) {
        ((FreeBlockFooter *)(previous - 4))->next = (end - previous) >> 2;
        if (end - size == previous) {
            size = collapseFreeBlocks(beforePrevious, previous, end);
            previous = beforePrevious;
        }
    }
    if (next != 0 && next - ((FreeBlockFooter *)(next - 4))->size * 4 == end) {
        size = collapseFreeBlocks(previous, end, next);
    }
    if (0 <= _maxAvailableSize && _maxAvailableSize < size) {
        _maxAvailableSize = size;
    }
    if (size == _poolSize) {
        _empty = true;
    }
}

void *igStringPoolContainer::operator new(unsigned int size, igMemoryPool *mp)
{
    return mp->malloc(size);
}

void igStringPoolContainer::operator delete(void *ptr)
{
    igMemory::igFree(ptr);
}
}
}
