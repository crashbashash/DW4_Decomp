namespace Gap {
namespace Core {

unsigned short igMemoryRefMetaField::computeSize()
{
    return 4;
}

void igMemoryRefMetaField::setDefault(void *val)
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
        igMemory::igFree((Gap::igMemoryRef)(*(void **)((char *)src + _offset)));
        *(void **)((char *)src + _offset) = 0;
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
    data = *(igObject ***)((char *)obj + _offset);
    if (!data) {
        return;
    }
    n = ((Gap::igMemoryRef)data)->getSize() >> 2;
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
    data = *(igObject ***)((char *)obj + _offset);
    if (!data) {
        return;
    }
    n = ((Gap::igMemoryRef)data)->getSize() >> 2;
    for (i = 0; i < n; i++) {
        value = data[i];
        if (value) {
            value->release();
        }
    }
}

void igMemoryRefMetaField::resetByValue(igObject *src)
{
    void *value;
    void *result;

    releaseObjects(src);
    if (_releaseOnReset) {
        value = *(void **)((char *)src + _offset);
        if (value) {
            ((Gap::igMemoryRef)value)->release();
        }
    }
    value = *(void **)_default;
    result = value ? ((Gap::igMemoryRef)value)->createCopy() : 0;
    *(void **)((char *)src + _offset) = result;
    refObjects(src);
}

void igMemoryRefMetaField::copyByValue(igObject *dst, const igObject *src)
{
    int copy;

    releaseObjects(dst);
    if (_releaseOnCopy != 0) {
        int owned = *(int *)((char *)dst + _offset);
        if (owned != 0) {
            ((Gap::igMemoryRef)owned)->release();
        }
    }
    {
        int buffer = *(int *)((const char *)src + _offset);
        if (buffer != 0) {
            copy = (int)((Gap::igMemoryRef)buffer)->createCopy();
        } else {
            copy = 0;
        }
        *(int *)((char *)dst + _offset) = copy;
    }
    if (_memType != 0) {
        if (_memType->isOfType(igObjectRefMetaField::getClassMeta()) != 0) {
            int from = *(int *)((const char *)src + _offset);
            int to = *(int *)((char *)dst + _offset);
            if (from != 0 && to != 0) {
                unsigned n = ((Gap::igMemoryRef)from)->getSize() >> 2;
                int i;
                for (i = 0; i < (int)n; i++) {
                    igObject *e = *(igObject **)(from + i * 4);
                    int clone = 0;
                    if (e != 0) {
                        clone = (int)e->cloneViaMetadata(1);
                    }
                    *(int *)(to + i * 4) = clone;
                }
            }
        } else if (_memType->isOfType(igMemoryRefMetaField::getClassMeta()) != 0) {
            int from = *(int *)((const char *)src + _offset);
            int to = *(int *)((char *)dst + _offset);
            unsigned n = ((Gap::igMemoryRef)from)->getSize() >> 2;
            int i;
            for (i = 0; i < (int)n; i++) {
                int e = *(int *)(from + i * 4);
                int clone;
                if (e != 0) {
                    clone = (int)((Gap::igMemoryRef)e)->createCopy();
                } else {
                    clone = 0;
                }
                *(int *)(to + i * 4) = clone;
            }
        }
    }
}

void igMemoryRefMetaField::copyByValueShallow(igObject *dst, const igObject *src)
{
    void *old;
    void *value;
    void *copy;

    releaseObjects(dst);
    if (_releaseOnCopy) {
        old = *(void **)((char *)dst + _offset);
        if (old) {
            ((Gap::igMemoryRef)old)->release();
        }
    }
    value = *(void **)((const char *)src + _offset);
    copy = value ? ((Gap::igMemoryRef)value)->createCopy() : 0;
    *(void **)((char *)dst + _offset) = copy;
    refObjects(dst);
}

void igMemoryRefMetaField::print(const igObject *src, unsigned int deep, const char *indent)
{
    unsigned int count;
    unsigned int elementSize;
    int buffer;
    int i;

    buffer = *(int *)((const char *)src + _offset);
    IG_PRINTF(("%s%s = 0x%x\n", indent, getFieldName(), buffer));
    if (deep != 0 && buffer != 0) {
        elementSize = _memType->computeTypeSize();
        count = ((Gap::igMemoryRef)buffer)->getSize() / elementSize;
        if (_memType->isOfType(igObjectRefMetaField::getClassMeta()) != 0) {
            for (i = 0; i < (int)count; i++) {
                igObject *e = *(igObject **)(buffer + i * 4);
                if (e != 0) {
                    e->printFields(deep, (int)indent);
                }
            }
        }
    }
}

void igMemoryRefMetaField::traverse(igObject *obj, void *visitFunc, void *traversalData)
{
    igObject **elements;
    unsigned int count;
    int i;
    igObject *element;

    if (_memType->isOfType(igObjectRefMetaField::getClassMeta()) != 0) {
        elements = *(igObject ***)((char *)obj + _offset);
        if (elements != 0) {
            count = ((Gap::igMemoryRef)elements)->getSize() >> 2;
            for (i = 0; i < (int)count; i++) {
                element = elements[i];
                if (element != 0) {
                    element->trimCapacity();
                    elements[i]->traverseFields((Visitor)visitFunc, traversalData);
                }
            }
        }
    }
}
}
}

