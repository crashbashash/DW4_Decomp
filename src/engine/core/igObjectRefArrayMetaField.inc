namespace Gap {
namespace Core {

void igObjectRefArrayMetaField::endianSwapMemory(void *mem, int num) const
{
    igObjectRefMetaField::getMetaField()->endianSwapMemory(mem, getNum() * num);
}

void igObjectRefArrayMetaField::set(igObject *obj, int index, igObject *val) const
{
    igObject *value = val;
    igObject *old = get(obj, index);

    if (_refCounted) {
        if (value != 0) {
            value->ref();
        }
        if (old != 0) {
            old->release();
        }
    }
    ((igObject **)((char *)obj + _offset))[index] = value;
}

int igObjectRefArrayMetaField::readRawFieldMemory(void *fieldMem, const void *srcMem, igDirectory *dir, bool endianSwap) const
{
    igObject **field = (igObject **)fieldMem;
    const char *src = (const char *)srcMem;
    const char *start = src;
    int i;

    for (i = 0; i < getNum(); i++) {
        src += igObjectRefMetaField::readRawFieldMemory(field, src, dir, endianSwap);
        field++;
    }
    return src - start;
}

void igObjectRefArrayMetaField::construct(igObject *src)
{
    igObject *element;
    igMemoryPool *pool;
    int i;
    const char *name;

    if (_construct) {
        name = _poolName.p;
        if ((name != 0) && (*name != 0)) {
            pool = igGetMemoryPool(name);
            if (pool == 0) {
                pool = src->getMemoryPool();
            }
        } else {
            pool = src->getMemoryPool();
        }
        for (i = 0; i < getNum(); i++) {
            element = _metaObject->createInstance(pool);
            set(src, i, element);
            if (_refCounted) {
                element->release();
            }
        }
    }
}

void igObjectRefArrayMetaField::destruct(igObject *src)
{
    int i;
    igObject *element;

    if (_destruct) {
        for (i = 0; i < getNum(); i++) {
            element = get(src, i);
            if (element != 0) {
                element->release();
            }
        }
    }
}

void igObjectRefArrayMetaField::decommission(igObject *src)
{
    int i;
    igObject *element;

    if (_persistent) {
        if (_refCounted) {
            for (i = 0; i < getNum(); i++) {
                element = get(src, i);
                if (element != 0) {
                    element->release();
                }
            }
        }
        igRefMetaField::decommission(src);
    }
}

void igObjectRefArrayMetaField::resetByValue(igObject *src)
{
    int i;
    igObject *element;

    for (i = 0; i < getNum(); i++) {
        element = get(src, i);
        if (element != 0) {
            element->resetFields();
        }
    }
}

void igObjectRefArrayMetaField::resetByReference(igObject *src)
{
    int i;

    for (i = 0; i < getNum(); i++) {
        set(src, i, ((igObject **)_default)[i]);
    }
}

void igObjectRefArrayMetaField::copyByReference(igObject *dst, const igObject *src)
{
    int i;

    for (i = 0; i < getNum(); i++) {
        set(dst, i, get(src, i));
    }
}

void igObjectRefArrayMetaField::copyByValue(igObject *dst, const igObject *src)
{
    int i = 0;

    while (i < getNum()) {
        igObject *to = get(dst, i);
        igObject *from = get(src, i);

        if (to == 0 && from == 0) break;
        if (to != 0 && from != 0) {
            to->copyDeep(from);
        } else if (to == 0) {
            set(dst, i, from->createCopy(kDeepCopy));
        } else if (from == 0) {
            to->release();
            set(dst, i, 0);
        }
        i++;
    }
}

void igObjectRefArrayMetaField::copyByValueShallow(igObject *dst, const igObject *src)
{
    int i;
    igObject *to;
    igObject *from;

    i = 0;
    while (i < getNum()) {
        to = get(dst, i);
        from = get(src, i);
        if (to != 0 || from != 0) {
            if (to != 0 && from != 0) {
                to->copyShallow(from);
            } else if (to == 0) {
                set(dst, i, from->createCopy(kDeepCopy));
            } else if (from == 0) {
                to->release();
                set(dst, i, 0);
            }
            i += 1;
        } else {
            break;
        }
    }
}

void igObjectRefArrayMetaField::copyByReset(igObject *dst, const igObject *src)
{
    int i;

    for (i = 0; i < getNum(); i++) {
        igObject *element = get(dst, i);

        if (element != 0) {
            element->resetFields();
        }
    }
}

int igObjectRefArrayMetaField::writeRawFieldMemory(const void *fieldMem, void *dstMem, igDirectory *dir, bool endianSwap) const
{
    const igObject **field = (const igObject **)fieldMem;
    char *dst = (char *)dstMem;
    char *start = dst;
    int i;

    for (i = 0; i < getNum(); i++) {
        dst += igObjectRefMetaField::writeRawFieldMemory(field, dst, dir, endianSwap);
        field++;
    }
    return ((dst - start) + 3) & ~3;
}

unsigned short igObjectRefArrayMetaField::computeSize()
{
    return getNum() * sizeof(igObject *);
}

void igObjectRefArrayMetaField::traverse(igObject *obj, igVisitMetaFieldFuncRef visitFunc, void *traversalData)
{
    igObject *element;
    int i;

    for (i = 0; i < getNum(); i++) {
        element = get(obj, i);
        if (element != 0) {
            element->traverseFields(visitFunc, traversalData);
        }
    }
}

bool igObjectRefArrayMetaField::isAlikeCompareExactly(const igObject *obj1, const igObject *obj2) const
{
    int i;

    for (i = 0; i < getNum(); i++) {
        igObject *a = get(obj1, i);
        igObject *b = get(obj2, i);

        if (a != b) {
            if (a == 0 || b == 0) {
                return false;
            }
            if (a->isAlikeExactly(b) == false) {
                return false;
            }
        }
    }
    return true;
}

bool igObjectRefArrayMetaField::isAlikeCompareDeep(const igObject *obj1, const igObject *obj2) const
{
    int i;

    for (i = 0; i < getNum(); i++) {
        igObject *a = get(obj1, i);
        igObject *b = get(obj2, i);

        if (a != b) {
            if (a == 0 || b == 0) {
                return false;
            }
            if (a->isAlikeDeep(b) == false) {
                return false;
            }
        }
    }
    return true;
}

bool igObjectRefArrayMetaField::isAlikeCompareShallow(const igObject *obj1, const igObject *obj2) const
{
    int i;

    for (i = 0; i < getNum(); i++) {
        igObject *a = get(obj1, i);
        igObject *b = get(obj2, i);

        if (a != b) {
            if (a == 0 || b == 0) {
                return false;
            }
            if (a->isAlikeShallow(b) == false) {
                return false;
            }
        }
    }
    return true;
}
}
}
