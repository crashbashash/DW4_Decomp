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
    igObject *old = *(igObject **)((char *)obj + _offset);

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
        child = *(igObject **)((char *)src + _offset);
        if (child != 0) {
        child->release();
    }
    }
}

void igObjectRefMetaField::decommission(igObject *src)
{
    igObject *child;

    if (_refCounted) {
        child = *(igObject **)((char *)src + _offset);
        if (child != 0) {
        child->release();
    }
    }
    igRefMetaField::decommission(src);
}

void igObjectRefMetaField::resetByValue(igObject *src)
{
    igObject *child;

    child = *(igObject **)((char *)src + _offset);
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
    set(dst, *(igObject *const *)((const char *)src + _offset));
}

void igObjectRefMetaField::copyByValue(igObject *dst, const igObject *src)
{
    igObject *to;
    igObject *from;
    igObject *copy;

    to = *(igObject **)((char *)dst + _offset);
    from = *(igObject *const *)((const char *)src + _offset);
    if (to != 0 || from != 0) {
        if (to != 0 && from != 0) {
            from->trimCapacity();
            to->copyDeep(from);
            return;
        }
        if (to == 0) {
            from->trimCapacity();
            copy = from->cloneViaMetadata(1);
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
    int off;

    off = _offset;
    to = *(igObject **)((char *)dst + off);
    from = *(igObject *const *)((const char *)src + off);
    if ((to != 0) || (from != 0)) {
        if ((to != 0) && (from != 0)) {
            to->copyShallow((int)from);
            return;
        }
        if (to == 0) {
            copy = from->cloneViaMetadata(0);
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

    child = *(igObject **)((char *)dst + _offset);
    if (child != 0) {
        child->resetFields();
    }
}

/* Prints `<indent><field> = 0x<value>`, then the referenced object's own fields when `depth` asks
 * for them. */
void igObjectRefMetaField::print(const igObject *src, unsigned int deep, const char *indent)
{
    igObject *referenced;

    IG_PRINTF(("%s%s = 0x%x\n", indent, getFieldName(), *(int *)((char *)src + _offset)));
    if (deep != 0) {
        referenced = *(igObject **)((char *)src + _offset);
        if (referenced != 0) {
            referenced->printFields(deep, (int)indent);
        }
    }
}

void igObjectRefMetaField::traverse(igObject *obj, void *visitFunc, void *traversalData)
{
    igObject *child;

    child = *(igObject **)((char *)obj + _offset);
    if (child != 0) {
        child->traverseFields((Visitor)visitFunc, traversalData);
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
    int fieldOffset;
    igObject *refA;
    igObject *refB;

    fieldOffset = _offset;
    refA = *(igObject **)((char *)obj1 + fieldOffset);
    refB = *(igObject **)((char *)obj2 + fieldOffset);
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
    int fieldOffset;
    igObject *refA;
    igObject *refB;

    fieldOffset = _offset;
    refA = *(igObject **)((char *)obj1 + fieldOffset);
    refB = *(igObject **)((char *)obj2 + fieldOffset);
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
    int fieldOffset;
    igObject *refA;
    igObject *refB;

    fieldOffset = _offset;
    refA = *(igObject **)((char *)obj1 + fieldOffset);
    refB = *(igObject **)((char *)obj2 + fieldOffset);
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

void igObjectStringMap::addObject(const char *name, igObject *object)
{
    igSmartPointer<igNamedObject> entry = igNamedObject::_instantiateRefFromPool(getMemoryPool());
    entry->setName(name);
    _names->append(entry);
    _data->append(object);
}

igObject *igObjectStringMap::findObject(const char *name) const
{
    int index = find(name);
    if (index == -1) {
        return 0;
    }
    return _data->get(index);
}

int igObjectStringMap::find(const char *name) const
{
    igObject *entry = _names->search((igStringMetaField *)igNamedObject::k_name, name);
    if (entry == 0) {
        return -1;
    }
    return _names->find((igNamedObject *)entry, 0);
}

int igObjectStringMap::getCount() const
{
    return _names->getCount();
}

igObject *igObjectStringMap::getObject(int index)
{
    return _data->get(index);
}

const char *igObjectStringMap::getObjectName(int index)
{
    igNamedObject *entry = _names->get(index);
    if (entry == 0) {
        return 0;
    }
    return entry->getName();
}

void igObjectStringMap::removeAll()
{
    _names->removeAll();
    _data->removeAll();
}

/* The last entry takes the place of the one removed.
 * matching construct: each list's set, set and remove are written out over the plain records — the two byte offsets
 * kept from the count and the index take their registers from the order of the declarations. */
void igObjectStringMap::removeByIndex(int index)
{
    igObject *released;
    igObjectList *valuesEnd;
    int lastNameIndex;
    igObjectList *namesTail;
    int lastValueIndex;
    igObjectList *valuesTail;
    int count;
    igObject *lastName;
    igObject *lastValue;
    igObjectList *names;
    igObjectList *values;
    int countBytes;
    igObjectList *namesEnd;
    int indexBytes;

    count = getCount();
    values = _data.p;
    countBytes = 4 * count;
    lastValue = *(igObject **)((char *)values->_data + countBytes - 4);
    igObject::ref(lastValue);
    indexBytes = 4 * index;
    released = *(igObject **)((char *)values->_data + indexBytes);
    igObject::release(released);
    if (values->_count && index >= 0 && index < values->_count) {
        *(igObject **)((char *)values->_data + indexBytes) = lastValue;
    }
    valuesEnd = _data.p;
    released = *(igObject **)(countBytes + (char *)valuesEnd->_data - 4);
    igObject::release(released);
    if (valuesEnd->_count && count - 1 >= 0 && count - 1 < valuesEnd->_count) {
        *(igObject **)((char *)(countBytes + (int)valuesEnd->_data) - 4) = 0;
    }
    valuesTail = _data.p;
    lastValueIndex = valuesTail->_count - 1;
    released = *(igObject **)(valuesTail->_data + lastValueIndex * 4);
    igObject::release(released);
    List_RemoveWordAt((igDataList *)valuesTail, lastValueIndex);
    *(igObject **)(valuesTail->_data + 4 * valuesTail->_count) = 0;
    names = (igObjectList *)_names.p;
    lastName = *(igObject **)(countBytes + (char *)names->_data - 4);
    igObject::ref(lastName);
    released = *(igObject **)((char *)names->_data + indexBytes);
    igObject::release(released);
    if (names->_count && index >= 0 && index < names->_count) {
        *(igObject **)(indexBytes + (char *)names->_data) = lastName;
    }
    namesEnd = (igObjectList *)_names.p;
    released = *(igObject **)((char *)namesEnd->_data + countBytes - 4);
    igObject::release(released);
    if (namesEnd->_count && count - 1 >= 0 && count - 1 < namesEnd->_count) {
        *(igObject **)((char *)(countBytes + (int)namesEnd->_data) - 4) = 0;
    }
    namesTail = (igObjectList *)_names.p;
    lastNameIndex = namesTail->_count - 1;
    released = *(igObject **)(namesTail->_data + 4 * lastNameIndex);
    igObject::release(released);
    List_RemoveWordAt((igDataList *)namesTail, lastNameIndex);
    *(igObject **)(namesTail->_data + namesTail->_count * 4) = 0;
}
}
}

namespace Gap {
namespace Core {

igFile *igOutput::_StdOut;

void igOutput::setStandardOutFile(igFile *file) {
    igFile *previous = _StdOut;
    if (previous != 0) {
        previous->release();
    }
    if (file != 0) {
        file->ref();
    }
    _StdOut = file;
}

igFile *igOutput::_StdErr;

void igOutput::setStandardErrorFile(igFile *file) {
    igFile *previous = _StdErr;
    if (previous != 0) {
        previous->release();
    }
    if (file != 0) {
        file->ref();
    }
    _StdErr = file;
}

void igOutput::toStandardOut(const char *format, ...) {
    va_list args;
    va_start(args, format);
    toStandardOutVaList(format, args);
}

bool igOutput::_FileForStdOut = true;
bool igOutput::_PrintfForStdOut = true;

void igOutput::toStandardOutVaList(const char *format, va_list ap) {
    char buffer[4096];
    int length;

    if (_StdOut != 0 && _FileForStdOut) {
        length = vsnprintf(buffer, sizeof(buffer), format, ap);
        if (length < 0 || length >= (int)sizeof(buffer)) {
            buffer[sizeof(buffer) - 1] = 0;
            length = sizeof(buffer);
        }
        _StdOut->fwrite(buffer, length, 1);
        if (_PrintfForStdOut) {
            printf((const char *)percent_s, buffer);
        }
    } else if (_PrintfForStdOut) {
        vprintf(format, ap);
    }
}

void igOutput::toStandardError(const char *format, ...) {
    va_list args;
    va_start(args, format);
    toStandardErrorVaList(format, args);
}

bool igOutput::_FileForStdErr = true;
bool igOutput::_FprintfForStdErr = true;

void igOutput::toStandardErrorVaList(const char *format, va_list ap) {
    char buffer[4096];
    int length;

    if (_StdErr != 0 && _FileForStdErr) {
        length = vsnprintf(buffer, sizeof(buffer), format, ap);
        if (length < 0 || length >= (int)sizeof(buffer)) {
            buffer[sizeof(buffer) - 1] = 0;
            length = sizeof(buffer);
        }
        _StdErr->fwrite(buffer, length, 1);
        if (_FprintfForStdErr) {
            fprintf(_impure_ptr->_stderr, (const char *)percent_s, buffer);
        }
    } else if (_FprintfForStdErr) {
        vfprintf(_impure_ptr->_stderr, format, ap);
    }
}

void igOutput::flushStandardOut() {
    if (_StdOut != 0) {
        _StdOut->fflush();
    }
    ::fflush(_impure_ptr->_stdout);
}

void igOutput::flushStandardError() {
    if (_StdErr != 0) {
        _StdErr->fflush();
    }
    ::fflush(_impure_ptr->_stderr);
}
}
}

namespace Gap {
namespace Core {

void igPluginHelper::appendRepository(const char *name, const char *location, igPluginRepository::LOCATION_TYPE locationType)
{
    char *interned; /* matching construct: setLocation written out, the text declared before the repository — their registers */
    igPluginRepository *target;
    igSmartPointer<igPluginRepository> repository = igPluginRepository::_instantiateRefFromPool(getMemoryPool());
    repository.p->setName(name);
    target = repository.p;
    interned = (char *)Gap::Core::igInternalStringPool::getDefault()->setString(location);
    releaseString(target->_location.p);
    target->_location.p = interned;
    repository.p->setLocationType(locationType);
    _repositoryList->append(repository);
}
}
}

const char *g_alchemyRootToken = "$(AlchemyRoot)";
const char *g_applicationRootToken = "$(ApplicationRoot)";

namespace Gap {
namespace Core {

/* A location below $(AlchemyRoot) or $(ApplicationRoot) is kept without that root, its type naming the root. */
void igPluginHelper::appendRepository(const char *name, const char *location)
{
    static const int alchemyRootLength = strlen(g_alchemyRootToken);
    static const int applicationRootLength = strlen(g_applicationRootToken);
    igSmartPointer<igPluginRepository> repository = igPluginRepository::_instantiateRefFromPool(getMemoryPool());
    repository.p->setName(name);
    if (strncmp(location, g_alchemyRootToken, alchemyRootLength) == 0) {
        repository.p->setLocation(location + alchemyRootLength);
        repository.p->setLocationType(igPluginRepository::ALCHEMY_BASE);
    } else if (strncmp(location, g_applicationRootToken, applicationRootLength) == 0) {
        repository.p->setLocation(location + applicationRootLength);
        repository.p->setLocationType(igPluginRepository::APPLICATION_BASE);
    } else {
        repository.p->setLocation(location);
        repository.p->setLocationType(igPluginRepository::ABSOLUTE_BASE);
    }
    _repositoryList->append(repository);
}
}
}
