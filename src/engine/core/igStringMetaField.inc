namespace Gap {
namespace Core {

void igStringMetaField::releaseDefaults()
{
    setDefault(0);
    igObject::releaseDefaults();
}

/* Post-construction defaults: the root's, then a default slot of its own. */
void igStringMetaField::initDefaults()
{
    igObject::initDefaults();
    setDefaultMemory(0);
}

int igStringMetaField::setMemoryByString(void *dstMem, const char *strVal, igDirectory *dir)
{
    igStringRef *string = (igStringRef *)dstMem;

    *string = strVal;
    return strlen(strVal);
}

/* The kit's inline set() is left out of line here (scenegraph's copy is the one retail keeps). */
void igStringMetaField::setFromMemory(igObject *object, const void *fieldStorage)
{
    set(object, *(const char *const *)fieldStorage);
}

igStringRef igStringMetaField::getStringFromMemory(const void *srcMem, igDirectory *dir)
{
    return *(const igStringRef *)srcMem;
}

/* Value storage size: one pointer. */
unsigned short igStringMetaField::computeSize()
{
    return 4;
}

void igStringMetaField::setDefault(const char *def)
{
    *(igStringRef *)_default = def;
}

int igStringMetaField::getIoSize(const igObject *obj) const
{
    const char *text;
    int size;
    int len;

    if (_persistent == 0) {
        return 0;
    }
    size = 0;
    text = get(obj);
    size += 4;
    if (text != 0) {
        len = strlen(text) + 1;
        size += (len + 3) & ~3;
    }
    return size;
}
}
}

/* The pool a temporary buffer for a field of `owner` comes from. */
static inline igMemoryPool *temporaryPool(const igObject *owner) {
    igMemoryPool *pool = owner->getMemoryPool();
    return g_useOwnerAllocator != 0 ? pool : igGetMemoryPool(kIGMemoryPoolHandleTemporary);
}

/* The raw form of a string field: a byte count, then the characters padded to a word. */
struct RawStringValue { int size; char text[4]; };

namespace Gap {
namespace Core {

/* Reads a string written by writeRawFieldMemory. Returns the bytes consumed. */
int igStringMetaField::readRawFieldMemory(void *fieldMem, const void *srcMem, igDirectory *dir, bool endianSwap) const
{
    int consumed = 0;
    igStringRef *string = (igStringRef *)fieldMem;
    RawStringValue *raw = (RawStringValue *)srcMem;
    int size = raw->size;
    if (endianSwap) {
        igIntMetaField::getMetaField()->endianSwapMemory(&size, 1);
    }
    consumed += 4;
    if (size > 0) {
        const char *p = raw->text;
        int remaining = size;
        while (remaining && *p) {
            remaining--;
            p++;
        }
        if (remaining != 0) {
            *string = raw->text;
        } else {
            char *copy = (char *)temporaryPool(this)->malloc(size + 1);
            memcpy(copy, raw->text, size);
            copy[size] = 0;
            *string = copy;
            temporaryPool(this)->free(copy);
        }
        consumed += size;
    } else {
        *string = (const char *)0;
    }
    return consumed;
}

int igStringMetaField::writeRawFieldMemory(const void *fieldMem, void *dstMem, igDirectory *dir, bool endianSwap) const
{
    char *const *v;
    char *cursor;
    int size;
    int len;

    v = (char *const *)fieldMem;
    cursor = (char *)dstMem;
    if (*v != 0) {
        len = strlen(*v) + 1;
        size = (len + 3) & ~3;
        *(int *)cursor = size;
        if (endianSwap) {
            igIntMetaField *d = igIntMetaField::getMetaField();
            d->endianSwapMemory((int *)cursor, 1);
        }
        cursor += 4;
        strcpy(cursor, *v);
        cursor += size;
    } else {
        *(int *)cursor = 0;
        cursor += 4;
    }
    return cursor - (char *)dstMem;
}

/* no-op value hook. */
void igStringMetaField::endianSwapMemory(void *mem, int nElts) const
{
}

/* no-op value hook. */
void igStringMetaField::endianSwap(igObject *obj) const
{
}

void igStringMetaField::resetByValue(igObject *src)
{
    set(src, getDefault());
}

void igStringMetaField::copyByValue(igObject *dst, const igObject *src)
{
    set(dst, get(src));
}

void igStringMetaField::copyByValueShallow(igObject *dst, const igObject *src)
{
    set(dst, get(src));
}

/* Null-aware lexical comparison: two nulls compare equal, null sorts before non-null, otherwise
 * strcmp. */
int igStringMetaField::compare(const igObject *obj1, const igObject *obj2) const
{
    const char *tokenA;
    const char *tokenB;

    tokenA = get(obj1);
    tokenB = get(obj2);
    if (tokenA == 0) {
        return -(tokenB != 0);
    }
    if (tokenB == 0) {
        return 1;
    }
    return strcmp(tokenA, tokenB);
}

void igStringMetaField::construct(igObject *src)
{
}

/* When the field is flagged _destruct, assigns a null token to the object's member, which releases
 * the string it held. */
void igStringMetaField::destruct(igObject *src)
{
    if (_destruct != 0) {
        set(src, igStringRef());
    }
}

bool igStringMetaField::isAlikeCompareExactly(const igObject *obj1, const igObject *obj2) const
{
    const char *left = get(obj1);
    const char *right = get(obj2);

    if (left == right) {
        return true;
    }
    if (!left || !right) {
        return false;
    }
    return !strcmp(left, right);
}

bool igStringMetaField::isAlikeCompareDeep(const igObject *obj1, const igObject *obj2) const
{
    const char *left = get(obj1);
    const char *right = get(obj2);

    if (left == right) {
        return true;
    }
    if (!left || !right) {
        return false;
    }
    return !strcmp(left, right);
}

bool igStringMetaField::isAlikeCompareShallow(const igObject *obj1, const igObject *obj2) const
{
    const char *left = get(obj1);
    const char *right = get(obj2);

    if (left == right) {
        return true;
    }
    if (!left || !right) {
        return false;
    }
    return !strcmp(left, right);
}

igStringMetaField::igStringMetaField(bool boot) : igRefMetaField(boot)
{
    new (this, 0) igStringMetaField;
}

igStringMetaField::igStringMetaField()
{
    _refCounted = 1;
    _shallowCopyMethod = 2;
    _destruct = 1;
}

igStringMetaField::igStringMetaField(const igStringMetaField &other) : igRefMetaField(other)
{
    _refCounted = other._refCounted;
}

void igStringMetaField::__bootstrapDestruct()
{
    igRefMetaField::__bootstrapDestruct();
}
}
}
