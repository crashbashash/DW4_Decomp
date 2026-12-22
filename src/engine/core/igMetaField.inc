__internalObjectList *g_metaFieldList;

namespace Gap {
namespace Core {
/* For an object made before the object system runs (_instantiateFromPool): the default constructor, run on this same object.
 * `boot` only tells the constructors apart. */
igMetaField::igMetaField(bool boot) : igObject(boot) {
    new (this, 0) igMetaField;
}

igMetaField::igMetaField() {
    _offset=0;
    _isRunTime=0;
    _typeIndex=-1;
    _internalIndex=0;
    _size=0;
    _default=0;
    _externalEnumStorage=0;
    _fieldName=(const char *)0;
    _parentMetaObject=0;
    _invarianceFunction=0;
    _resetMethod = kResetByValue;
    _shallowCopyMethod = kCopyByValue;
    _deepCopyMethod = kCopyByValue;
    _constructCopyMethod = kCopyByValue;
    _isAlikeExactlyMethod=0;
    _isAlikeDeepMethod=1;
    _isAlikeShallowMethod=2;
    _persistent=1;
}

igMetaField::igMetaField(const igMetaField &other) : igObject(other) {
    _offset = other._offset;
    _isRunTime = other._isRunTime;
    _typeIndex = other._typeIndex;
    _size = other._size;
    _internalIndex = other._internalIndex;
    _externalEnumStorage = other._externalEnumStorage;
    _fieldName = other._fieldName;

    _parentMetaObject = other._parentMetaObject;
    _invarianceFunction = other._invarianceFunction;
    _resetMethod = other._resetMethod;
    _shallowCopyMethod = other._shallowCopyMethod;
    _deepCopyMethod = other._deepCopyMethod;
    _constructCopyMethod = other._constructCopyMethod;
    _isAlikeExactlyMethod = other._isAlikeExactlyMethod;
    _isAlikeDeepMethod = other._isAlikeDeepMethod;
    _isAlikeShallowMethod = other._isAlikeShallowMethod;
    _persistent = other._persistent;

    _default = (igMemoryRef)malloc(_size);
    memcpy(_default, other._default, _size);
}

void igMetaField::__bootstrapDestruct() {
    igMemoryRef storage = _default;
    if (storage != 0) {
        igObject_FreeStorage(this, storage);
    }
    igObject::__bootstrapDestruct();
}

__internalObjectList *igMetaField::getMetaFieldTypes() {
    if (g_metaFieldList == 0) {
        g_metaFieldList = __internalObjectList::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    }
    return g_metaFieldList;
}

int igMetaField::computeRequiredAlignment() {
    return -1;
}

unsigned short igMetaField::computeSize() {
    return 0;
}

void igMetaField::setBasicProperties(const char *fieldName, igMetaField **externalEnumStorage, int offset, igMetaObject *parentMetaObject) {
    setFieldName(fieldName);
    _externalEnumStorage = externalEnumStorage;
    _offset = offset;
    _parentMetaObject = parentMetaObject;
    initDefaultMemory();
}

void igMetaField::initDefaultMemory() {
    _size=computeSize();
    if (_default == 0) {
        _default = (igMemoryRef)calloc((int)_size, 1);
    } else {
        int size = _size;
        if ((int)_default->getSize() < size) {
            igObject_FreeStorage(this, _default);
            _default=(igMemoryRef)calloc((int)_size, 1);
        }
    }
}

void igMetaField::setDefaultMemory(const void *mem) {
    initDefaultMemory();
    if (mem != 0) {
        memcpy(_default, mem, (int)_size);
    }
}

void igMetaField::setFieldName(igStringRef name) {
    _fieldName = name;
}

void igMetaField::reset(igObject *src){
    switch(_resetMethod){
    case kResetByValue: resetByValue(src); break;
    case kResetByNoReset: resetByNoReset(src); break;
    case kResetByReference: resetByReference(src); break;
    }
}

void igMetaField::resetByValue(igObject *src) {
    memcpy(getWritableMemory(src), _default, _size);
}

void igMetaField::resetByReference(igObject *src) {
    memcpy(getWritableMemory(src), _default, _size);
}

/* A reset request leaves the value alone. */
void igMetaField::resetByNoReset(igObject *src) {
}

short igMetaField::getTypeIndex() {
    if (_typeIndex == -1) {
        _typeIndex = getGenericMetaField()->_internalIndex;
    }
    return _typeIndex;
}

igMetaField *igMetaField::_MetaField;

igMetaField *igMetaField::getGenericMetaField() const {
    return _MetaField;
}

void igMetaField::validate() {
    igMetaField *type = getGenericMetaField();
    if (type != 0) {
        _typeIndex = type->_internalIndex;
    } else {
        _typeIndex = -1;
    }
    _size=computeSize();
    setDefaultMemory(0);
    if (_externalEnumStorage != 0) {
        *_externalEnumStorage = this;
    }
}

/* The next address the field may lie at. */
igRawRef igMetaField::align(igRawRef rawPtr)
{
    int mask = computeRequiredAlignment() - 1;
    char *end = (char *)rawPtr + mask;
    return (igRawRef)(~mask & (int)end);
}

int igMetaField::writeToMemory(const igObject *obj, void *dst, igDirectory *dir, bool endianSwap) {
    if(_persistent==0)return 0;
    return (writeRawFieldMemory(getReadableMemory(obj), dst, dir, endianSwap) + 3) & ~3;
}

/* As readFromMemory below, for files before version 4: there two shorts stand before the value, the first of them the
 * field's index in its class (igObject::readFromMemoryVersion3 has read it). Returns the bytes taken, with those. */
int igMetaField::readFromMemoryVersion3(igObject *obj, const void *src, igDirectory *dir, bool endianSwap) {
    int size = readRawFieldMemory(getWritableMemory(obj), (const char *)src + 4, dir, endianSwap) + 4;
    return (size + 3) & ~3;
}

int igMetaField::readFromMemory(igObject *obj, const void *src, igDirectory *dir, bool endianSwap) {
    return (readRawFieldMemory(getWritableMemory(obj), src, dir, endianSwap) + 3) & ~3;
}

int igMetaField::readRawFieldMemory(void *fieldMem, const void *srcMem, igDirectory *dir, bool endianSwap) const {
    memcpy(fieldMem, srcMem, _size);
    if (endianSwap) {
        endianSwapMemory(fieldMem, 1);
    }
    return _size;
}

int igMetaField::writeRawFieldMemory(const void *fieldMem, void *dstMem, igDirectory *dir, bool endianSwap) const {
    memcpy(dstMem, fieldMem, _size);
    if (endianSwap) {
        endianSwapMemory(dstMem, 1);
    }
    return _size;
}

int igMetaField::getIoSize(const igObject *obj) const {
    if (!_persistent || _isRunTime) {
        return 0;
    }
    return (_size + 3) & ~3;
}

void igMetaField::copy(igObject *dst, const igObject *src, CopyType copyMethod) {
    switch (copyMethod) {
    case kCopyByValue:
        copyByValue(dst, src);
        break;
    case kCopyByReference:
        copyByReference(dst, src);
        break;
    case kCopyByValueShallow:
        copyByValueShallow(dst, src);
        break;
    case kCopyByReset:
        copyByReset(dst, src);
        break;
    case kCopyByNoCopy:
        copyByNoCopy(dst, src);
        break;
    }
}

void igMetaField::copyShallow(igObject *dst, const igObject *src) {
    copy(dst, src, (CopyType)_shallowCopyMethod);
}

void igMetaField::copyDeep(igObject *dst, const igObject *src) {
    copy(dst, src, (CopyType)_deepCopyMethod);
}

void igMetaField::copyConstruct(igObject *dst, const igObject *src) {
    copy(dst, src, (CopyType)_constructCopyMethod);
}

void igMetaField::copyByValue(igObject *dst, const igObject *src) {
    memcpy(getWritableMemory(dst), getReadableMemory(src), _size);
}

void igMetaField::copyByValueShallow(igObject *dst, const igObject *src) {
    memcpy(getWritableMemory(dst), getReadableMemory(src), _size);
}

void igMetaField::copyByReference(igObject *dst, const igObject *src) {
    memcpy(getWritableMemory(dst), getReadableMemory(src), _size);
}

void igMetaField::copyByReset(igObject *dst, const igObject *src) {
    reset(dst);
}

void igMetaField::copyByNoCopy(igObject *dst, const igObject *src) {
}

/* The bytes from one element to the next in an array of this type. A compound field adds up its parts instead. */
int igMetaField::computeTypeSize() {
    return computeSize() & 0xFFFF; /* it returns an unsigned short */
}

igStringRef igMetaField::convertMemoryToString(const void *mem, int num, igDirectory *dir, const char *hdr, int fieldIndent)
{
    int i;

    igStringRef *parts = (igStringRef *)malloc(num * sizeof(igStringRef));
    int length = 0;
    int partCount = 0;
    for (i = 0; i < num; i++) {
        igStringRef part = getStringFromMemory(mem, dir);
        if (part.p != 0) {
            parts[partCount++] = part;
            length += strlen(part.p);
            mem = (const char *)mem + computeTypeSize();
        }
    }
    char *text = (char *)malloc(length + 1);
    char *cursor = text;
    for (i = 0; i < partCount; i++) {
        cursor += sprintf(cursor, "%s", parts[i].p);
    }
    *cursor = 0;
    igStringRef result(text);
    free(parts);
    free(text);
    return result;
}

int igMetaField::convertStringToMemory(const char *val, void *mem, int num, igDirectory *dir) {
    const char *cursor = val;
    char *element = (char *)mem;
    int i = 0;
    for (; i < num; i++) {
        int consumed = setMemoryByString(element, cursor, dir);
        if (consumed != 0) {
            cursor += consumed;
            element += computeTypeSize();
        } else {
            return 0;
        }
    }
    return cursor - val;
}

int igMetaField::setByString(igObject *obj, const char *val, igDirectory *dir) {
    void *value = getWritableMemory(obj);
    if (value != 0) { return setMemoryByString(value, val, dir); }
    return 0;
}

igStringRef igMetaField::getByString(const igObject *obj, igDirectory *dir)
{
    return getStringFromMemory(getReadableMemory(obj), dir);
}

/* What a type without a text form of its own does: the whole text counts as read and nothing is stored, and in the place of
 * a value stands the field's name. */
int igMetaField::setMemoryByString(void *dstMem, const char *strVal, igDirectory *dir) {
    return strlen(strVal);
}

igStringRef igMetaField::getStringFromMemory(const void *srcMem, igDirectory *dir) {
    return igStringRef(_fieldName.p);
}

/* Enters what the field refers to into the directory of a file. A plain value refers to nothing, so only the answer is left:
 * -1 for a field that is not written to files, which igDirectory's walk through the object then passes over, else 0. */
int igMetaField::addToDirectory(igObject *obj, igDirectory *dir) {
    return -(_persistent == 0);
}

bool igMetaField::isAlike(const igObject *obj1, const igObject *obj2, int method) const {
    switch (method) {
    case kIsAlikeCompareExactly:
        return isAlikeCompareExactly(obj1, obj2);
    case kIsAlikeCompareDeep:
        return isAlikeCompareDeep(obj1, obj2);
    case kIsAlikeCompareShallow:
        return isAlikeCompareShallow(obj1, obj2);
    case kIsAlikeCompareNoCompare:
        return isAlikeCompareNoCompare(obj1, obj2);
    default:
        return 0;
    }
}

bool igMetaField::isAlikeExactly(const igObject *obj1, const igObject *obj2) const {
    return isAlike(obj1, obj2, _isAlikeExactlyMethod);
}

bool igMetaField::isAlikeDeep(const igObject *obj1, const igObject *obj2) const {
    return isAlike(obj1, obj2, _isAlikeDeepMethod);
}

bool igMetaField::isAlikeShallow(const igObject *obj1, const igObject *obj2) const {
    return isAlike(obj1, obj2, _isAlikeShallowMethod);
}

bool igMetaField::isAlikeCompareExactly(const igObject *obj1, const igObject *obj2) const {
    const unsigned char *firstBytes;
    int offset = _offset;
    int size = _size;
    firstBytes = (const unsigned char *)obj1 + offset;
    const unsigned char *secondBytes = (const unsigned char *)obj2 + offset;
    for (int i = 0; i < size; i++) {
        if (firstBytes[i] != secondBytes[i]) {
            return 0;
        }
    }
    return 1;
}

bool igMetaField::isAlikeCompareDeep(const igObject *obj1, const igObject *obj2) const
{
    return isAlikeCompareExactly(obj1, obj2);
}

bool igMetaField::isAlikeCompareShallow(const igObject *obj1, const igObject *obj2) const
{
    return isAlikeCompareExactly(obj1, obj2);
}

bool igMetaField::isAlikeCompareNoCompare(const igObject *obj1, const igObject *obj2) const {
    return 1;
}

int igMetaField::compare(const igObject *obj1, const igObject *obj2) const {
    return !isAlikeExactly(obj1, obj2);
}

/* A plain field holds no references to visit. */
void igMetaField::traverse(igObject *obj, igVisitMetaFieldFuncRef visitFunc, void *traversalData) {
}

/* What an object does with each of its fields at the ends of its life: commission when it has got its memory, construct when
 * the value does not come from a file, destruct and decommission before the memory goes back. A plain value needs none of
 * it; the fields that refer to something (igRefMetaField and its kinds) or have parts override them. */
void igMetaField::construct(igObject *src)
{
}

void igMetaField::destruct(igObject *src)
{
}

void igMetaField::commission(igObject *src) {
}

void igMetaField::decommission(igObject *src) {
}
}
}

char emptyIndent;

namespace Gap {
namespace Core {
void igMetaField::print(const igObject *src, unsigned int deep, const char *indent) {
    igStringRef text = getStringFromMemory(getReadableMemory(src), 0);
    if (indent == 0) indent = &emptyIndent;
    IG_PRINTF(("%s%s = %s\n", indent, _fieldName.p, text.p));
}

void igMetaField::setFromMemory(igObject *obj, const void *fieldStorage) {
    memcpy(getWritableMemory(obj), fieldStorage, _size);
}

void igMetaField::setFromField(igObject *toObject, igMetaField *fromField, igObject *fromObject)
{
    setFromMemory(toObject, fromField->getReadableMemory(fromObject));
}

void igMetaField::endianSwapMemory(void *fieldMem, int nFieldElts) const {
    int size = _size;
    int i;
    int j;
    if (size != 1) {
        int half;
        for (i = 0, half = size >> 1; i < nFieldElts; i++) {
            int first = i * size;
            int last = (i + 1) * size - 1;
            for (j = 0; j < half; j++) {
                unsigned char *low = (unsigned char *)fieldMem + (j + first);
                unsigned char *high = (unsigned char *)fieldMem + (last - j);
                unsigned char swapped = *low;
                *low = *high;
                *high = swapped;
            }
        }
    }
}

void igMetaField::endianSwap(igObject *obj) const
{
    endianSwapMemory(getWritableMemory(obj), 1);
}

void igMetaField::postRead() {
    igObject::postRead();
    initDefaultMemory();
}

/* Whether constructing a field's value already resets it. */
bool igMetaField::constructPerformsReset() const {
    return 0;
}
}
}

char *g_metaFieldNamePrefix = "__MF_";
char *g_metaFieldScopeSeparator = "::";

namespace Gap {
namespace Core {
char *igMetaField::getMangledName(igMemoryPool *pool) const {
    char *mangled = 0;
    if (this != 0 && pool != 0) {
        const char *fieldName = getFieldName();
        const char *className = _parentMetaObject->getName();
        mangled = (char *)pool->malloc(strlen(g_metaFieldNamePrefix) + strlen(fieldName) + strlen(g_metaFieldScopeSeparator) + strlen(className) + 1);
        strcpy(mangled, g_metaFieldNamePrefix);
        strcat(mangled, className);
        strcat(mangled, g_metaFieldScopeSeparator);
        strcat(mangled, fieldName);
    }
    return mangled;
}
}
}

/* `object` if it is a field description, else null: the check that the libraries' dynamicCast makes. */
static inline igMetaField *asMetaField(igMetaField *object) { if (object != 0 && object->isOfType(igMetaField::getClassMeta()) != 0) { return object; } return 0; }
