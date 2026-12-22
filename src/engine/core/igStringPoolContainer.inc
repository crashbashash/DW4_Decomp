namespace Gap {
namespace Core {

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
