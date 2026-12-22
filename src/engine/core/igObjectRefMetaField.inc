namespace Gap {
namespace Core {

void igObjectRefMetaField::releaseDefaults()
{
    setDefault(0);
    igObject::releaseDefaults();
}

void igObjectRefMetaField::initDefaults()
{
    igObject::initDefaults();
    setDefaultMemory(0);
}

void igObjectRefMetaField::set(igObject *obj, igObject *val) const
{
    igObject *value = val;
    igObject *old = get(obj);

    if (_refCounted || _destruct) {
        if (value != 0) {
            value->ref();
        }
        if (old != 0) {
        old->release();
    }
    }
    *(igObject **)((char *)obj + _offset) = value;
}

void igObjectRefMetaField::setFromMemory(igObject *object, const void *fieldStorage)
{
    set(object, *(igObject *const *)fieldStorage);
}

unsigned short igObjectRefMetaField::computeSize()
{
    return 4;
}

void igObjectRefMetaField::setDefault(igObject *val)
{
    igObject **slot;
    igObject *old;

    slot = (igObject **)_default;
    igObject::ref(val);
    old = *slot;
    if (old != 0) {
        old->release();
    }
    *slot = val;
}

int igObjectRefMetaField::readRawFieldMemory(void *fieldMem, const void *srcMem, igDirectory *dir, bool endianSwap) const
{
    int size;
    igObject *object;

    size = igRefMetaField::readRawFieldMemory(fieldMem, srcMem, dir, endianSwap);
    if (_refCounted || _destruct) {
        object = *(igObject **)fieldMem;
        if (object != 0) {
            object->ref();
        }
    }
    return size;
}

void igObjectRefMetaField::construct(igObject *src)
{
    igMemoryPool *pool;
    const char *name;
    igObject *child;

    if (!_construct) {
        return;
    }
    name = _poolName.p;
    if ((name != 0) && (*name != 0)) {
        pool = igGetMemoryPool(name);
        if (pool == 0) {
            pool = src->getMemoryPool();
        }
    } else {
        pool = src->getMemoryPool();
    }
    child = _metaObject->createInstance(pool);
    set(src, child);
    if ((_refCounted || _destruct) && (child != 0)) {
        child->release();
    }
}

void igObjectRefMetaField::destruct(igObject *src)
{
    igObject *child;

    if (_destruct) {
        child = get(src);
        if (child != 0) {
        child->release();
    }
    }
}

void igObjectRefMetaField::decommission(igObject *src)
{
    igObject *child;

    if (_refCounted) {
        child = get(src);
        if (child != 0) {
        child->release();
    }
    }
    igRefMetaField::decommission(src);
}

void igObjectRefMetaField::resetByValue(igObject *src)
{
    igObject *child;

    child = get(src);
    if (child != 0) {
        child->resetFields();
    }
}

void igObjectRefMetaField::resetByReference(igObject *src)
{
    set(src, *(igObject **)_default);
}

void igObjectRefMetaField::copyByReference(igObject *dst, const igObject *src)
{
    set(dst, get(src));
}

void igObjectRefMetaField::copyByValue(igObject *dst, const igObject *src)
{
    igObject *to;
    igObject *from;
    igObject *copy;

    to = get(dst);
    from = get(src);
    if (to != 0 || from != 0) {
        if (to != 0 && from != 0) {
            from->clean();
            to->copyDeep(from);
            return;
        }
        if (to == 0) {
            from->clean();
            copy = from->createCopy(kDeepCopy);
            set(dst, copy);
            if (_destruct == 0 && copy != 0) {
                copy->release();
            }
        } else if (from == 0) {
            set(dst, 0);
        }
    }
}

void igObjectRefMetaField::copyByValueShallow(igObject *dst, const igObject *src)
{
    igObject *to;
    igObject *from;
    igObject *copy;

    to = get(dst);
    from = get(src);
    if ((to != 0) || (from != 0)) {
        if ((to != 0) && (from != 0)) {
            to->copyShallow(from);
            return;
        }
        if (to == 0) {
            copy = from->createCopy(kShallowCopy);
            set(dst, copy);
            if ((_destruct == 0) && (copy != 0)) {
                copy->release();
            }
        } else if (from == 0) {
            set(dst, 0);
        }
    }
}

void igObjectRefMetaField::copyByReset(igObject *dst, const igObject *src)
{
    igObject *child;

    child = get(dst);
    if (child != 0) {
        child->resetFields();
    }
}

/* Prints `<indent><field> = 0x<value>`, then the referenced object's own fields when `depth` asks
 * for them. */
void igObjectRefMetaField::print(const igObject *src, unsigned int deep, const char *indent)
{
    igObject *referenced;

    IG_PRINTF(("%s%s = 0x%x\n", indent, getFieldName(), get(src)));
    if (deep != 0) {
        referenced = get(src);
        if (referenced != 0) {
            referenced->printFields(deep, indent);
        }
    }
}

void igObjectRefMetaField::traverse(igObject *obj, igVisitMetaFieldFuncRef visitFunc, void *traversalData)
{
    igObject *child;

    child = get(obj);
    if (child != 0) {
        child->traverseFields(visitFunc, traversalData);
    }
}

int igObjectRefMetaField::compare(const igObject *obj1, const igObject *obj2) const
{
    int offset;

    offset = _offset;
    return *(const int *)((const char *)obj1 + offset) - *(const int *)((const char *)obj2 + offset);
}

bool igObjectRefMetaField::isAlikeCompareExactly(const igObject *obj1, const igObject *obj2) const
{
    igObject *refA;
    igObject *refB;

    refA = get(obj1);
    refB = get(obj2);
    if (refA == refB) {
        return 1;
    }
    if ((refA == 0) || (refB == 0)) {
        return 0;
    }
    return refA->isAlikeExactly(refB);
}

bool igObjectRefMetaField::isAlikeCompareDeep(const igObject *obj1, const igObject *obj2) const
{
    igObject *refA;
    igObject *refB;

    refA = get(obj1);
    refB = get(obj2);
    if (refA == refB) {
        return 1;
    }
    if ((refA == 0) || (refB == 0)) {
        return 0;
    }
    return refA->isAlikeDeep(refB);
}

bool igObjectRefMetaField::isAlikeCompareShallow(const igObject *obj1, const igObject *obj2) const
{
    igObject *refA;
    igObject *refB;

    refA = get(obj1);
    refB = get(obj2);
    if (refA == refB) {
        return 1;
    }
    if ((refA == 0) || (refB == 0)) {
        return 0;
    }
    return refA->isAlikeShallow(refB);
}

igObjectRefMetaField::igObjectRefMetaField(bool boot) : igRefMetaField(boot)
{
    new (this, 0) igObjectRefMetaField;
}

igObjectRefMetaField::igObjectRefMetaField()
{
    _refCounted = 1;
    _metaObject = 0;
}

igObjectRefMetaField::igObjectRefMetaField(const igObjectRefMetaField &other) : igRefMetaField(other)
{
    _refCounted = other._refCounted;
    _metaObject = other._metaObject;
}

void igObjectRefMetaField::__bootstrapDestruct()
{
    igRefMetaField::__bootstrapDestruct();
}
}
}
