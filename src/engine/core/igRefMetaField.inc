namespace Gap {
namespace Core {

int igRefMetaField::setMemoryByString(void *dstMem, const char *strVal, igDirectory *dir)
{
    return 0;
}

igStringRef igRefMetaField::getStringFromMemory(const void *srcMem, igDirectory *dir)
{
    return igStringRef();
}

unsigned short igRefMetaField::computeSize()
{
    return sizeof(void *);
}

void igRefMetaField::commission(igObject *src)
{
    void *dst = getWritableMemory(src);
    memset(dst, 0, computeSize());
}

void igRefMetaField::decommission(igObject *src)
{
    void *dst = getWritableMemory(src);
    memset(dst, 0, computeSize());
}

int igRefMetaField::readRawFieldMemory(void *fieldMem, const void *srcMem, igDirectory *dir, bool endianSwap) const
{
    void **object = (void **)fieldMem;
    int stored;

    if (dir != 0 && (stored = *(const int *)srcMem, (stored != -1))) {
        int index = stored;
        if (endianSwap) {
            igIntMetaField::getMetaField()->endianSwapMemory(&index, 1);
        }
        igDirEntry *entry = dir->get(index);
        if (entry != 0) {
            *object = entry->_ref;
        } else {
            *object = 0;
        }
    } else {
        *object = 0;
    }
    return 4;
}
}
}


/* Writes the directory index of the referenced object, or -1 for none. A reference to an object
 * the directory does not hold is reported each time, until the answer to the report is "not again". */
namespace Gap {
namespace Core {

int igRefMetaField::writeRawFieldMemory(const void *fieldMem, void *dstMem, igDirectory *dir, bool endianSwap) const {
    int *index = (int *)dstMem;
    if (dir != 0 && *(const int *)fieldMem != 0) {
        igDirEntry *entry = dir->fastFindRefEntry(*(void *const *)fieldMem);
        if (*(const int *)fieldMem != 0 && entry == 0) {
            if (_parentMetaObject != 0) {
                IG_REPORT_ALWAYS(ERROR, ("%s->%s(%s)->writeRawFieldMem()0x%x[0] = 0x%x,Not in directory\nDid you modify the object after adding it to the directory ?\n",
                    _parentMetaObject->getName(), getFieldName(), getMeta()->getName(), fieldMem, (unsigned int)*(const int *)fieldMem));
            } else {
                IG_REPORT_ALWAYS(ERROR, ("%s->writeRawFieldMem()0x%x[0] = 0x%x,Not in directory\nDid you modify an object after adding it to the directory ?\n",
                    getMeta()->getName(), fieldMem, (unsigned int)*(const int *)fieldMem));
            }
        }
        if (entry != 0) {
            *index = entry->_index;
        } else {
            *index = -1;
        }
    } else {
        *index = -1;
    }
    if (endianSwap) {
        endianSwapMemory(index, 1);
    }
    return 4;
}
}
}

/* What follows the next `ch` in the text, 0 when there is none. */
static char *skipPastChar(char *s, char ch) {
    while (*s != ch && *s != 0 && *s != -1) {
        s++;
    }
    char *rest = s + 1;
    if (*s != ch) {
        rest = 0;
    }
    return rest;
}

char g_igRefMetaField_defaultArrayPrefix;

namespace Gap {
namespace Core {

/* The text of `num` references: for each the header `hdr`, filled up with blanks to `fieldIndent` characters, and the
 * index of the entry that `dir` has for the object, -1 without one.
 * Two bugs of the original: `mem` is never moved on, so every element looks up the first reference; and `cursor` is not
 * moved behind a "Reference[ ]", so the next element writes over it. Of several, the text has all headers one behind the
 * other and the first reference once, at the end. */
igStringRef igRefMetaField::convertMemoryToString(const void *mem, int num, igDirectory *dir, const char *hdr, int fieldIndent)
{
    char item[256];
    char itemFormat[32];

    if (hdr == 0) {
        hdr = &g_igRefMetaField_defaultArrayPrefix;
    }
    if (fieldIndent == -1) {
        fieldIndent = strlen(hdr) + 5; /* the column of the values: five behind the header */
    }
    sprintf(itemFormat, "%%-%ds", fieldIndent);
    igMemoryPool *pool = getMemoryPool();
    pool = g_useOwnerAllocator ? pool : igGetMemoryPool(kIGMemoryPoolHandleTemporary);
    char *buffer = (char *)pool->malloc(num * (strlen(itemFormat) + 128)); /* room for one line each */
    char *cursor = buffer;
    for (int i = 0; i < num; i++) {
        sprintf(item, itemFormat, hdr);
        if (i == 0 && num > 1) {
            sprintf(cursor, "%s{{ ", item);
        } else {
            sprintf(cursor, "%s{ ", item);
        }
        cursor = buffer + strlen(buffer);
        if (dir != 0) {
            igDirEntry *entry = dir->fastFindRefEntry(*(void *const *)mem);
            if (entry != 0) {
                sprintf(cursor, "Reference[ %d ]", entry->_index);
            } else {
                sprintf(cursor, "Reference[ -1 ]");
            }
        } else {
            sprintf(cursor, "Reference[ -1 ]");
        }
    }
    igStringRef text(buffer);
    pool = getMemoryPool();
    pool = g_useOwnerAllocator ? pool : igGetMemoryPool(kIGMemoryPoolHandleTemporary);
    pool->free(buffer);
    return text;
}

int igRefMetaField::convertStringToMemory(const char *val, void *mem, int num, igDirectory *dir)
{
    const char *cursor = val;
    void **references = (void **)mem;
    for (int i = 0; i < num; i++) {
        cursor = skipPastChar((char *)cursor, '{');
        if (dir != 0) {
            int index;
            cursor = skipPastChar((char *)cursor, '[');
            if (sscanf(cursor, "%d", &index) == 0) {
                index = -1;
            }
            if (index >= 0 && index < dir->_count) {
                igDirEntry *entry = dir->get(index);
                if (entry != 0) {
                    references[i] = entry->_ref;
                } else {
                    references[i] = 0;
                }
            } else {
                references[i] = 0;
            }
        } else {
            references[i] = 0;
        }
    }
    return cursor - val;
}

int igRefMetaField::compare(const igObject *obj1, const igObject *obj2) const
{
    int offset = _offset;
    return *(const int *)((const char *)obj1 + offset) - *(const int *)((const char *)obj2 + offset);
}

/* For an object made before the object system runs (_instantiateFromPool): the default constructor, run on this same object.
 * `boot` only tells the constructors apart. */
igRefMetaField::igRefMetaField(bool boot) : igMetaField(boot)
{
    new (this, 0) igRefMetaField;
}

igRefMetaField::igRefMetaField()
{
    _construct = 0;
    _destruct = 0;
}
}
}

namespace Gap {
namespace Core {

igRefMetaField::igRefMetaField(const igRefMetaField &other) : igMetaField(other)
{
    _construct = other._construct;
    _destruct = other._destruct;
}
}
}

namespace Gap {
namespace Core {

void igRefMetaField::__bootstrapDestruct()
{
    igMetaField::__bootstrapDestruct();
}

bool igRefMetaField::constructPerformsReset() const
{
    return _construct;
}

int igRefMetaField::computeRequiredAlignment()
{
    return 4;
}
}
}
