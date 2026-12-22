namespace Gap {
namespace Core {

/* The new instance arrives with one reference; the pointer takes its own and drops that one. */
igSmartPointer<igObject> igMetaObject::createInstanceRef() const
{
    igSmartPointer<igObject> created(createInstance(), kRetainReference);
    igObject::release(created.get());
    return created;
}

igSmartPointer<igObject> igMetaObject::createInstanceRef(igMemoryPool *mp) const
{
    igSmartPointer<igObject> created(createInstance(mp), kRetainReference);
    igObject::release(created.get());
    return created;
}

igMetaObject::igMetaObject(bool boot) : igObject(boot)
{
    new (this, 0) igMetaObject;
    _metaFields = __internalObjectList::_instantiateFromPool(0);
}

igMetaObject::igMetaObject()
{
    _metaFields = 0;
    _instances = 0;
    _children = 0;
    _parent = 0;
    _abstractProxy = 0;
    _writeProxy = 0;
    _templateObject = 0;
    _volatile = 0;
    _persistent = 1;
    _abstractState = 0;
    _majorVersion = 1;
    _minorVersion = 0;
    _index = 0;
    _id = 0;
    _metaFields = 0;
    _runTimeSize = 0;
    _instanceCount = 0;
    _validity = 0;
    _sizeofSize = -1;
    _setupFunction = 0;
    _cleanupFunction = 0;
    _getMetaObjectFunction = 0;
    _requiredAlignment = 4;
    _vTablePointer = 0;
    _poolName = (const char *)0;
}

/* The names start empty and nothing else is copied. */
igMetaObject::igMetaObject(const igMetaObject &other) : igObject(other)
{
}

void igMetaObject::__bootstrapDestruct()
{
    igObject::release(_metaFields);
    igObject::release(_children);
}

igObject *igMetaObject::createInstance() const
{
    return createInstance(igMemoryPool::getCurrentMemoryPool());
}

igObject *igMetaObject::createInstance(igMemoryPool *mp) const
{
    if (_abstractProxy != 0) {
        return _abstractProxy()->createInstance(mp);
    }
    if (_abstractState == 1) {
        return 0;
    }
    if (mp == 0) {
        if (_poolName.p != 0 && *_poolName.p != 0) {
            mp = igGetMemoryPool(_poolName.p);
            if (mp == 0) {
                mp = igMemoryPool::getCurrentMemoryPool();
            }
        } else {
            mp = igMemoryPool::getCurrentMemoryPool();
        }
    }
    int runTimeSize = _runTimeSize;
    char *storage = (char *)mp->malloc(runTimeSize + _sizeofSize);
    igObject *object = (igObject *)(storage + runTimeSize);
    if (object != 0) {
        object->constructDerived((igMetaObject *)this);
    }
    return object;
}

igObject *igMetaObject::createPersistentInstance(igMemoryPool *mp) const
{
    if (!isValid()) {
        return 0;
    }
    if (_abstractProxy != 0) {
        return _abstractProxy()->createPersistentInstance(mp);
    }
    if (_abstractState == 1) {
        return 0;
    }
    if (mp == 0) {
        if (_poolName.p != 0 && *_poolName.p != 0) {
            mp = igGetMemoryPool(_poolName.p);
            if (mp == 0) {
                mp = igMemoryPool::getCurrentMemoryPool();
            }
        } else {
            mp = igMemoryPool::getCurrentMemoryPool();
        }
    }
    int runTimeSize = _runTimeSize;
    char *storage = (char *)mp->malloc(runTimeSize + _sizeofSize);
    igObject *object = (igObject *)(storage + runTimeSize);
    if (object != 0) {
        object->constructDerivedFromFile((igMetaObject *)this);
    }
    return object;
}

void igMetaObject::initParentInfo(igMetaObject *parent)
{
    if (parent != 0) {
        if (parent->_children == 0) {
            parent->_children = __internalNonRefCountedObjectList::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
        }
        parent->_children->append(this);
        _parent = parent;
        _vTablePointer = parent->_vTablePointer;
        _requiredAlignment = _parent->_requiredAlignment;
        _runTimeSize = _parent->_runTimeSize;
        _sizeofSize = _parent->_sizeofSize;
        int count = parent->_metaFields->_count;
        for (int i = 0; i < count; i++) {
            appendMetaField(parent->getIndexedMetaField(i));
        }
    }
}

int igMetaObject::getInstanceCount(bool includeDerived) const
{
    int count = _instanceCount;
    if (includeDerived) {
        if (_children != 0) {
            int i;
            int childCount = _children->_count;
            for (i = 0; i < childCount; i++) {
                count += ((igMetaObject **)_children->_data)[i]->getInstanceCount(true);
            }
        }
    }
    return count;
}

void igMetaObject::setName(const char *name)
{
    _name = name;
}

void igMetaObject::appendMetaField(igMetaField *meta)
{
    _metaFields->append(meta);
}

void igMetaObject::validateAndAppendMetaField(igMetaField *meta)
{
    meta->validate();
    appendMetaField(meta);
}

void igMetaObject::validateAndSetMetaField(int index, igMetaField *meta)
{
    meta->validate();
    _metaFields->set(index, meta);
}

igMetaField *igMetaObject::getMetaField(igMetaField *which) const
{
    return which;
}

igMetaField *igMetaObject::getIndexedMetaField(int index) const
{
    return ((igMetaField **)_metaFields->_data)[index];
}

igMetaField *igMetaObject::getMetaField(const char *fieldName) const
{
    return (igMetaField *)_metaFields->search((igStringMetaField *)igMetaField::k_fieldName, fieldName);
}

void igMetaObject::instantiateAndAppendFields(FieldFactory *instFuncs, int count)
{
    for (int i = 0; i < count; i++) {
        igMetaField *field = instFuncs[i](igGetMemoryPool(kIGMemoryPoolHandleMetaData));
        appendMetaField(field);
        field->release();
    }
}

void igMetaObject::setMetaFieldBasicPropertiesAndValidateAll(const char **names, igMetaField ***enumStorage, int *offsets, int start)
{
    int count = getMetaFieldCount();
    for (int row = 0; start < count; start++, row++) {
        igMetaField *field = ((igMetaField **)_metaFields->_data)[start];
        field->setBasicProperties(names[row], enumStorage[row], offsets[row], this);
        field->validate();
    }
}

void igMetaObject::validate()
{
    int offset;
    int minAlignment;
    unsigned short alignment;
    int i;
    igMetaField *field;
    int count;
    int runTimeCount;
    int end;
    unsigned short maxAlignment;
    int maxEnd;
    bool ownField;
    count = getMetaFieldCount();
    offset = 0;
    maxEnd = 0;
    minAlignment = 4;
    runTimeCount = 0;
    maxAlignment = 4;
    for (i = 0; i < count; i++) {
        field = getIndexedMetaField(i);
        alignment = field->computeRequiredAlignment();
        if (maxAlignment < alignment) maxAlignment = alignment;
        if (field->_isRunTime != 0) {
            runTimeCount++;
            offset = ~(alignment - 1) & (offset - field->_size);
            field->_offset = offset;
        } else {
            ownField = 0;
            if (_parent == 0 || _parent->getMetaFieldCount() <= i) {
                ownField = 1;
            } else if (_parent->getIndexedMetaField(i) != field) {
                ownField = 1;
            }
            if (ownField) {
                field->_internalIndex = i - runTimeCount;
                field->_parentMetaObject = this;
            }
            minAlignment = (alignment < minAlignment) ? minAlignment : alignment;
        }
        end = field->_offset; end += field->_size;
        if (maxEnd < end) maxEnd = end;
    }
    _requiredAlignment = maxAlignment;
    if (_sizeofSize != -1) _runTimeSize = -(offset & ~(minAlignment - 1));
    setValid();
    ArkCore->callClassRegistrationFunctions(this);
}

int igMetaObject::isOfType(const igMetaObject *meta) const
{
    const igMetaObject *type = this;
    while (type != 0) {
        if (meta == type) {
            return 1;
        }
        type = type->_parent;
    }
    return 0;
}

int igMetaObject::getChildCount() const
{
    if (_children == 0) {
        return 0;
    }
    return _children->_count;
}

igMetaObject *igMetaObject::getChild(int index) const
{
    return ((igMetaObject **)_children->_data)[index];
}

/* The class itself is the derived type 0, then each child is followed by its own derived types. */
igMetaObject *igMetaObject::getDerivedType(int index) const
{
    if (index == 0) {
        return (igMetaObject *)this;
    }
    if (_children == 0) {
        return 0;
    }
    int childCount = _children->_count;
    int first = 1;
    for (int i = 0; i < childCount; i++) {
        igMetaObject *child = ((igMetaObject **)_children->_data)[i];
        int next = child->getDerivedTypeCount();
        next += first;
        if (index < next) {
            return child->getDerivedType(index - first);
        }
        first = next;
    }
    return 0;
}

int igMetaObject::getDerivedTypeCount() const
{
    int count;
    if (_children == 0) return 1;
    int childCount = _children->_count;
    count = 1;
    for (int i = 0; i < childCount; i++) {
        count += ((igMetaObject **)_children->_data)[i]->getDerivedTypeCount();
    }
    return count;
}

igMetaObject *igMetaObject::findType(const char *name)
{
    return ArkCore->getObjectMeta(name);
}

int igMetaObject::getMetaFieldCount() const
{
    return _metaFields->_count;
}

void igMetaObject::registerClassDestructor(void (*f)())
{
    ArkCore->registerClassDestructor(f);
}

void igMetaObject::registerClassRegistrationCallback(void (*f)(igMetaObject *))
{
    ArkCore->registerClassRegistrationCallback(f);
}

void igMetaObject::appendRunTimeField(igMetaField *mf)
{
    setInvalid();
    mf->_isRunTime = 1;
    mf->_parentMetaObject = this;
    mf->validate();
    int index = _metaFields->append(mf);
    int derivedCount = getDerivedTypeCount();
    for (int i = 1; i < derivedCount; i++) {
        igMetaObject *derived = getDerivedType(i);
        derived->setInvalid();
        derived->_metaFields->insert(index, mf);
    }
}

void igMetaObject::appendRunTimeFieldAndValidate(igMetaField *mf)
{
    appendRunTimeField(mf);
    validateWithChildren();
}

void igMetaObject::validateWithChildren()
{
    int count = getDerivedTypeCount();
    for (int i = 0; i < count; i++) {
        getDerivedType(i)->validate();
    }
}

int igMetaObject::appendUniqueMetaObjectToListWithParents(igMetaObjectList *moList, igMetaObject *mo)
{
    int i = moList->find(mo, 0);
    if (i != -1) {
        return i;
    }
    int n = moList->getCount();
    while (i == -1 && mo != 0) {
        moList->insert(n, mo);
        mo = mo->_parent;
        i = moList->find(mo, 0);
    }
    return moList->_count - 1;
}

int igMetaObject::getRegularFieldCount()
{
    int count = 0;
    for (int i = 0; i < getMetaFieldCount(); i++) {
        if (getIndexedMetaField(i)->_isRunTime == 0) {
            count++;
        }
    }
    return count;
}

/* The index in the object system's registry, which takes the class when it is not there yet. */
void igMetaObject::appendToArkCore()
{
    _index = ArkCore->getObjectMetaList()->find(this);
    if (_index == -1) {
        ArkCore->addObjectMeta(this);
        _index = ArkCore->getObjectMetaList()->find(this);
    }
}

igResult igMetaObject::moveVTable(igMemoryPool *pool)
{
    if (_vTablePointer == 0) return g_resultFailure;
    if (_abstractState != 0) return g_resultFailure;
    if (pool == 0) pool = igMemoryPool::getCurrentMemoryPool();
    int *end;
    int *start = (int *)_vTablePointer;
    end = start;
    while (!*end) end++;
    while (*end != 0) end++;
    unsigned int size = (char *)end - (char *)start;
    void *moved = pool->malloc(size);
    if (moved == 0) return g_resultFailure;
    memcpy(moved, _vTablePointer, size);
    _vTablePointer = moved;
    return g_resultSuccess;
}

const char *igMetaObject::getPool()
{
    return _poolName.p;
}

void igArkRegister(__internalFunctionList *(*registerFunc)())
{
    __internalFunctionList *functions = registerFunc();
    if (functions) {
        int count = functions->getCount();
        for (int i = 0; i < count; i++) {
            functions->get(i)();
        }
        delete functions;
    }
}

__internalFunctionList *igArkRegister(bool abstract, igMetaObject **metaObjectPtr,
    __internalFunctionList *(*parentRegisterFunc)(), igMetaObject *(*parentMetaFunc)(), igMetaObject *(*metaFunc)(),
    const char *name, int size, void *(*vtable)(), void (*initializeFunc)(), void (*userFunc)(), igDeferredFunctionPtr *defFuncs)
{
    igMemoryPool *pool = igGetMemoryPool(kIGMemoryPoolHandleMetaData);
    igMetaObject *meta;
    __internalFunctionList *functions;
    bool firstRegistration;
    if (*metaObjectPtr == 0) {
        char annotation[256];
        strcpy(annotation, "igMetaObject: ");
        if (name != 0) {
            strcat(annotation, name);
        }
        *metaObjectPtr = igMetaObject::_instantiateFromPool(pool);
    }
    meta = *metaObjectPtr;
    functions = 0;
    if (!meta->isBusy()) {
        meta->setBusy();
        firstRegistration = false;
        if (!meta->isValid()) {
            if (!meta->isInitialized()) {
                firstRegistration = true;
                if (!meta->isInheritanceInitialized()) {
                    functions = parentRegisterFunc();
                    meta->initParentInfo(parentMetaFunc());
                    meta->setInheritanceInitialized();
                }
                meta->setName(name);
                meta->setSizeofSize(size);
                meta->setGetMetaObjectFunction(metaFunc);
                meta->setAbstractState(abstract);
                if (!abstract) {
                    meta->setVTablePointer(vtable());
                }
                if (initializeFunc != 0) {
                    initializeFunc();
                }
                meta->setInitialized();
                meta->appendToArkCore();
                meta->release();
                igArkCore *core = ArkCore;
                if (core->getMoveVTablesToScratchPad() != 0 && core->getScratchPadMemoryPool() != 0 &&
                    core->getClassNamesToVTableCache() != 0 && core->getClassNamesToVTableCache()->find(name) != -1) {
                    meta->moveVTable(ArkCore->getScratchPadMemoryPool());
                }
            }
            meta->validate();
            meta->setup();
            if (functions == 0) {
                functions = new (igGetMemoryPool(kIGMemoryPoolHandleMetaData)) __internalFunctionList;
            }
            if (defFuncs != 0) {
                for (igDeferredFunctionPtr *function = defFuncs; *function != 0; function++) {
                    functions->append(*function);
                }
            }
            if (firstRegistration && userFunc != 0) {
                functions->append(userFunc);
            }
            meta->setValid();
        }
        meta->setUnbusy();
    }
    return functions;
}
}
}
