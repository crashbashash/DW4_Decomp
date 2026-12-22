namespace Gap {
namespace Core {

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
    if (ArkCore->_isBootstrapped != 0) {
        _refAndMemPool._either._memPoolIndex = igMemoryPool::getMemoryPoolIndex(igMemoryPool::getContainingMemoryPool(getClassStorage()));
    }
}

igObject::igObject(bool bootstrap) {
    igMemoryPool *pool;

    new (this, 0) igObject;
    if (ArkCore->_isBootstrapped != 0) {
        pool = igMemoryPool::getContainingMemoryPool(getClassStorage());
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
    return 1;
}

bool igObject::userIsAlikeShallow(const igObject *other) const
{
    return 1;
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

void igObject::makeAbstract(igMetaObject *meta)
{
}

void igObject::makeConcrete(igMetaObject *meta)
{
}

void igObject::constructDerived(igMetaObject *meta) {
    igMemoryPool *pool;
    igMetaObject *type;
    *(void **)((char *)this + ArkCore->getVTableOffset()) = meta->_vTablePointer;
    _refAndMemPool._both = 0;
    _refAndMemPool._either._refCount = 1;
    _refAndMemPool._either._scriptFlag = 0;
    pool = igMemoryPool::getContainingMemoryPool(getClassStorage());
    if (pool != 0) {
        _refAndMemPool._either._memPoolIndex = pool->getMemoryPoolIndex();
    } else {
        _refAndMemPool._either._memPoolIndex = 0;
    }
    commission();
    construct();
    internalResetFields();
    initDefaults();
    userInstantiate(0);
    type = getMeta();
    if (type != 0) {
        type->_instanceCount = type->_instanceCount + 1;
        if (type->_instances != 0) {
            type->_instances->append(this);
        }
    }
}

void igObject::constructDerivedFromFile(igMetaObject *meta) {
    igMemoryPool *pool;

    *(void **)((char *)this + ArkCore->getVTableOffset()) = meta->_vTablePointer;
    _refAndMemPool._either._refCount = 1;
    _refAndMemPool._either._scriptFlag = 0;
    pool = igMemoryPool::getContainingMemoryPool(getClassStorage());
    if (pool != 0) {
        _refAndMemPool._either._memPoolIndex = pool->getMemoryPoolIndex();
    } else {
        _refAndMemPool._either._memPoolIndex = 0;
    }
    commission();
}

void igObject::finishConstructDerivedFromFile(igMetaObject *meta) {
    __internalNonRefCountedObjectList *instances;
    igMetaObject *type;

    if ((meta != 0) && (meta->_abstractProxy != 0)) {
        makeConcrete(meta);
    }
    userAllocateFields(0);
    userResetFields(0);
    userInstantiate(1);
    type = getMeta();
    if (type != 0) {
        type->_instanceCount = type->_instanceCount + 1;
        instances = type->_instances;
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

igMetaObject *igObject::emptyGetClassMetaSafe(){return 0;}

void *igObject::retrieveVTablePointer() {
    igObject temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igObject::arkRegister(){igArkRegister(arkRegisterInternal);}

__internalFunctionList *igObject::arkRegisterInternal() {
    return igArkRegister(
        0,
        &_Meta,
        emptyArkRegisterInternal,
        emptyGetClassMetaSafe,
        getClassMetaSafe,
        "igObject",
        8,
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
    igUnsignedIntMetaField *refCountField;
    igUnsignedIntMetaField *poolIndexField;

    refCountField = igUnsignedIntMetaField::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    refCountField->_offset = 4;
    refCountField->_externalEnumStorage = &g_igObject_refCountDescriptorCell;
    refCountField->setFieldName("_refCount");
    refCountField->_persistent = 0;
    refCountField->_resetMethod = 3;
    _Meta->validateAndAppendMetaField(refCountField);
    refCountField->release();
    poolIndexField = igUnsignedIntMetaField::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    poolIndexField->_offset = 4;
    poolIndexField->_externalEnumStorage = &g_igObject_memPoolIndexDescriptorCell;
    poolIndexField->setFieldName("_memPoolIndex");
    poolIndexField->_persistent = 0;
    poolIndexField->_resetMethod = 3;
    _Meta->validateAndAppendMetaField(poolIndexField);
    poolIndexField->release();
}

void *igObject::operator new(unsigned int cSize, unsigned int allocSize, igMemoryPool *mp) {
    int total_size;
    igMemoryPool *pool;

    pool = mp;
    total_size = cSize + allocSize;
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
        if (instances) instances->remove(instances->find(object));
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

static inline int isValid(igMetaObject *m) { return (m->_validity & 4) != 0; }

namespace Gap {
namespace Core {

void igObject::commission() {
    igMetaObject *meta = getMeta();
    if (((meta != 0) && isValid(meta)) || (ArkCore->isInitStarted() == 0) || (ArkCore->_isBootstrapped != 0)) {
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
    userAllocateFields(1);
}

void igObject::resetFields() {
    __internalObjectList *fields = getMeta()->_metaFields;
    int first = igObject::getClassMeta()->_metaFields->_count;
    int count = fields->_count;
    for (int i = first; i < count; i++) {
        ((igMetaField *)fields->get(i))->reset(this);
    }
    userResetFields(1);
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
    userResetFields(1);
}

void igObject::destruct() {
    __internalObjectList *q;
    int i;
    int n;

    userDeallocateFields();
    q = getMeta()->_metaFields;
    i = igObject::getClassMeta()->_metaFields->_count;
    n = q->_count;
    for (; i < n; i++) {
        ((igMetaField *)q->get(i))->destruct(this);
    }
}

void igObject::decommission() {
    __internalObjectList *q;
    int i;
    int n;

    q = getMeta()->_metaFields;
    i = igObject::getClassMeta()->_metaFields->_count;
    n = q->_count;
    for (; i < n; i++) {
        ((igMetaField *)q->get(i))->decommission(this);
    }
}

int igObject::getIoSize() const {
    igMetaObject *m0 = getMeta();
    igMetaObject *m;
    int size, i, n;
    igGetMetaObjectFunction *fp;
    fp = m0->_writeProxy;
    if (fp != 0) { m = fp(); } else { m = m0; }
    if (m->_persistent == 0) return 0;
    size = 8;
    i = igObject::_Meta->getMetaFieldCount();
    n = m->getMetaFieldCount();
    for (; i < n; i++) { size += m->getIndexedMetaField(i)->getIoSize(this); }
    return size;
}

int igObject::writeToMemory(void *dst, igDirectory *dir, igMetaObjectList *mlist, bool endianSwap) {
    igMetaObject *meta = getMeta();
    if (meta->_persistent == 0) {
        return 0;
    }
    preWrite();
    int index = 0;
    igMetaObject *writeMeta = (meta->_writeProxy != 0) ? meta->_writeProxy() : meta;
    if (mlist != 0) {
        index = igMetaObject::appendUniqueMetaObjectToListWithParents(mlist, writeMeta);
    }
    int count = writeMeta->getMetaFieldCount();
    int i = igObject::getClassMeta()->getMetaFieldCount();
    ((int *)dst)[0] = index;
    ((int *)dst)[1] = getIoSize();
    if (endianSwap) {
        igIntMetaField::getMetaField()->endianSwapMemory(dst, 2);
    }
    dst = (int *)dst + 2;
    for (; i < count; i++) {
        igMetaField *field = writeMeta->getIndexedMetaField(i);
        if (field->_persistent == 1 && field->_isRunTime == 0) {
            dst = (char *)dst + field->writeToMemory(this, dst, dir, endianSwap);
        }
    }
    return getIoSize();
}

int igObject::readFromMemoryVersion3(void *src, igDirectory *dir, igMetaObjectList *mlist, bool endianSwap) {
    igMetaObject *meta;
    char *data;
    int i;
    int count;
    int runTimeFields, readFields;
    igMetaField *field;
    meta = getMeta();
    if (meta->_persistent == 0) return 0;
    if (endianSwap) {
        igIntMetaField::getMetaField()->endianSwapMemory(src, 3);
    }
    data = (char *)src + sizeof(FieldRecordHead);
    i = igObject::getClassMeta()->getMetaFieldCount();
    count = meta->getMetaFieldCount();
    runTimeFields = 0;
    readFields = 0;
    for (; i < count; i++) {
        field = meta->getIndexedMetaField(i);
        if (field->_isRunTime != 0) {
            runTimeFields += 1;
            field->construct(this);
            if (field->isOfType(igRefMetaField::getClassMeta()) == 0 || ((igRefMetaField *)field)->_construct == 0) field->reset(this);
        } else if (readFields >= ((FieldRecordHead *)src)->fieldCount) {
            field->construct(this);
            if (field->isOfType(igRefMetaField::getClassMeta()) == 0 || ((igRefMetaField *)field)->_construct == 0) field->reset(this);
        } else {
            if (endianSwap) igShortMetaField::getMetaField()->endianSwapMemory(data, 2);
            if (i < *(short *)data + runTimeFields) {
                field->construct(this);
                if (field->isOfType(igRefMetaField::getClassMeta()) == 0 || ((igRefMetaField *)field)->_construct == 0) field->reset(this);
                if (endianSwap) igShortMetaField::getMetaField()->endianSwapMemory(data, 2);
            } else {
                readFields += 1;
                data += field->readFromMemoryVersion3(this, data, dir, endianSwap);
            }
        }
    }
    {
        int size = ((FieldRecordHead *)src)->size;
        if (endianSwap) igIntMetaField::getMetaField()->endianSwapMemory(src, 3);
        postRead();
        return size;
    }
}

int igObject::readFromMemory(void *src, igDirectory *dir, igMetaObjectList *mlist, bool endianSwap) {
    FieldRecordHead *head = (FieldRecordHead *)src;
    igMetaObject *meta;
    igShortListList *lists;
    igShortList *offsets;
    char *data;
    int i;
    int first;
    int count;
    int done;
    int next;
    short limit;
    igMetaField *field;
    int size;
    meta = getMeta();
    if (meta->_persistent == 0) {
        return 0;
    }
    lists = dir->_metaFieldPerObjectIndices;
    if (endianSwap) {
        igIntMetaField::getMetaField()->endianSwapMemory(head, 2);
    }
    offsets = lists->get(head->kind);
    data = (char *)&head->fieldCount;  /* this record format has no field count: the fields start in its place */
    first = igObject::getClassMeta()->getMetaFieldCount();
    count = meta->getMetaFieldCount();
    done = 0;
    next = 0;
    if (offsets->_count == 0) {
        limit = count;
    } else {
        limit = offsets->get(next++);
    }
    for (i = first; i < count; i++) {
        field = meta->getIndexedMetaField(i);
        if (i < limit) {
            field->construct(this);
            if (field->isOfType(igRefMetaField::getClassMeta()) == 0 || ((igRefMetaField *)field)->_construct == 0) {
                field->reset(this);
            }
        } else {
            done++;
            data += field->readFromMemory(this, data, dir, endianSwap);
            if (done == offsets->_count) {
                limit = count;
            } else {
                limit = offsets->get(next++);
            }
        }
    }
    size = head->size;
    if (endianSwap) {
        igIntMetaField::getMetaField()->endianSwapMemory(head, 2);
    }
    postRead();
    return size;
}

void igObject::printFields(unsigned int level, const char *indent) {
    igMetaField *field;
    __internalObjectList *fields;
    char *deeper;
    unsigned int count;
    unsigned int i;

    fields = getMeta()->_metaFields;
    IG_PRINTF(("%s0x%x (type %s)\n", indent, this, getMeta()->getName()));
    if (level != 0) {
        deeper = (char *)malloc((strlen(indent) + 2) * 4);
        sprintf(deeper, "\t%s", indent);
        clean();
        count = fields->_count;
        i = igObject::_Meta->_metaFields->_count;
        IG_PRINTF(("%s{\n", indent));
        for (; i < count; i++) {
            field = (igMetaField *)fields->get(i);
            field->print(this, level - 1, deeper);
        }
        IG_PRINTF(("%s}\n", indent));
        free(deeper);
    }
}

void igObject::copyConstruct(const igObject *src) {
    __internalObjectList *meta = getMeta()->_metaFields;
    int n = meta->_count;
    for (int i = igObject::getClassMeta()->getMetaFieldCount(); i < n; i++) {
        ((igMetaField *)meta->get(i))->copyConstruct(this, src);
    }
}

void igObject::copyDeep(const igObject *source) {
    igMetaObject *holder;
    __internalObjectList *meta;
    int n;
    int i;

    holder = getMeta();
    clean();
    ((igObject *)source)->clean();
    meta = holder->_metaFields;
    n = meta->_count;
    for (i = igObject::getClassMeta()->getMetaFieldCount(); i < n; i++) {
        ((igMetaField *)meta->get(i))->copyDeep(this, source);
    }
    userCopyDeep(source);
}

void igObject::copyShallow(const igObject *source) {
    __internalObjectList *m = this->getMeta()->_metaFields;
    int n = m->_count;
    int i;
    for (i = igObject::_Meta->getMetaFieldCount(); i < n; i++) {
        ((igMetaField *)m->get(i))->copyShallow(this, source);
    }
    this->userCopyShallow(source);
}

bool igObject::isAlikeDeep(const igObject *b) const {
    int i;
    __internalObjectList *fl;
    int n;
    if (b->getMeta() != getMeta()) return 0;
    fl = getMeta()->_metaFields;
    n = fl->_count;
    i = igObject::getClassMeta()->getMetaFieldCount();
    for (; i < n; i++) {
        if (!((igMetaField *)fl->get(i))->isAlikeDeep(this, b)) return 0;
    }
    return userIsAlikeDeep(b);
}

bool igObject::isAlikeShallow(const igObject *b) const {
    igMetaObject *meta;
    int i;
    __internalObjectList *fields;
    int count;
    meta = b->getMeta();
    if (meta != getMeta()) {
        return 0;
    }
    fields = getMeta()->_metaFields;
    count = fields->_count;
    for (i = igObject::getClassMeta()->getMetaFieldCount(); i < count; i++) {
        if (!((igMetaField *)fields->get(i))->isAlikeShallow(this, b)) {
            return 0;
        }
    }
    return userIsAlikeShallow(b);
}

bool igObject::isAlikeExactly(const igObject *b) const {
    igMetaObject *meta;
    int i;
    __internalObjectList *fields;
    int count;

    meta = b->getMeta();
    if (meta != getMeta()) {
        return 0;
    }
    fields = getMeta()->_metaFields;
    count = fields->_count;
    for (i = igObject::_Meta->getMetaFieldCount(); i < count; i++) {
        if (!((igMetaField *)fields->get(i))->isAlikeExactly(this, b)) {
            return 0;
        }
    }
    return 1;
}

void igObject::traverseFields(igVisitMetaFieldFuncRef visitFunc, void *travData){
    __internalObjectList *fields;
    int count;
    int i;
    igMetaField *field;
    if(visitFunc(this,0,travData)==1)return;
    this->clean();
    fields=this->getMeta()->_metaFields;
    count=fields->_count;
    for(i=igObject::_Meta->getMetaFieldCount();i<count;++i){
        field=(igMetaField *)fields->get(i);
        if(visitFunc(this,field,travData)!=1)field->traverse(this,visitFunc,travData);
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

/* A new object of the same class in the same pool, its contents copied the given way (an igObject copy method). */
igObject *igObject::createCopy(CopyMethod copyMethod) const {
    igMetaObject *meta = getMeta();
    igObject *copy = meta->createInstance(getMemoryPool());
    copy->copy(this, copyMethod);
    return copy;
}

int igObject::isOfType(const igMetaObject *kind) const {
    igMetaObject *meta = getMeta();
    while (meta != 0) {
        if (meta == kind) return 1;
        meta = meta->_parent;
    }
    return 0;
}

void *igObject::getClassStorage() const {
    return (char *)this - getMeta()->_runTimeSize;
}

/* Object storage dispatch: every helper re-selects the allocator from the object header
 * (Gap::Core::igObject::getMemoryPool) and calls one slot of that allocator's vtable, forwarding its arguments
 * unchanged. */
void *igObject::malloc(int size) const {
    igMemoryPool *allocator = getMemoryPool();
    return allocator->malloc(size);
}

void *igObject::mallocAligned(int size, unsigned short alignment) const {
    igMemoryPool *allocator = getMemoryPool();
    return allocator->mallocAligned(size, alignment);
}

void *igObject::calloc(int count, int size) const {
    igMemoryPool *allocator = getMemoryPool();
    return allocator->calloc(count, size);
}

void *igObject::realloc(void *storage, int size) const {
    igMemoryPool *allocator = getMemoryPool();
    return allocator->realloc(storage, size);
}

void *igObject::reallocAligned(void *storage, int size, unsigned short alignment) const {
    igMemoryPool *allocator = getMemoryPool();
    return allocator->reallocAligned(storage, size, alignment);
}
}
}

/* A null storage pointer returns without touching the allocator */
void igObject_FreeStorage(const igObject *object, void *storage) {
    if (storage != 0) {
        igMemoryPool *allocator = object->getMemoryPool();
        allocator->free(storage);
    }
}

namespace Gap {
namespace Core {

/* Same instruction body as igObject_FreeStorage. */
void igObject::free(void *storage) const {
    if (storage != 0) {
        igMemoryPool *allocator = getMemoryPool();
        allocator->free(storage);
    }
}

char *igObject::strdup(const char *string) const {
    char *copy;

    copy = (char *)malloc(strlen(string) + 1);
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
