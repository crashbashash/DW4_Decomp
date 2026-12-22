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

/* Allocates the array a memory-reference field points at, if the field is constructed
 * (_construct). The element count is memSize rounded up to whole elements of the element type's
 * size (element-size virtual, low 16 bits); the pool name picks a named allocator, falling back to
 * the owning object's allocator when the name is empty or unknown. */
void igMemoryRefMetaField::construct(igObject *src)
{
    igMemoryPool *pool;
    const char *poolName;
    unsigned int elementCount;
    unsigned int elementSize;

    if (_construct != 0) {
        elementSize = _memType->computeSize() & 0xFFFF;
        poolName = _poolName.p;
        elementCount = ((_memSize + elementSize) - 1) / elementSize;
        if ((poolName != 0) && (*poolName != 0)) {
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
    igObject **data;
    int n;
    int i;
    igObject *value;

    if (!_refCounted) {
        return;
    }
    if (!_memType) {
        return;
    }
    if (!_memType->isOfType(igObjectRefMetaField::getClassMeta())) {
        return;
    }
    data = (igObject **)get(obj);
    if (!data) {
        return;
    }
    n = ((igMemoryRef)data)->getSize() >> 2;
    for (i = 0; i < n; i++) {
        value = data[i];
        if (value) {
            value->ref();
        }
    }
}

void igMemoryRefMetaField::releaseObjects(igObject *obj)
{
    igObject **data;
    int n;
    int i;
    igObject *value;

    if (!_refCounted) {
        return;
    }
    if (!_memType) {
        return;
    }
    if (!_memType->isOfType(igObjectRefMetaField::getClassMeta())) {
        return;
    }
    data = (igObject **)get(obj);
    if (!data) {
        return;
    }
    n = ((igMemoryRef)data)->getSize() >> 2;
    for (i = 0; i < n; i++) {
        value = data[i];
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
    if (_releaseOnCopy != 0) {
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
                unsigned n = ((igMemoryRef)from)->getSize() >> 2;
                int i;
                for (i = 0; i < (int)n; i++) {
                    igObject *e = from[i];
                    igObject *clone = 0;
                    if (e != 0) {
                        clone = e->createCopy(kDeepCopy);
                    }
                    to[i] = clone;
                }
            }
        } else if (_memType->isOfType(igMemoryRefMetaField::getClassMeta()) != 0) {
            igMemoryRef *from = (igMemoryRef *)get(src);
            igMemoryRef *to = (igMemoryRef *)get(dst);
            unsigned n = ((igMemoryRef)from)->getSize() >> 2;
            int i;
            for (i = 0; i < (int)n; i++) {
                igMemoryRef e = from[i];
                to[i] = e ? e->createCopy() : 0;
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
    unsigned int elementSize;
    igObject **buffer;
    int i;

    buffer = (igObject **)get(src);
    IG_PRINTF(("%s%s = 0x%x\n", indent, getFieldName(), buffer));
    if (deep != 0 && buffer != 0) {
        elementSize = _memType->computeTypeSize();
        count = ((igMemoryRef)buffer)->getSize() / elementSize;
        if (_memType->isOfType(igObjectRefMetaField::getClassMeta()) != 0) {
            for (i = 0; i < (int)count; i++) {
                igObject *e = buffer[i];
                if (e != 0) {
                    e->printFields(deep, indent);
                }
            }
        }
    }
}

void igMemoryRefMetaField::traverse(igObject *obj, igVisitMetaFieldFuncRef visitFunc, void *traversalData)
{
    igObject **elements;
    unsigned int count;
    int i;
    igObject *element;

    if (_memType->isOfType(igObjectRefMetaField::getClassMeta()) != 0) {
        elements = (igObject **)get(obj);
        if (elements != 0) {
            count = ((igMemoryRef)elements)->getSize() >> 2;
            for (i = 0; i < (int)count; i++) {
                element = elements[i];
                if (element != 0) {
                    element->clean();
                    elements[i]->traverseFields(visitFunc, traversalData);
                }
            }
        }
    }
}

igResult igMemoryRefMetaField::allocateFieldMemory(igObject *object, unsigned int number, igMemoryPool *pool) {
    unsigned int bytes = number * (unsigned short)_memType->computeSize();
    int alignment = (unsigned short)_memType->computeRequiredAlignment();
    igMemoryRef data = (igMemoryRef)pool->mallocAligned(bytes, alignment);
    if (!data) {
        return g_resultFailure;
    }
    /* Reference-typed elements start zeroed; other element types keep the allocator's contents. */
    if (_memType->isOfType(igRefMetaField::getClassMeta())) {
        memset(data, 0, bytes);
    }
    set(object, data);
    return g_resultSuccess;
}

void igMemoryRefMetaField::setAlignmentType(const char *name) {
    int i;
    int n;
    if (name == 0) {
        _alignmentType = -1;
        return;
    }
    igSmartPointer<igStringObjList> names(igIGBResource->_alignmentStrings);
    n = names ? names->_count : 0;
    for (i = 0; i < n; i++) {
        if (strcmp(names->get(i)->getBuffer(), name) == 0) {
            _alignmentType = i;
            return;
        }
    }
}

int igMemoryRefMetaField::addToDirectory(igObject *obj, igDirectory *dir)
{
    unsigned int n;
    igMemoryRef p;
    int ref;
    int i;

    if (_persistent == 0) {
        return -1;
    }
    p = get(obj);
    if (p == 0) {
        return -1;
    }
    if (_memType->isOfType(igMemoryRefMetaField::getClassMeta()) != 0) {
        n = p->getSize() >> 2;
        ref = dir->addMemoryRef(this, p, _memType, _alignmentType, 0, 0, 1);
        for (i = 0; i < (int)n; i++) {
            void *e = ((void **)p)[i];
            if (e != 0) {
                dir->addMemoryRef(this, e, 0, _alignmentType, 0, 0, 1);
            }
        }
        return ref;
    }
    if (_memType->isOfType(igObjectRefMetaField::getClassMeta()) != 0) {
        ref = dir->addMemoryRef(this, p, _memType, _alignmentType, 0, 0, _refCounted);
        return ref;
    }
    return dir->addMemoryRef(this, p, _memType, _alignmentType, 0, 0, 1);
}

bool igMemoryRefMetaField::isAlikeCompareExactly(const igObject *obj1, const igObject *obj2) const
{
    return get(obj1) == get(obj2);
}

bool igMemoryRefMetaField::isAlikeCompareDeep(const igObject *obj1, const igObject *obj2) const
{
    int n;
    igObject **a;
    igObject **b;
    int i;

    if (_memType->isOfType(igObjectRefMetaField::getClassMeta()) == 0) {
        return isAlikeCompareShallow(obj1, obj2);
    }
    a = (igObject **)get(obj1);
    b = (igObject **)get(obj2);
    if (a == b) {
        return 1;
    }
    if (a == 0 || b == 0) {
        return 0;
    }
    n = (int)((igMemoryRef)a)->getSize();
    if (n != (int)((igMemoryRef)b)->getSize()) {
        return 0;
    }
    for (i = 0; i < n; i++) {
        if (a[i]->isAlikeDeep(b[i]) == false) {
            return 0;
        }
    }
    return 1;
}

int igMemoryRefMetaField::readRawFieldMemory(void *fieldMem, const void *srcMem, igDirectory *dir, bool endianSwap) const
{
    struct { int w0; } index;
    void **out = (void **)fieldMem;
    int raw;
    igMemoryDirEntry *entry;

    if (dir != 0 && (raw = *(const int *)srcMem) != -1) {
        index.w0 = raw;
        if (endianSwap) {
            igIntMetaField::getMetaField()->endianSwapMemory(&index.w0, 1);
        }
        entry = (igMemoryDirEntry *)dir->get(index.w0);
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
    int n;
    char *a;
    char *b;
    int i;

    a = (char *)get(obj1);
    b = (char *)get(obj2);
    if (a == b) {
        return 1;
    }
    if (a == 0 || b == 0) {
        return 0;
    }
    n = (int)((igMemoryRef)a)->getSize();
    if (n != (int)((igMemoryRef)b)->getSize()) {
        return 0;
    }
    for (i = 0; i < n; i++) {
        if (a[i] != b[i]) {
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

/* Run the base-class constructor, point the descriptor at its own vtable and
 * clear the two reference members, then (for a live object) apply the field
 * defaults with igMemoryRefMetaField_Init. */
namespace Gap {
namespace Core {

igMemoryRefMetaField::igMemoryRefMetaField(bool boot) : igRefMetaField(boot)
{
    new (this, 0) igMemoryRefMetaField;
}
}
}

/* Default values of a memory-reference descriptor: reference counted, no size
 * or memory type, reset method 3, release on reset and on copy, alignment
 * type -1 and shallow-copy method 2. */
namespace Gap {
namespace Core {

igMemoryRefMetaField::igMemoryRefMetaField()
{
    _refCounted = 1;
    _memSize = 0;
    _memType = 0;
    _resetMethod = 3;
    _releaseOnReset = 1;
    _releaseOnCopy = 1;
    _alignmentType = -1;
    _shallowCopyMethod = 2;
}
}
}

/* Copy the reference layer, stamp the memory-reference vtable and clear the two borrowed
 * references (_memTypeRef, _poolName), then copy the ref-counting, memory type/size, reset,
 * release and alignment settings. */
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
