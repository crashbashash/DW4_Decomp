namespace Gap {
namespace Core {

void igStringMetaField::releaseDefaults()
{
    setDefault(0);
    igObject::releaseDefaults();
}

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

void igStringMetaField::setFromMemory(igObject *object, const void *fieldStorage)
{
    set(object, *(const char *const *)fieldStorage);
}

igStringRef igStringMetaField::getStringFromMemory(const void *srcMem, igDirectory *dir)
{
    return *(const igStringRef *)srcMem;
}

unsigned short igStringMetaField::computeSize()
{
    return sizeof(void *);
}

void igStringMetaField::setDefault(const char *def)
{
    *(igStringRef *)_default = def;
}

int igStringMetaField::getIoSize(const igObject *obj) const
{
    if (!_persistent) {
        return 0;
    }
    int size = 0;
    const char *text = get(obj);
    size += 4;
    if (text != 0) {
        int len = strlen(text) + 1;
        size += (len + 3) & ~3;
    }
    return size;
}
}
}

/* The pool a temporary buffer for a field of `owner` comes from. */
static inline igMemoryPool *temporaryPool(const igObject *owner) {
    igMemoryPool *pool = owner->getMemoryPool();
    return g_useOwnerAllocator ? pool : igGetMemoryPool(kIGMemoryPoolHandleTemporary);
}

/* The raw form of a string field: a byte count, then the characters padded to a word. */
struct RawStringValue {
    int size;
    char text[4];   /* as many as `size` says */
};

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
    consumed += sizeof(raw->size);
    if (size > 0) {
        const char *cursor = raw->text;
        int remaining = size;
        while (remaining && *cursor) {
            remaining--;
            cursor++;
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
    char *const *string = (char *const *)fieldMem;
    char *cursor = (char *)dstMem;
    if (*string != 0) {
        int length = strlen(*string) + 1;
        int size = (length + 3) & ~3;
        *(int *)cursor = size;
        if (endianSwap) {
            igIntMetaField *intField = igIntMetaField::getMetaField();
            intField->endianSwapMemory((int *)cursor, 1);
        }
        cursor += 4;
        strcpy(cursor, *string);
        cursor += size;
    } else {
        *(int *)cursor = 0;
        cursor += 4;
    }
    return cursor - (char *)dstMem;
}

void igStringMetaField::endianSwapMemory(void *mem, int nElts) const
{
}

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

/* As strcmp; a null sorts before every text. */
int igStringMetaField::compare(const igObject *obj1, const igObject *obj2) const
{
    const char *tokenA = get(obj1);
    const char *tokenB = get(obj2);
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

void igStringMetaField::destruct(igObject *src)
{
    if (_destruct) {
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

/* For an object made before the object system runs (_instantiateFromPool): the default constructor, run on this same object.
 * `boot` only tells the constructors apart. */
igStringMetaField::igStringMetaField(bool boot) : igRefMetaField(boot)
{
    new (this, 0) igStringMetaField;
}

igStringMetaField::igStringMetaField()
{
    _refCounted = true;
    _shallowCopyMethod = igMetaField::kCopyByValueShallow;
    _destruct = true;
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
