namespace Gap {
namespace Core {
igMetaObject *igObject::_Meta;

igObject::igObject() {
    _refAndMemPool._either._refCount = 1;
    _refAndMemPool._either._scriptFlag = 0;
    _refAndMemPool._either._memPoolIndex = 0;
}

/* The copy constructor and the bootstrap constructor are the ones the bootstrap classes (igMetaField,
 * igMetaObject, igMemoryPool, __internalNonRefCountedObjectList) construct their base with: the header
 * through the default constructor, then the pool index the object was allocated from. The copy also keeps
 * the source's flag bit. */
igObject::igObject(const igObject &other) {
    new (this, 0) igObject;
    _refAndMemPool._either._scriptFlag = other._refAndMemPool._either._scriptFlag;
    if (ArkCore->_isBootstrapped) {
        _refAndMemPool._either._memPoolIndex = igMemoryPool::getMemoryPoolIndex(igMemoryPool::getContainingMemoryPool(getClassStorage()));
    }
}

/* As the bootstrap classes construct their base (see above; `bootstrap` only tells the constructors apart). Until the
 * object system runs, and for storage outside every pool, the pool index is 0. */
igObject::igObject(bool bootstrap) {
    new (this, 0) igObject; /* the default constructor, on this same object */
    if (ArkCore->_isBootstrapped) {
        igMemoryPool *pool = igMemoryPool::getContainingMemoryPool(getClassStorage());
        if (pool != 0) {
            _refAndMemPool._either._memPoolIndex = pool->getMemoryPoolIndex();
        } else {
            _refAndMemPool._either._memPoolIndex = 0;
        }
    } else {
        _refAndMemPool._either._memPoolIndex = 0;
    }
}

/* The hooks a class overrides where it needs them. igObject's own do nothing, and find any two objects alike. */
void igObject::__bootstrapDestruct()
{
}

void igObject::userAllocateFields(bool allocatePersistentFields)
{
}

void igObject::userDeallocateFields()
{
}

void igObject::userCopyDeep(const igObject *source)
{
}

void igObject::userInstantiate(bool fromPersistentObject)
{
}

void igObject::userRelease()
{
}

void igObject::userCopyShallow(const igObject *source)
{
}

bool igObject::userIsAlikeDeep(const igObject *other) const
{
    return true;
}

bool igObject::userIsAlikeShallow(const igObject *other) const
{
    return true;
}

void igObject::userResetFields(bool resetPersistent)
{
}

void igObject::initDefaults()
{
}

void igObject::releaseDefaults()
{
}

void igObject::preWrite()
{
}

void igObject::preFileWrite()
{
}

void igObject::postFileRead()
{
}

void igObject::postRead()
{
}

void igObject::clean()
{
}

/* For classes that files hold in a form of its own, free of the platform's (igVertexArray1_1 for igPsx2VertexArray1_1, and
 * the like): makeAbstract turns the object into that form before it is written, makeConcrete turns it back after reading.
 * `meta` is the class of the form in the file. */
void igObject::makeAbstract(igMetaObject *meta)
{
}

void igObject::makeConcrete(igMetaObject *meta)
{
}

void igObject::constructDerived(igMetaObject *meta) {
    *(void **)((char *)this + ArkCore->getVTableOffset()) = meta->_vTablePointer;
    _refAndMemPool._both = 0;
    _refAndMemPool._either._refCount = 1;
    _refAndMemPool._either._scriptFlag = 0;
    igMemoryPool *pool = igMemoryPool::getContainingMemoryPool(getClassStorage());
    if (pool != 0) {
        _refAndMemPool._either._memPoolIndex = pool->getMemoryPoolIndex();
    } else {
        _refAndMemPool._either._memPoolIndex = 0;
    }
    commission();
    construct();
    internalResetFields();
    initDefaults();
    userInstantiate(false);
    igMetaObject *type = getMeta();
    if (type != 0) {
        type->_instanceCount = type->_instanceCount + 1;
        if (type->_instances != 0) {
            type->_instances->append(this);
        }
    }
}

void igObject::constructDerivedFromFile(igMetaObject *meta) {
    *(void **)((char *)this + ArkCore->getVTableOffset()) = meta->_vTablePointer;
    _refAndMemPool._either._refCount = 1;
    _refAndMemPool._either._scriptFlag = 0;
    igMemoryPool *pool = igMemoryPool::getContainingMemoryPool(getClassStorage());
    if (pool != 0) {
        _refAndMemPool._either._memPoolIndex = pool->getMemoryPoolIndex();
    } else {
        _refAndMemPool._either._memPoolIndex = 0;
    }
    commission();
}

void igObject::finishConstructDerivedFromFile(igMetaObject *meta) {
    if (meta != 0 && meta->_abstractProxy != 0) {
        makeConcrete(meta);
    }
    userAllocateFields(false);
    userResetFields(false);
    userInstantiate(true);
    igMetaObject *type = getMeta();
    if (type != 0) {
        type->_instanceCount = type->_instanceCount + 1;
        __internalNonRefCountedObjectList *instances = type->_instances;
        if (instances != 0) {
            instances->append(this);
        }
    }
}

/* The root has no parent to register: the list of functions starts empty here. */
__internalFunctionList *igObject::emptyArkRegisterInternal()
{
    return new (igGetMemoryPool(kIGMemoryPoolHandleMetaData)) __internalFunctionList;
}

igMetaObject *igObject::emptyGetClassMetaSafe()
{
    return 0;
}

void *igObject::retrieveVTablePointer() {
    igObject temporary;
    return *(void **)((char *)&temporary + ArkCore->getVTableOffset());
}

void igObject::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igObject::arkRegisterInternal() {
    return igArkRegister(
        0,
        &_Meta,
        emptyArkRegisterInternal,
        emptyGetClassMetaSafe,
        getClassMetaSafe,
        "igObject",
        sizeof(igObject),
        retrieveVTablePointer,
        arkRegisterInitialize,
        0,
        0
    );
}
}
}

igMetaField *g_igObject_refCountDescriptorCell;
igMetaField *g_igObject_memPoolIndexDescriptorCell;

namespace Gap {
namespace Core {

void igObject::arkRegisterInitialize() {
    igUnsignedIntMetaField *refCountField = igUnsignedIntMetaField::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    refCountField->_offset = 4;
    refCountField->_externalEnumStorage = &g_igObject_refCountDescriptorCell;
    refCountField->setFieldName("_refCount");
    refCountField->_persistent = 0;
    refCountField->_resetMethod = igMetaField::kResetByNoReset;
    _Meta->validateAndAppendMetaField(refCountField);
    refCountField->release();
    igUnsignedIntMetaField *poolIndexField = igUnsignedIntMetaField::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    poolIndexField->_offset = 4;
    poolIndexField->_externalEnumStorage = &g_igObject_memPoolIndexDescriptorCell;
    poolIndexField->setFieldName("_memPoolIndex");
    poolIndexField->_persistent = 0;
    poolIndexField->_resetMethod = igMetaField::kResetByNoReset;
    _Meta->validateAndAppendMetaField(poolIndexField);
    poolIndexField->release();
}

void *igObject::operator new(unsigned int cSize, unsigned int allocSize, igMemoryPool *mp) {
    igMemoryPool *pool = mp;
    int total_size = cSize + allocSize;
    if (pool == 0) {
        pool = igGetMemoryPool(kIGMemoryPoolHandleBootstrap);
    }
    if (pool == 0) {
        /* without a pool the size before the object is not stepped over */
        return ::malloc(total_size);
    }
    return (char *)pool->malloc(total_size) + allocSize;
}

void *igObject::operator new(unsigned int cSize, unsigned int allocSize) {
    return operator new(cSize, allocSize, 0);
}
}
}

/* operator delete's work. The operator itself is an inline member: with one out of line, the destructors cost less and
 * more of them are inlined than retail has (beNDMWMdlPlayer2, beNDMWMdlPBullet). */
void Gap::Core::igObject::freeMemory(void *mem)
{
    igMemory::igFree((igMemoryRef)mem);
}

namespace Gap {
namespace Core {

/* The kit declares it const; the release itself writes the object, through a non-const pointer. */
void igObject::internalRelease() const {
    if (ArkCore) {
        igObject *object = (igObject *)this;
        if (!ArkCore->_isBootstrapped) {
            object->userRelease();
            object->releaseDefaults();
            object->__bootstrapDestruct();
            igMemory::igFree((Gap::igMemoryRef)object);
            return;
        }
        igMetaObject *type = object->getMeta();
        type->_instanceCount--;
        __internalNonRefCountedObjectList *instances = type->_instances;
        if (instances) {
            instances->remove(instances->find(object));
        }
        object->clean();
        object->userRelease();
        object->releaseDefaults();
        object->destruct();
        object->decommission();
        igMemory::igFree((igMemoryRef)object->getClassStorage());
    }
}
}
}

namespace Gap {
namespace Core {

void igObject::commission() {
    igMetaObject *meta = getMeta();
    if ((meta != 0 && meta->isValid()) || !ArkCore->isInitStarted() || ArkCore->_isBootstrapped) {
        __internalObjectList *fields = meta->_metaFields;
        int first = igObject::getClassMeta()->_metaFields->_count;
        int count = fields->_count;
        for (int i = first; i < count; i++) {
            ((igMetaField *)fields->get(i))->commission(this);
        }
    }
}

void igObject::construct() {
    __internalObjectList *fields = getMeta()->_metaFields;
    int first = igObject::getClassMeta()->_metaFields->_count;
    int count = fields->_count;
    for (int i = first; i < count; i++) {
        ((igMetaField *)fields->get(i))->construct(this);
    }
    userAllocateFields(true);
}

void igObject::resetFields() {
    __internalObjectList *fields = getMeta()->_metaFields;
    int first = igObject::getClassMeta()->_metaFields->_count;
    int count = fields->_count;
    for (int i = first; i < count; i++) {
        ((igMetaField *)fields->get(i))->reset(this);
    }
    userResetFields(true);
}

void igObject::internalResetFields() {
    __internalObjectList *fields = getMeta()->_metaFields;
    int first = igObject::getClassMeta()->_metaFields->_count;
    int count = fields->_count;
    for (int i = first; i < count; i++) {
        igMetaField *field = (igMetaField *)fields->get(i);
        if (!field->constructPerformsReset()) {
            field->reset(this);
        }
    }
    userResetFields(true);
}

void igObject::destruct() {
    userDeallocateFields();
    __internalObjectList *fields = getMeta()->_metaFields;
    int i = igObject::getClassMeta()->_metaFields->_count;
    int count = fields->_count;
    for (; i < count; i++) {
        ((igMetaField *)fields->get(i))->destruct(this);
    }
}

void igObject::decommission() {
    __internalObjectList *fields = getMeta()->_metaFields;
    int i = igObject::getClassMeta()->_metaFields->_count;
    int count = fields->_count;
    for (; i < count; i++) {
        ((igMetaField *)fields->get(i))->decommission(this);
    }
}

/* The bytes of the object's record in an .igb file: its class and its size, four bytes each, and what each field says it
 * takes. The fields are those of the class it is written as (the write proxy). */
int igObject::getIoSize() const {
    igMetaObject *meta = getMeta();
    igMetaObject *writeMeta;
    int size;
    int i;
    igGetMetaObjectFunction *writeProxy = meta->_writeProxy;
    if (writeProxy != 0) { writeMeta = writeProxy(); } else { writeMeta = meta; }
    if (!writeMeta->_persistent) {
        return 0;
    }
    size = 8;
    i = igObject::_Meta->getMetaFieldCount();
    int count = writeMeta->getMetaFieldCount();
    for (; i < count; i++) { size += writeMeta->getIndexedMetaField(i)->getIoSize(this); }
    return size;
}

int igObject::writeToMemory(void *dst, igDirectory *dir, igMetaObjectList *mlist, bool endianSwap) {
    igMetaObject *meta = getMeta();
    if (!meta->_persistent) {
        return 0;
    }
    preWrite();
    int index = 0;
    igMetaObject *writeMeta = meta->_writeProxy != 0 ? meta->_writeProxy() : meta;
    if (mlist != 0) {
        index = igMetaObject::appendUniqueMetaObjectToListWithParents(mlist, writeMeta);
    }
    int count = writeMeta->getMetaFieldCount();
    int i = igObject::getClassMeta()->getMetaFieldCount();
    FieldRecordHead *head = (FieldRecordHead *)dst; /* without the field count: the fields start in its place */
    head->kind = index;
    head->size = getIoSize();
    if (endianSwap) {
        igIntMetaField::getMetaField()->endianSwapMemory(dst, 2);
    }
    dst = &head->fieldCount;
    for (; i < count; i++) {
        igMetaField *field = writeMeta->getIndexedMetaField(i);
        if (field->_persistent == 1 && !field->_isRunTime) {
            dst = (char *)dst + field->writeToMemory(this, dst, dir, endianSwap);
        }
    }
    return getIoSize();
}

/* A field the file does not hold: as in a new object, except that a reference which constructs its object is not reset. */
static inline void constructAndReset(igObject *object, igMetaField *field) {
    field->construct(object);
    if (field->isOfType(igRefMetaField::getClassMeta()) == 0 || !((igRefMetaField *)field)->_construct) {
        field->reset(object);
    }
}

/* As readFromMemory, for files before version 4. There the record also counts the fields it has, and each of them begins
 * with its index in the class, a short that leaves run-time fields out: a field of the class whose index is lower than
 * the next one in the record is not there. */
int igObject::readFromMemoryVersion3(void *src, igDirectory *dir, igMetaObjectList *mlist, bool endianSwap) {
    int runTimeFields;
    igMetaObject *meta = getMeta();
    if (!meta->_persistent) {
        return 0;
    }
    if (endianSwap) {
        igIntMetaField::getMetaField()->endianSwapMemory(src, sizeof(FieldRecordHead) / sizeof(int));
    }
    char *data = (char *)src + sizeof(FieldRecordHead);
    int i = igObject::getClassMeta()->getMetaFieldCount();
    int count = meta->getMetaFieldCount();
    runTimeFields = 0;
    int readFields = 0;
    for (; i < count; i++) {
        igMetaField *field = meta->getIndexedMetaField(i);
        if (field->_isRunTime) {
            runTimeFields += 1;
            constructAndReset(this, field);
        } else if (readFields >= ((FieldRecordHead *)src)->fieldCount) {
            constructAndReset(this, field);
        } else {
            if (endianSwap) {
                igShortMetaField::getMetaField()->endianSwapMemory(data, 2);
            }
            if (i < *(short *)data + runTimeFields) {
                constructAndReset(this, field);
                if (endianSwap) {
                    igShortMetaField::getMetaField()->endianSwapMemory(data, 2);
                }
            } else {
                readFields += 1;
                data += field->readFromMemoryVersion3(this, data, dir, endianSwap);
            }
        }
    }
    int size = ((FieldRecordHead *)src)->size;
    if (endianSwap) {
        igIntMetaField::getMetaField()->endianSwapMemory(src, sizeof(FieldRecordHead) / sizeof(int));
    }
    postRead();
    return size;
}

/* Reads the object's fields from its record in an .igb file (version 4 on) and returns the record's size. The file may
 * have been written with another set of fields: for each of its classes the directory holds the indices of the fields
 * that are in the file, in their order. A field that is not there gets the value it has in a new object. A record in the
 * other byte order is swapped in place, field by field; its head is swapped back at the end. */
int igObject::readFromMemory(void *src, igDirectory *dir, igMetaObjectList *mlist, bool endianSwap) {
    FieldRecordHead *head = (FieldRecordHead *)src;
    igMetaObject *meta;
    igShortList *storedFields;
    char *data;
    int first;
    short nextStored; /* index of the next field that is in the file; the field count when there is none left */
    meta = getMeta();
    if (!meta->_persistent) {
        return 0;
    }
    igShortListList *lists = dir->_metaFieldPerObjectIndices;
    if (endianSwap) {
        igIntMetaField::getMetaField()->endianSwapMemory(head, 2);
    }
    storedFields = lists->get(head->kind);
    data = (char *)&head->fieldCount;  /* this record format has no field count: the fields start in its place */
    first = igObject::getClassMeta()->getMetaFieldCount();
    int count = meta->getMetaFieldCount();
    int readCount = 0;
    int next = 0;
    if (storedFields->_count == 0) {
        nextStored = count;
    } else {
        nextStored = storedFields->get(next++);
    }
    for (int i = first; i < count; i++) {
        igMetaField *field = meta->getIndexedMetaField(i);
        if (i < nextStored) {
            constructAndReset(this, field);
        } else {
            readCount++;
            data += field->readFromMemory(this, data, dir, endianSwap);
            if (readCount == storedFields->_count) {
                nextStored = count;
            } else {
                nextStored = storedFields->get(next++);
            }
        }
    }
    int size = head->size;
    if (endianSwap) {
        igIntMetaField::getMetaField()->endianSwapMemory(head, 2);
    }
    postRead();
    return size;
}

void igObject::printFields(unsigned int level, const char *indent) {
    __internalObjectList *fields = getMeta()->_metaFields;
    IG_PRINTF(("%s0x%x (type %s)\n", indent, this, getMeta()->getName()));
    if (level != 0) {
        char *deeper = (char *)malloc((strlen(indent) + 2) * 4);
        sprintf(deeper, "\t%s", indent);
        clean();
        unsigned int count = fields->_count;
        unsigned int i = igObject::_Meta->_metaFields->_count;
        IG_PRINTF(("%s{\n", indent));
        for (; i < count; i++) {
            igMetaField *field = (igMetaField *)fields->get(i);
            field->print(this, level - 1, deeper);
        }
        IG_PRINTF(("%s}\n", indent));
        free(deeper);
    }
}

void igObject::copyConstruct(const igObject *src) {
    __internalObjectList *fields = getMeta()->_metaFields;
    int count = fields->_count;
    for (int i = igObject::getClassMeta()->getMetaFieldCount(); i < count; i++) {
        ((igMetaField *)fields->get(i))->copyConstruct(this, src);
    }
}

void igObject::copyDeep(const igObject *source) {
    igMetaObject *meta = getMeta();
    clean();
    ((igObject *)source)->clean();
    __internalObjectList *fields = meta->_metaFields;
    int count = fields->_count;
    for (int i = igObject::getClassMeta()->getMetaFieldCount(); i < count; i++) {
        ((igMetaField *)fields->get(i))->copyDeep(this, source);
    }
    userCopyDeep(source);
}

void igObject::copyShallow(const igObject *source) {
    __internalObjectList *fields = this->getMeta()->_metaFields;
    int count = fields->_count;
    for (int i = igObject::_Meta->getMetaFieldCount(); i < count; i++) {
        ((igMetaField *)fields->get(i))->copyShallow(this, source);
    }
    this->userCopyShallow(source);
}

bool igObject::isAlikeDeep(const igObject *b) const {
    int i;
    if (b->getMeta() != getMeta()) {
        return false;
    }
    __internalObjectList *fields = getMeta()->_metaFields;
    int count = fields->_count;
    i = igObject::getClassMeta()->getMetaFieldCount();
    for (; i < count; i++) {
        if (!((igMetaField *)fields->get(i))->isAlikeDeep(this, b)) {
            return false;
        }
    }
    return userIsAlikeDeep(b);
}

bool igObject::isAlikeShallow(const igObject *b) const {
    int i;
    igMetaObject *meta = b->getMeta();
    if (meta != getMeta()) {
        return 0;
    }
    __internalObjectList *fields = getMeta()->_metaFields;
    int count = fields->_count;
    for (i = igObject::getClassMeta()->getMetaFieldCount(); i < count; i++) {
        if (!((igMetaField *)fields->get(i))->isAlikeShallow(this, b)) {
            return 0;
        }
    }
    return userIsAlikeShallow(b);
}

bool igObject::isAlikeExactly(const igObject *b) const {
    int i;

    igMetaObject *meta = b->getMeta();
    if (meta != getMeta()) {
        return 0;
    }
    __internalObjectList *fields = getMeta()->_metaFields;
    int count = fields->_count;
    for (i = igObject::_Meta->getMetaFieldCount(); i < count; i++) {
        if (!((igMetaField *)fields->get(i))->isAlikeExactly(this, b)) {
            return 0;
        }
    }
    return 1;
}

void igObject::traverseFields(igVisitMetaFieldFuncRef visitFunc, void *travData) {
    if (visitFunc(this, 0, travData) == 1) {
        return;
    }
    clean();
    __internalObjectList *fields = getMeta()->_metaFields;
    int count = fields->_count;
    for (int i = igObject::_Meta->getMetaFieldCount(); i < count; i++) {
        igMetaField *field = (igMetaField *)fields->get(i);
        if (visitFunc(this, field, travData) != 1) {
            field->traverse(this, visitFunc, travData);
        }
    }
}

void igObject::copy(const igObject *source, CopyMethod copyMethod) {
    switch (copyMethod) {
    case kDeepCopy:
        copyDeep(source);
        break;
    case kShallowCopy:
        copyShallow(source);
        break;
    case kConstructCopy:
        copyConstruct(source);
        break;
    }
}

/* A new object of the same class in the same pool, its contents copied the given way. */
igObject *igObject::createCopy(CopyMethod copyMethod) const {
    igMetaObject *meta = getMeta();
    igObject *copy = meta->createInstance(getMemoryPool());
    copy->copy(this, copyMethod);
    return copy;
}

int igObject::isOfType(const igMetaObject *kind) const {
    igMetaObject *meta = getMeta();
    while (meta != 0) {
        if (meta == kind) {
            return 1;
        }
        meta = meta->_parent;
    }
    return 0;
}

/* Where the object's memory begins: fields that a class got at run time (appendRunTimeField) lie before the object. */
void *igObject::getClassStorage() const {
    return (char *)this - getMeta()->_runTimeSize;
}

/* Memory of the pool the object itself is in. */
void *igObject::malloc(int size) const {
    return getMemoryPool()->malloc(size);
}

void *igObject::mallocAligned(int size, unsigned short alignment) const {
    return getMemoryPool()->mallocAligned(size, alignment);
}

void *igObject::calloc(int count, int size) const {
    return getMemoryPool()->calloc(count, size);
}

void *igObject::realloc(void *storage, int size) const {
    return getMemoryPool()->realloc(storage, size);
}

void *igObject::reallocAligned(void *storage, int size, unsigned short alignment) const {
    return getMemoryPool()->reallocAligned(storage, size, alignment);
}
}
}

/* igObject::free for a const object. */
void igObject_FreeStorage(const igObject *object, void *storage) {
    if (storage != 0) {
        igMemoryPool *allocator = object->getMemoryPool();
        allocator->free(storage);
    }
}

namespace Gap {
namespace Core {

void igObject::free(void *storage) const {
    if (storage != 0) {
        igMemoryPool *allocator = getMemoryPool();
        allocator->free(storage);
    }
}

char *igObject::strdup(const char *string) const {
    char *copy = (char *)malloc(strlen(string) + 1);
    strcpy(copy, string);
    return copy;
}

igMemoryPool *igObject::getMemoryPool() const {
    return igMemoryPool::getMemoryPoolByIndex(_refAndMemPool._either._memPoolIndex);
}

igSmartPointer<igObject> igObject::createCopyRef(CopyMethod copyMethod) const {
    igSmartPointer<igObject> created(createCopy(copyMethod));
    created.release();
    return created;
}
}
}
