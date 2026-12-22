namespace Gap {
namespace Core {
igInternalStringPool *igInternalStringPool::_defaultStringPool;

/* Its strings lie in containers of 16 KB, and a list with room for 1024 of them at first finds them again; all from the
 * pool for strings, or from the current one before there is any. */
igInternalStringPool::igInternalStringPool() : _items(0), _storage(0), _poolSize(0x4000), _memoryPool(0) {
    igMemoryPool *pool = _memoryPool;
    pool = g_useOwnerAllocator ? pool : igGetMemoryPool(kIGMemoryPoolHandleString);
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
    if (string == 0) {
        return 0;
    }
    igStringPoolItem *item = 0;
    const char *text = _items->containsString(string);
    if (text == 0) {
        igStringPoolContainer *container = 0;
        int size = strlen(string) + 1;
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
