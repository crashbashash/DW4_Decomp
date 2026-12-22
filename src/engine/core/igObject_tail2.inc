namespace Gap {
namespace Core {

igObject::igObject() {
    ((igRefCountWord *)&_refAndMemPool)->header.count = 1;
    ((igRefCountWord *)&_refAndMemPool)->header.flag = 0;
    ((igRefCountWord *)&_refAndMemPool)->header.poolIndex = 0;
}

/* The copy constructor and the bootstrap constructor are the ones the bootstrap classes (igMetaField,
 * igMetaObject, igMemoryPool, __internalNonRefCountedObjectList) construct their base with: the header
 * through the default constructor, then the pool index the object was allocated from. The copy also keeps
 * the source's flag bit. */
igObject::igObject(const igObject &other) {
    new (this, 0) igObject;
    ((igRefCountWord *)&_refAndMemPool)->bytes.flag = ((igRefCountWord *)&other._refAndMemPool)->bytes.flag;
    if (ArkCore->_isBootstrapped != 0) {
        ((igRefCountWord *)&_refAndMemPool)->bytes.poolIndex = ((char)igMemoryPool::getMemoryPoolIndex((igMemoryPool *)(igMemoryPool::getContainingMemoryPool((const void *)(getClassStorage())))));
    }
}

igObject::igObject(bool bootstrap) {
    void **owner;

    new (this, 0) igObject;
    if (ArkCore->_isBootstrapped != 0) {
        owner = (void **)(igMemoryPool::getContainingMemoryPool((const void *)(getClassStorage())));
        if (owner != 0) {
            ((igRefCountWord *)&_refAndMemPool)->bytes.poolIndex = ((igMemoryPool *)(owner))->getMemoryPoolIndex();
        } else {
            ((igRefCountWord *)&_refAndMemPool)->bytes.poolIndex = 0;
        }
    } else {
        ((igRefCountWord *)&_refAndMemPool)->bytes.poolIndex = 0;
    }
}

/* Shared default virtual slots that almost every class inherits, so most are empty or return a
 * constant. The slot number is the only name evidence, so the bodies are documented by what they
 * do. The `__<addr>` names are distinct bodies resolved to the same slot. */
void igObject::__bootstrapDestruct()
{
}

/* Slot 1 default: empty. */
void igObject::constructFields(int flags)
{
}

/* Slot 2 default: empty. */
void igObject::destructFields()
{
}

/* Slot 3 default: empty. */
void igObject::userDeepCopy(igObject *source)
{
}

/* Slot 7 default: empty. */
void igObject::userConstruct(int flag)
{
}

void igObject::userDestruct()
{
}

/* Slot 4 default: empty. */
void igObject::userShallowCopy(int source)
{
}

/* Slot 5 default: always 1. */
bool igObject::userIsAlikeDeep(igObject *other)
{
    return 1;
}

/* Slot 6 default: always 1. */
bool igObject::userIsAlikeShallow(igObject *other)
{
    return 1;
}

/* Slot 11 default: empty. */
void igObject::resetFields(int flags)
{
}

/* Slot 9 default: empty. */
void igObject::initDefaults()
{
}

/* Slot 10 default: empty. */
void igObject::releaseDefaults()
{
}

/* Slot 12 default: empty. */
void igObject::userPreWrite()
{
}

/* Slot 13 default: empty. */
void igObject::userWriteFilePreProcess()
{
}

/* Slot 15 default: empty. */
void igObject::userPostLoad()
{
}

/* Slot 14 default: empty. */
void igObject::userPostRead()
{
}

/* Slot 16 default: empty. */
void igObject::trimCapacity()
{
}

/* Slot 17 default: empty. */
void igObject::userApplyWriteProxy(int value)
{
}

/* Slot 18 default: empty. */
void igObject::userMakeConcrete(igMetaObject *meta)
{
}

void igObject::constructDerived(igMetaObject *meta) {
    igMemoryPool *a;
    igMetaObject *l;
    *(void **)((char *)this + ArkCore->getVTableOffset()) = meta->_vTablePointer;
    ((igRefCountWord *)&_refAndMemPool)->word = 0;
    ((igRefCountWord *)&_refAndMemPool)->bits.count = 1;
    ((igRefCountWord *)&_refAndMemPool)->bytes.flag = 0;
    a = igMemoryPool::getContainingMemoryPool((const void *)(getClassStorage()));
    if (a != 0) {
        ((igRefCountWord *)&_refAndMemPool)->bytes.poolIndex = a->getMemoryPoolIndex();
    } else {
        ((igRefCountWord *)&_refAndMemPool)->bytes.poolIndex = 0;
    }
    commission();
    construct();
    internalResetFields();
    initDefaults();
    userConstruct(0);
    l = getMeta();
    if (l != 0) {
        l->_instanceCount = l->_instanceCount + 1;
        if (l->_instances != 0) {
            l->_instances->append(this);
        }
    }
}

void igObject::constructDerivedFromFile(igMetaObject *meta) {
    igMemoryPool *g;

    *(void **)((char *)this + ArkCore->getVTableOffset()) = meta->_vTablePointer;
    ((igRefCountWord *)&_refAndMemPool)->pooled.count = 1;
    ((igRefCountWord *)&_refAndMemPool)->pooled.flag = 0 & 1;
    g = igMemoryPool::getContainingMemoryPool((const void *)(getClassStorage()));
    if (g != 0) {
        ((igRefCountWord *)&_refAndMemPool)->pooled.poolIndex = g->getMemoryPoolIndex();
    } else {
        ((igRefCountWord *)&_refAndMemPool)->pooled.poolIndex = 0;
    }
    commission();
}

void igObject::finishConstructDerivedFromFile(igMetaObject *meta) {
    __internalNonRefCountedObjectList *instances;
    igMetaObject *type;

    if ((meta != 0) && (meta->_abstractProxy != 0)) {
        userMakeConcrete(meta);
    }
    constructFields(0);
    resetFields(0);
    userConstruct(1);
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
    void *refCountName;
    void *poolIndexName;
    int *header;
    int *header2;
    int count;
    int count2;
    int pool;
    int pool2;
    igUnsignedIntMetaField *refCountField;
    igUnsignedIntMetaField *poolIndexField;
    void *interned;
    void *interned2;

    refCountField = igUnsignedIntMetaField::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    refCountField->_offset = 4;
    refCountField->_externalEnumStorage = &g_igObject_refCountDescriptorCell;
    if ("_refCount" == 0) {
        interned = (void *)(0);
    } else {
        interned = (((void *)Gap::Core::igInternalStringPool::getDefault()->setString((const char *)"_refCount")));
    }
    refCountName = (interned);
    refCountField->setFieldName(&refCountName);
    if (refCountName != 0) {
        header = (int *)((char *)refCountName - 8);
        count = *(int *)((char *)(refCountName) - 4) - 1;
        *(int *)((char *)(refCountName) - 4) = count;
        if (count == 0) {
            ((Gap::Core::igStringPoolContainer *)(*header))->internalRelease((Gap::Core::igStringPoolItem *)header);
        }
    }
    refCountField->_persistent = 0;
    refCountField->_resetMethod = 3;
    _Meta->validateAndAppendMetaField(refCountField);
    refCountField->release();
    poolIndexField = igUnsignedIntMetaField::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    poolIndexField->_offset = 4;
    poolIndexField->_externalEnumStorage = &g_igObject_memPoolIndexDescriptorCell;
    if ("_memPoolIndex" == 0) {
        interned2 = (void *)(0);
    } else {
        interned2 = (((void *)Gap::Core::igInternalStringPool::getDefault()->setString((const char *)"_memPoolIndex")));
    }
    poolIndexName = (interned2);
    poolIndexField->setFieldName(&poolIndexName);
    if (poolIndexName != 0) {
        header2 = (int *)((char *)poolIndexName - 8);
        count2 = *(int *)((char *)(poolIndexName) - 4) - 1;
        *(int *)((char *)(poolIndexName) - 4) = count2;
        if (count2 == 0) {
            ((Gap::Core::igStringPoolContainer *)(*header2))->internalRelease((Gap::Core::igStringPoolItem *)header2);
        }
    }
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
        /* no pool at all: the prefix is not added on this path (retail behaviour) */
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
            object->userDestruct();
            object->releaseDefaults();
            object->__bootstrapDestruct();
            igMemory::igFree((Gap::igMemoryRef)object);
            return;
        }
        igMetaObject *type = object->getMeta();
        type->_instanceCount = (int)((unsigned)type->_instanceCount - 1);
        void *instances = (void *)type->_instances;
        if (instances) ((__internalNonRefCountedObjectList *)instances)->remove(((__internalNonRefCountedObjectList *)instances)->find(object));
        object->trimCapacity();
        object->userDestruct();
        object->releaseDefaults();
        object->destruct();
        object->decommission();
        igMemory::igFree((Gap::igMemoryRef)object->getClassStorage());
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
            ((igMetaFieldView **)fields->_data)[i]->ZeroValue((int)this);
        }
    }
}

void igObject::construct() {
    __internalObjectList *fields = getMeta()->_metaFields;
    int first = igObject::getClassMeta()->_metaFields->_count;
    int count = fields->_count;
    for (int i = first; i < count; i++) {
        ((igMetaFieldView **)fields->_data)[i]->ConstructValue((int)this);
    }
    constructFields(1);
}

void igObject::resetFields() {
    __internalObjectList *fields = getMeta()->_metaFields;
    int first = igObject::getClassMeta()->_metaFields->_count;
    int count = fields->_count;
    for (int i = first; i < count; i++) {
        (((igMetaField **)fields->_data)[i])->reset(this);
    }
    resetFields(1);
}

void igObject::internalResetFields() {
    __internalObjectList *fields = getMeta()->_metaFields;
    int first = igObject::getClassMeta()->_metaFields->_count;
    int count = fields->_count;
    for (int i = first; i < count; i++) {
        igMetaFieldView *field = ((igMetaFieldView **)fields->_data)[i];
        if (field->IsConstruct() == 0) {
            ((igMetaField *)field)->reset(this);
        }
    }
    resetFields(1);
}

void igObject::destruct() {
    __internalObjectList *q;
    int i;
    int n;

    destructFields();
    q = getMeta()->_metaFields;
    i = igObject::getClassMeta()->_metaFields->_count;
    n = q->_count;
    for (; i < n; i++) {
        ((igMetaFieldView **)q->_data)[i]->DestructValue((int)this);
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
        ((igMetaFieldView **)q->_data)[i]->ClearValue((int)this);
    }
}

int igObject::getIoSize() const {
    igMetaObject *m0 = ((igObject *)this)->getMeta();
    igMetaObject *m;
    int size, i, n;
    igMetaObject *(*fp)();
    fp = (igMetaObject *(*)())m0->_writeProxy;
    if (fp != 0) { m = fp(); } else { m = m0; }
    if (m->_persistent == 0) return 0;
    size = 8;
    i = igObject::_Meta->getMetaFieldCount();
    n = m->getMetaFieldCount();
    for (; i < n; i++) { size += ((igMetaFieldView *)m->getIndexedMetaField(i))->GetRawFieldMemSize((int)(igObject *)this); }
    return size;
}

int igObject::writeToMemory(void *dst, igDirectory *dir, igMetaObjectList *mlist, bool endianSwap) {
    igMetaObject *meta = getMeta();
    if (meta->_persistent == 0) {
        return 0;
    }
    userPreWrite();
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
            ((igMetaFieldView *)field)->ConstructValue((int)this);
            if (field->isOfType(igRefMetaField::getClassMeta()) == 0 || ((igRefMetaField *)field)->_construct == 0) field->reset(this);
        } else if (readFields >= ((FieldRecordHead *)src)->fieldCount) {
            ((igMetaFieldView *)field)->ConstructValue((int)this);
            if (field->isOfType(igRefMetaField::getClassMeta()) == 0 || ((igRefMetaField *)field)->_construct == 0) field->reset(this);
        } else {
            if (endianSwap) igShortMetaField::getMetaField()->endianSwapMemory(data, 2);
            if (i < *(short *)data + runTimeFields) {
                ((igMetaFieldView *)field)->ConstructValue((int)this);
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
        userPostRead();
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
    igMetaFieldView *field;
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
        field = (igMetaFieldView *)meta->getIndexedMetaField(i);
        if (i < limit) {
            field->ConstructValue((int)this);
            if (((igObject *)field)->isOfType(igRefMetaField::getClassMeta()) == 0 || ((igRefMetaField *)field)->_construct == 0) {
                ((igMetaField *)field)->reset(this);
            }
        } else {
            done++;
            data += ((igMetaField *)field)->readFromMemory(this, data, dir, endianSwap);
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
    userPostRead();
    return size;
}

void igObject::printFields(int depth, int indent) {
    void **field;
    __internalObjectList *fields;
    int prefix;
    unsigned int count;
    unsigned int i;

    fields = (this->getMeta()->_metaFields);
    IG_PRINTF(("%s0x%x (type %s)\n", indent, (void * *)this, ((igObject *)this)->getMeta()->getName()));
    if (depth != 0) {
        prefix = (int)malloc((strlen((const char *)indent) + 2) * 4);
        sprintf((char *)prefix, "\t%s", indent);
        this->trimCapacity();
        count = fields->_count;
        i = igObject::_Meta->_metaFields->_count;
        IG_PRINTF(("%s{\n", indent));
        for (; i < count; i++) {
            int *base = (int *)fields->_data;
            field = (void **)base[i];
            { int d = depth - 1; ((igMetaFieldView *)field)->Print((int)(void * *)this, d, prefix); }
        }
        IG_PRINTF(("%s}\n", indent));
        free((void *)prefix);
    }
}

void igObject::copyConstruct(const igObject *src) {
    __internalObjectList *meta = getMeta()->_metaFields;
    int n = meta->_count;
    for (int i = igObject::getClassMeta()->getMetaFieldCount(); i < n; i++) {
        ((igMetaField *)meta->_data[i])->copyConstruct(this, src);
    }
}

void igObject::copyDeep(igObject *source) {
    igMetaObject *holder;
    __internalObjectList *meta;
    int n;
    int i;

    holder = getMeta();
    trimCapacity();
    source->trimCapacity();
    meta = holder->_metaFields;
    n = meta->_count;
    for (i = igObject::getClassMeta()->getMetaFieldCount(); i < n; i++) {
        ((igMetaField *)(((int *)meta->_data)[i]))->copyDeep((igObject *)((int)this), (igObject *)((int)source));
    }
    userDeepCopy(source);
}

void igObject::copyShallow(int source) {
    __internalObjectList *m = this->getMeta()->_metaFields;
    int n = m->_count;
    int i;
    for (i = igObject::_Meta->getMetaFieldCount(); i < n; i++) {
        ((igMetaField *)(((int *)m->_data)[i]))->copyShallow((igObject *)((int)this), (igObject *)source);
    }
    this->userShallowCopy(source);
}

bool igObject::isAlikeDeep(igObject *b) {
    int i;
    __internalObjectList *fl;
    int n;
    if (b->getMeta() != getMeta()) return 0;
    fl = getMeta()->_metaFields;
    n = fl->_count;
    i = igObject::getClassMeta()->getMetaFieldCount();
    for (; i < n; i++) {
        if (!((igMetaField *)(((int *)fl->_data)[i]))->isAlikeDeep((igObject *)((int)this), (igObject *)((int)b))) return 0;
    }
    return userIsAlikeDeep(b);
}

bool igObject::isAlikeShallow(igObject *b) {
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
        if (!((igMetaField *)(((int *)fields->_data)[i]))->isAlikeShallow((igObject *)((int)this), (igObject *)((int)b))) {
            return 0;
        }
    }
    return userIsAlikeShallow(b);
}

bool igObject::isAlikeExactly(void *b) const {
    igMetaObject *meta;
    int i;
    __internalObjectList *fields;
    int count;

    meta = ((igObject *)b)->getMeta();
    if (meta != ((igObject *)this)->getMeta()) {
        return 0;
    }
    fields = ((igObject *)this)->getMeta()->_metaFields;
    count = fields->_count;
    for (i = igObject::_Meta->getMetaFieldCount(); i < count; i++) {
        if (!((igMetaField *)(((int *)fields->_data)[i]))->isAlikeExactly((igObject *)((int)(void *)this), (igObject *)((int)b))) {
            return 0;
        }
    }
    return 1;
}

void igObject::traverseFields(Visitor callback, void *context){
    __internalObjectList *fields;
    int count;
    int i;
    igMetaFieldView *field;
    if(callback(this,0,context)==1)return;
    this->trimCapacity();
    fields=this->getMeta()->_metaFields;
    count=fields->_count;
    for(i=igObject::_Meta->getMetaFieldCount();i<count;++i){
        field=((igMetaFieldView **)fields->_data)[i];
        if(callback(this,field,context)!=1)field->ReleaseElements((int)this,(int)callback,(int)context);
    }
}

void igObject::copy(igObject *source, int copyMode) {
    switch (copyMode) {
    case 1:
        copyDeep(source);
        break;
    case 0:
        copyShallow((int)source);
        break;
    case 2:
        copyConstruct(source);
        break;
    }
}

/* Generic clone of any object. Asks the source for its metaobject through vtable slot 20 (the
 * GetMetaObject slot), creates an instance of that class on the source's own allocator and copies
 * the contents across. `copyMode` is passed to the contents copy unchanged (the copy dispatches on
 * 0, 1 and 2). */
igObject *igObject::cloneViaMetadata(int copyMode) {
    igMetaObject *meta = getMeta();
    igObject *copy = meta->createInstance(getMemoryPool());
    copy->copy(this, copyMode);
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

/* Copy a C string into storage owned by `self`: allocate strlen + 1 bytes with the igObject
 * storage allocator (vtable slot 216, Gap::Core::igObject::malloc), strcpy into it and return the
 * copy. */
char *igObject::strdup(const char *string) const {
    char *copy;

    copy = (char *)malloc(strlen(string) + 1);
    strcpy(copy, string);
    return copy;
}

igMemoryPool *igObject::getMemoryPool() const {
    return igMemoryPool::getMemoryPoolByIndex(((igRefCountWord *)&_refAndMemPool)->bytes.poolIndex);
}

igSmartPointer<igObject> igObject::createCopyRef(int copyMode) const {
    igSmartPointer<igObject> created(((igObject *)this)->cloneViaMetadata(copyMode), kRetainReference);
    created.release();
    return created;
}
}
}

