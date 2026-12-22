namespace Gap {
namespace Core {

igInternalStringPool::igInternalStringPool() : _items(0), _storage(0), _poolSize(0x4000), _memoryPool(0) {
    igMemoryPool *pool = _memoryPool;
    pool = g_useOwnerAllocator != 0 ? pool : igGetMemoryPool(kIGMemoryPoolHandleString);
    _memoryPool = pool;
    if (_memoryPool == 0) {
        _memoryPool = igMemoryPool::getCurrentMemoryPool();
    }
    _items = new (_memoryPool) igStringPoolAlgorithm(this, 1024);
    _storage = new (_memoryPool) igStringPoolContainer(0, _items, _poolSize);
}

igInternalStringPool::~igInternalStringPool() {
    removeStringPool();
    delete _items;
}

void igInternalStringPool::removeStringPool() {
    igStringPoolContainer *container = _storage;
    while (container != 0) {
        igStringPoolContainer *removed = container;
        container = container->getNext();
        delete removed;
    }
}

/* The interned copy of `string`, with a reference for the caller. */
const char *igInternalStringPool::setString(const char *string)
{
    igStringPoolItem *item;
    igStringPoolContainer *container;
    const char *text;
    int size;

    if (string == 0) {
        return 0;
    }
    item = 0;
    text = _items->containsString(string);
    if (text == 0) {
        container = 0;
        size = strlen(string) + 1;
        text = _storage->mallocString(size, &container, &item);
        memcpy((char *)text, string, size);
        _items->setString(item, container, text);
    }
    return text;
}

void *igInternalStringPool::operator new(unsigned int size) {
    return igGetMemoryPool(kIGMemoryPoolHandleString)->malloc(size);
}

void igInternalStringPool::operator delete(void *ptr) {
    igGetMemoryPool(kIGMemoryPoolHandleString)->free(ptr);
}
}
}
