namespace Gap {
namespace Core {
unsigned short igMemoryRefMetaField::computeSize()
{
    return 4;
}

void igMemoryRefMetaField::setDefault(igMemoryRef val)
{
    setDefaultMemory(&val);
}

/* Allocates the array the field points at when the field asks for it: _memSize rounded up to whole elements, from the
 * pool the field names, else from the owning object's. */
void igMemoryRefMetaField::construct(igObject *src)
{
    igMemoryPool *pool;

    if (_construct) {
        unsigned int elementSize = _memType->computeSize() & 0xFFFF;
        const char *poolName = _poolName.p;
        unsigned int elementCount = (_memSize + elementSize - 1) / elementSize;
        if (poolName != 0 && *poolName != 0) {
            pool = igGetMemoryPool(poolName);
            if (pool == 0) {
                pool = src->getMemoryPool();
            }
        } else {
            pool = src->getMemoryPool();
        }
        allocateFieldMemory(src, elementCount, pool);
    }
}

void igMemoryRefMetaField::destruct(igObject *src)
{
    if (_destruct) {
        releaseObjects(src);
        igMemory::igFree(get(src));
        set(src, 0);
    }
}

void igMemoryRefMetaField::refObjects(igObject *obj)
{
    if (!_refCounted) {
        return;
    }
    if (!_memType) {
        return;
    }
    if (!_memType->isOfType(igObjectRefMetaField::getClassMeta())) {
        return;
    }
    igObject **data = (igObject **)get(obj);
    if (!data) {
        return;
    }
    int count = ((igMemoryRef)data)->getSize() / sizeof(igObject *);
    for (int i = 0; i < count; i++) {
        igObject *value = data[i];
        if (value) {
            value->ref();
        }
    }
}

void igMemoryRefMetaField::releaseObjects(igObject *obj)
{
    if (!_refCounted) {
        return;
    }
    if (!_memType) {
        return;
    }
    if (!_memType->isOfType(igObjectRefMetaField::getClassMeta())) {
        return;
    }
    igObject **data = (igObject **)get(obj);
    if (!data) {
        return;
    }
    int count = ((igMemoryRef)data)->getSize() / sizeof(igObject *);
    for (int i = 0; i < count; i++) {
        igObject *value = data[i];
        if (value) {
            value->release();
        }
    }
}

void igMemoryRefMetaField::resetByValue(igObject *src)
{
    igMemoryRef value;

    releaseObjects(src);
    if (_releaseOnReset) {
        value = get(src);
        if (value) {
            value->release();
        }
    }
    value = getDefault();
    set(src, value ? value->createCopy() : 0);
    refObjects(src);
}

void igMemoryRefMetaField::copyByValue(igObject *dst, const igObject *src)
{
    igMemoryRef value;

    releaseObjects(dst);
    if (_releaseOnCopy) {
        value = get(dst);
        if (value != 0) {
            value->release();
        }
    }
    value = get(src);
    set(dst, value ? value->createCopy() : 0);
    if (_memType != 0) {
        if (_memType->isOfType(igObjectRefMetaField::getClassMeta()) != 0) {
            igObject **from = (igObject **)get(src);
            igObject **to = (igObject **)get(dst);
            if (from != 0 && to != 0) {
                unsigned count = ((igMemoryRef)from)->getSize() / sizeof(igObject *);
                for (int i = 0; i < (int)count; i++) {
                    igObject *element = from[i];
                    igObject *clone = 0;
                    if (element != 0) {
                        clone = element->createCopy(kDeepCopy);
                    }
                    to[i] = clone;
                }
            }
        } else if (_memType->isOfType(igMemoryRefMetaField::getClassMeta()) != 0) {
            igMemoryRef *from = (igMemoryRef *)get(src);
            igMemoryRef *to = (igMemoryRef *)get(dst);
            unsigned count = ((igMemoryRef)from)->getSize() / sizeof(igMemoryRef);
            for (int i = 0; i < (int)count; i++) {
                igMemoryRef element = from[i];
                to[i] = element ? element->createCopy() : 0;
            }
        }
    }
}

void igMemoryRefMetaField::copyByValueShallow(igObject *dst, const igObject *src)
{
    igMemoryRef value;

    releaseObjects(dst);
    if (_releaseOnCopy) {
        value = get(dst);
        if (value) {
            value->release();
        }
    }
    value = get(src);
    set(dst, value ? value->createCopy() : 0);
    refObjects(dst);
}

void igMemoryRefMetaField::print(const igObject *src, unsigned int deep, const char *indent)
{
    unsigned int count;

    igObject **buffer = (igObject **)get(src);
    IG_PRINTF(("%s%s = 0x%x\n", indent, getFieldName(), buffer));
    if (deep != 0 && buffer != 0) {
        unsigned int elementSize = _memType->computeTypeSize();
        count = ((igMemoryRef)buffer)->getSize() / elementSize;
        if (_memType->isOfType(igObjectRefMetaField::getClassMeta()) != 0) {
            for (int i = 0; i < (int)count; i++) {
                igObject *element = buffer[i];
                if (element != 0) {
                    element->printFields(deep, indent);
                }
            }
        }
    }
}

void igMemoryRefMetaField::traverse(igObject *obj, igVisitMetaFieldFuncRef visitFunc, void *traversalData)
{
    if (_memType->isOfType(igObjectRefMetaField::getClassMeta()) != 0) {
        igObject **elements = (igObject **)get(obj);
        if (elements != 0) {
            unsigned int count = ((igMemoryRef)elements)->getSize() / sizeof(igObject *);
            for (int i = 0; i < (int)count; i++) {
                igObject *element = elements[i];
                if (element != 0) {
                    element->clean();
                    elements[i]->traverseFields(visitFunc, traversalData);
                }
            }
        }
    }
}

igResult igMemoryRefMetaField::allocateFieldMemory(igObject *object, unsigned int number, igMemoryPool *pool) {
    unsigned int bytes = number * _memType->computeSize();
    int alignment = (unsigned short)_memType->computeRequiredAlignment();
    igMemoryRef data = (igMemoryRef)pool->mallocAligned(bytes, alignment);
    if (!data) {
        return g_resultFailure;
    }
    if (_memType->isOfType(igRefMetaField::getClassMeta())) {
        memset(data, 0, bytes);
    }
    set(object, data);
    return g_resultSuccess;
}

void igMemoryRefMetaField::setAlignmentType(const char *name) {
    if (name == 0) {
        _alignmentType = -1;
        return;
    }
    igSmartPointer<igStringObjList> names(igIGBResource->_alignmentStrings);
    int count = names ? names->_count : 0;
    for (int i = 0; i < count; i++) {
        if (strcmp(names->get(i)->getBuffer(), name) == 0) {
            _alignmentType = i;
            return;
        }
    }
}

int igMemoryRefMetaField::addToDirectory(igObject *obj, igDirectory *dir)
{
    unsigned int count;
    igMemoryRef memory;
    int ref;

    if (!_persistent) {
        return -1;
    }
    memory = get(obj);
    if (memory == 0) {
        return -1;
    }
    if (_memType->isOfType(igMemoryRefMetaField::getClassMeta()) != 0) {
        count = memory->getSize() / sizeof(void *);
        ref = dir->addMemoryRef(this, memory, _memType, _alignmentType, 0, igDirEntry::kLocal, 1);
        for (int i = 0; i < (int)count; i++) {
            void *element = ((void **)memory)[i];
            if (element != 0) {
                dir->addMemoryRef(this, element, 0, _alignmentType, 0, igDirEntry::kLocal, 1);
            }
        }
        return ref;
    }
    if (_memType->isOfType(igObjectRefMetaField::getClassMeta()) != 0) {
        ref = dir->addMemoryRef(this, memory, _memType, _alignmentType, 0, igDirEntry::kLocal, _refCounted);
        return ref;
    }
    return dir->addMemoryRef(this, memory, _memType, _alignmentType, 0, igDirEntry::kLocal, 1);
}

bool igMemoryRefMetaField::isAlikeCompareExactly(const igObject *obj1, const igObject *obj2) const
{
    return get(obj1) == get(obj2);
}

bool igMemoryRefMetaField::isAlikeCompareDeep(const igObject *obj1, const igObject *obj2) const
{
    int size;
    igObject **firstObjects;

    if (_memType->isOfType(igObjectRefMetaField::getClassMeta()) == 0) {
        return isAlikeCompareShallow(obj1, obj2);
    }
    firstObjects = (igObject **)get(obj1);
    igObject **secondObjects = (igObject **)get(obj2);
    if (firstObjects == secondObjects) {
        return 1;
    }
    if (firstObjects == 0 || secondObjects == 0) {
        return 0;
    }
    size = (int)((igMemoryRef)firstObjects)->getSize();
    if (size != (int)((igMemoryRef)secondObjects)->getSize()) {
        return 0;
    }
    for (int i = 0; i < size; i++) {
        if (firstObjects[i]->isAlikeDeep(secondObjects[i]) == false) {
            return 0;
        }
    }
    return 1;
}

int igMemoryRefMetaField::readRawFieldMemory(void *fieldMem, const void *srcMem, igDirectory *dir, bool endianSwap) const
{
    int index;
    void **out = (void **)fieldMem;
    int raw;

    if (dir != 0 && (raw = *(const int *)srcMem) != -1) {
        index = raw;
        if (endianSwap) {
            igIntMetaField::getMetaField()->endianSwapMemory(&index, 1);
        }
        igMemoryDirEntry *entry = (igMemoryDirEntry *)dir->get(index);
        if (entry != 0) {
            *out = entry->_ref;
            if (_memType == 0 && this != _MetaField) {
                ((igMemoryRefMetaField *)this)->_memType = entry->_memType;
            }
        } else {
            *out = 0;
        }
    } else {
        *out = 0;
    }
    return 4;
}

bool igMemoryRefMetaField::isAlikeCompareShallow(const igObject *obj1, const igObject *obj2) const
{
    int size;

    char *firstBytes = (char *)get(obj1);
    char *secondBytes = (char *)get(obj2);
    if (firstBytes == secondBytes) {
        return 1;
    }
    if (firstBytes == 0 || secondBytes == 0) {
        return 0;
    }
    size = (int)((igMemoryRef)firstBytes)->getSize();
    if (size != (int)((igMemoryRef)secondBytes)->getSize()) {
        return 0;
    }
    for (int i = 0; i < size; i++) {
        if (firstBytes[i] != secondBytes[i]) {
            return 0;
        }
    }
    return 1;
}

void igMemoryRefMetaField::setPool(const char *poolName)
{
    _poolName = poolName;
}

const char *igMemoryRefMetaField::getPool()
{
    return _poolName.p;
}
}
}

namespace Gap {
namespace Core {
igMemoryRefMetaField::igMemoryRefMetaField(bool boot) : igRefMetaField(boot)
{
    new (this, 0) igMemoryRefMetaField;
}
}
}

namespace Gap {
namespace Core {
igMemoryRefMetaField::igMemoryRefMetaField()
{
    _refCounted = 1;
    _memSize = 0;
    _memType = 0;
    _resetMethod = igMetaField::kResetByNoReset;
    _releaseOnReset = 1;
    _releaseOnCopy = 1;
    _alignmentType = -1;
    _shallowCopyMethod = igMetaField::kCopyByValueShallow;
}
}
}

namespace Gap {
namespace Core {
igMemoryRefMetaField::igMemoryRefMetaField(const igMemoryRefMetaField &other) : igRefMetaField(other)
{
    _refCounted = other._refCounted;
    _memType = other._memType;
    _memSize = other._memSize;
    _resetMethod = other._resetMethod;
    _releaseOnReset = other._releaseOnReset;
    _releaseOnCopy = other._releaseOnCopy;
    _alignmentType = other._alignmentType;
}

void igMemoryRefMetaField::__bootstrapDestruct()
{
    igRefMetaField::__bootstrapDestruct();
}
}
}
