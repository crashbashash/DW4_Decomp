namespace Gap {
namespace Core {

void igDirectory::userRegister() {
    igDirEntry::getClassTypeSafe();
    igObjectDirEntry::getClassTypeSafe();
    igMemoryDirEntry::getClassTypeSafe();
    igExternalDirEntry::getClassTypeSafe();
    igExternalIndexedEntry::getClassTypeSafe();
    igExternalInfoEntry::getClassTypeSafe();
    igInfo::getClassTypeSafe();
    igResource::getClassTypeSafe();
}

void igDirectory::releaseDefaults() {
    igResult destroyed;
    int infoCount;
    int i;
    igInfo *info;

    if (_managingResource != 0) {
        for (i = 0; i < _externalDirectoryList->_count; i++) {
            _managingResource->unload(_externalDirectoryList->get(i)->_name.p);
        }
    }
    infoCount = getInfoCount();
    for (i = 0; i < infoCount; i++) {
        info = getInfo(i);
        if (info->_directory == this) {
            info->_directory = 0;
        }
    }
    igObject::releaseDefaults();
    if (_loadingSemaphore != 0 && _loadingSemaphore->isActive()) {
        destroyed = _loadingSemaphore->deactivate();
    }
}

igDirEntry *igDirectory::fastFindRefEntry(void *ref) const {
    igPointerList *refs = _refList;
    int idx;
    void *value;
    if (refs != 0) {
        idx = refs->sortedFind(ref);
        value = refs->get(idx);
        if (value == ref) {
            return get(idx);
        }
        return 0;
    }
    return (igDirEntry *)sortedSearch((igRefMetaField *)igDirEntry::k_ref, ref);
}

igDirEntry *igDirectory::getShared(int index) const
{
    return get(index);
}

void *igDirectory::getRef(int index) const {
    igPointerList *refs;

    refs = _refList;
    if (refs != 0) {
        return refs->get(index);
    }
    return getNonShared(index)->getRef();
}

void igDirectory::setRef(int index, void *ref) {
    if (_refList != 0 && _uniqueEntryList != 0) {
        igDirEntry *entry = getNonShared(index);
        entry->setRef(ref);
        entry->refRef(ref);
        _refList->set(index, ref);
    } else {
        getNonShared(index)->setRef(ref);
    }
}

igDirEntry *igDirectory::get(int index) const {
    if (_refList != 0) {
        igDirEntry *entry = getNonShared(index);
        entry->setRef(getRef(index));
        entry->_index = index;
        return entry;
    }
    return getNonShared(index);
}
}
}

static inline igObjectDirEntry *castBinding(igDirEntry *o) {
    if (o != 0 && o->isOfType(igObjectDirEntry::getClassMeta()) != 0) {
        return (igObjectDirEntry *)o;
    }
    return 0;
}

static inline igObjectRefMetaField *castRefField(igMetaField *o) {
    if (o != 0 && o->isOfType(igObjectRefMetaField::getClassMeta()) != 0) {
        return (igObjectRefMetaField *)o;
    }
    return 0;
}

namespace Gap {
namespace Core {

/* Points every reference to `fromReference`'s object (directory slots and the object-reference fields of
 * the directory's objects) at `toReference`'s; returns the number replaced. */
int igDirectory::replaceObjectInstance(igSmartPointer<igObject> fromReference, igSmartPointer<igObject> toReference) {
    int changed = 0;
    int i;
    int j;
    int n;
    igObject *current;
    igObjectDirEntry *item;
    for (i = 0; i < _count; i++) {
        current = fromReference.p;
        if (getRef(i) == current) {
            if (_refList != 0) {
                void *ref;
                igObject::release(fromReference.p);
                igObject::ref(toReference.p);
                ref = toReference.p;
                _refList->set(i, ref);
            } else {
                getNonShared(i)->setRef(toReference.p);
            }
            changed++;
        }
        item = castBinding(get(i));
        if (item != 0) {
            igSmartPointer<igObject> source((igObject *)item->_ref);
            if (source.get() == 0) {
                continue;
            }
            n = source.get()->getMeta()->getMetaFieldCount();
            for (j = 0; j < n; j++) {
                igObjectRefMetaField *f;
                f = castRefField(source.get()->getMeta()->getIndexedMetaField(j));
                if (f != 0) {
                    if (f->get(source.get()) == fromReference.p) {
                        f->set(source.get(), toReference.p);
                        changed++;
                    }
                }
            }
        }
    }
    return changed;
}

void igDirectory::removeInfo(const char *infoName) {
    removeInfo(_infoList->search((igStringMetaField *)igNamedObject::k_name, infoName));
}

void igDirectory::removeInfo(igInfo *info) {
    int idx;
    idx = _infoList->find(info, 0);
    if (-1 < idx) {
        _infoList->remove(idx);
    }
}

void igDirectory::appendInfo(igInfo *info) {
    _infoList->append(info);
    info->_directory = this;
}

igInfo *igDirectory::getInfo(const char *infoName) {
    return _infoList->search((igStringMetaField *)igNamedObject::k_name, infoName);
}

/* The lower bound is spelled `index <= -1` so it fuses into slti at. */
igInfo *igDirectory::getInfo(int index) {
    if (!(index <= -1)) {
        if (index < _infoList->_count) {
            return _infoList->get(index);
        }
    }
    return 0;
}

bool igDirectory::attemptResolve(igDirectory *parentDir, void *ref) {
    int i;
    igInfo *info;

    for (i = 0; i < _infoList->_count; i++) {
        info = _infoList->get(i);
        if (info->_resolveState == 1 && info->attemptResolve(parentDir, ref) == 1) {
            return 1;
        }
    }
    return 0;
}

bool igDirectory::contains(void *ref) {
    igSmartPointer<igDirEntry> h(fastFindRefEntry(ref));
    if (h.get() != 0) {
        return 1;
    }
    return 0;
}
}
}

static int addObjectCallback(igObject *object, igMetaField *field, void *travData) {
    igDirectory *directory = (igDirectory *)travData;
    int i;
    int n;
    if (object == 0) {
        return 1;
    }
    if (field != 0) {
        return field->addToDirectory(object, directory) == -1;
    }
    if (directory->contains(object) == 1) {
        return 1;
    }
    n = directory->_externalDirectoryList->_count;
    for (i = 0; i < n; i++) {
        if (directory->_externalDirectoryList->get(i)->attemptResolve(directory, object) == 1) {
            return 1;
        }
    }
    directory->addObjectRef(object, 0, 0);
    return 0;
}

namespace Gap {
namespace Core {

int igDirectory::addObject(igObject *obj, const char *name, int resolveMethod) {
    int index;

    if (obj != 0) {
        obj->traverseFields(addObjectCallback, this);
        index = binaryFind((igRefMetaField *)igDirEntry::k_ref, obj);
        get(index)->setName(name);
        return index;
    }
    return -1;
}

int igDirectory::binaryFind(const igRefMetaField *field, const void *key) const {
    int n;
    int lo;
    int hi;
    int mid;
    const void *value;
    if (field == 0) return -1;
    n = _count;
    hi = n - 1;
    if (n <= 0) return 0;
    lo = 0;
    while (lo < hi) {
        mid = (lo + hi) >> 1;
        value = field->get(get(mid));
        if (value < key) {
            lo = mid + 1;
        } else if (key < value) {
            hi = mid - 1;
        } else {
            return mid;
        }
    }
    value = field->get(get(lo));
    if (value < key) lo++;
    return lo;
}

int igDirectory::addObjectRef(igObject *obj, const char *name, int resolveMethod) {
    int index = 0;
    igMetaObject *info;
    igMemoryPool *pool;
    int mode;
    if (obj == 0) {
        return -1;
    }
    if (_count > 0) {
        index = binaryFind((igRefMetaField *)igDirEntry::k_ref, obj);
        if (_count > index && getRef(index) == obj) {
            return -1;
        }
    }
    if (obj != 0) {
        obj->clean();
        if (isOfType(igIGBFile::getClassMeta()) != 0) {
            if (_autoWriteFilePreProcessState == 1) {
                obj->preFileWrite();
            }
            {
                igGetMetaObjectFunction *writeProxy = obj->getMeta()->_writeProxy;
                if (writeProxy != 0) {
                    _concreteState = 0;
                    obj->makeAbstract(writeProxy());
                }
            }
        }
    }
    igSmartPointer<igObjectDirEntry> record = igObjectDirEntry::_instantiateRefFromPool(getMemoryPool());
    record->_index = index;
    insert(index, record);
    if (name != 0) {
        record->setName(name);
    }
    record->_resolveMethod = resolveMethod;
    record->_refType = 0;
    record->setRef(obj);
    if (_useMemoryPoolAssignmentsState != 0) {
        info = obj->getMeta();
        pool = 0;
        if (_forceWriteMemoryPoolInfoFromMetaState != 0 && info != 0 && info->getPool() != 0) {
            pool = igGetMemoryPool(info->getPool());
        }
        if (pool == 0) {
            pool = obj->getMemoryPool();
        }
        if (pool != 0) {
            mode = igGetCurrentMemoryPoolContext()->getMemoryPoolHandle(pool);
            if (mode == 1 || mode == 2) {
                mode = -1;
            }
            record->setMemoryPoolHandle(mode);
        }
    }
    if (obj != 0) {
        record->setTypeMeta(obj->getMeta());
    }
    return index;
}

int igDirectory::addMemoryRef(igMemoryRefMetaField *containingMetaField, void *mem, igMetaField *memType, int alignmentIndex, const char *name, int resolveMethod, bool doRefOnRead) {
    int index;
    igMemoryPool *pool;
    int poolIndex;
    if (mem == 0) return -1;
    index = 0;
    if (_count > 0) {
        index = binaryFind((igRefMetaField *)igDirEntry::k_ref, mem);
        if (index < _count) { void *r = getRef(index); if (r == mem) return -1; }
    }
    if (memType == 0) memType = igCharMetaField::getMetaField();
    igSmartPointer<igMemoryDirEntry> record = igMemoryDirEntry::_instantiateRefFromPool(getMemoryPool());
    record->_index = index;
    insert(index, record);
    if (name) record->setName(name);
    record->_resolveMethod = resolveMethod;
    record->_refType = 1;
    record->setMemType(memType);
    int size = ((igMemoryRef)mem)->getSize();
    record->_memSize = size;
    record->_alignmentTypeIndex = alignmentIndex;
    record->setRef(mem);
    record->_refCounted = doRefOnRead;
    if (_useMemoryPoolAssignmentsState) {
        pool = 0;
        if (_forceWriteMemoryPoolInfoFromMetaState && containingMetaField && containingMetaField->getPool()) pool = igGetMemoryPool(containingMetaField->getPool());
        if (pool == 0) pool = igMemoryPool::getContainingMemoryPool(mem);
        if (pool) {
            poolIndex = igGetCurrentMemoryPoolContext()->getMemoryPoolHandle(pool);
            if (poolIndex == 1 || poolIndex == 2) poolIndex = -1;
            record->setMemoryPoolHandle(poolIndex);
        }
    }
    return record->_index;
}

int igDirectory::addRawRef(void *raw, const char *name, int resolveMethod) {
    int idx, cnt;
    if (raw == 0) {
        return -1;
    }
    idx = binaryFind((igRefMetaField *)igDirEntry::k_ref, raw);
    cnt = _count;
    if (cnt > 0) {
        if (idx < cnt) {
            void *f = getRef(idx);
            if (f == raw) return -1;
        }
    }
    igSmartPointer<igDirEntry> entry = igDirEntry::_instantiateRefFromPool(getMemoryPool());
    entry->setName(name);
    entry->_resolveMethod = resolveMethod;
    entry->_refType = 2;
    entry->setRef(raw);
    entry->_index = idx;
    insert(idx, entry);
    return entry->_index;
}

void *igDirectory::findRefByEntryName(const char *name) const {
    igDirEntry *entry;

    entry = search((igStringMetaField *)igNamedObject::k_name, name);
    if (entry == 0) {
        return 0;
    }
    return entry->getRef();
}

igObject *igDirectory::findObjectRefByEntryName(const char *name) const {
    igDirEntry *entry;
    entry = search((igStringMetaField *)igNamedObject::k_name, name);
    if (entry == 0) return 0;
    if (entry->isOfType(igObjectDirEntry::getClassMeta()) != 0) return (igObject *)entry->getRef();
    return 0;
}

igDirEntry *igDirectory::findEntryByEntryName(const char *s) const {
    return search((igStringMetaField *)igNamedObject::k_name, s);
}

void igDirectory::makeAllConcrete() {
    unsigned count;
    unsigned i;
    igObjectDirEntry *entry;
    if (_concreteState != 1) {
        count = _count;
        i = 0;
        while (i < count) {
            entry = (igObjectDirEntry *)get(i);
            if (entry != 0 && entry->isOfType(igObjectDirEntry::getClassMeta()) != 0) {
                if (entry->_typeMeta != 0 && entry->_typeMeta->_abstractProxy != 0) {
                    ((igObject *)entry->getRef())->makeConcrete(entry->_typeMeta);
                }
            }
            i++;
        }
        _concreteState = 1;
    }
}

void igDirectory::setDirectoryName(const char *newName) {
    _name = newName;
}

bool igDirectory::resolveExternal(igExternalDirEntry *externalEntry) {
    if (externalEntry->_entryName.p != 0) {
        igDirEntry *it = findEntryByEntryName(externalEntry->_entryName.p);
        if (it) {
            externalEntry->setRef(it->getRef());
            return 1;
        }
    } else {
        int i = externalEntry->_entryIndex;
        int n = _count;
        if (i >= 0 && i < n) {
            igDirEntry *it = get(i);
            externalEntry->setRef(it->getRef());
            return 1;
        }
    }
    return 0;
}

unsigned int igDirectory::getInfoCount() const {
    return _infoList->_count;
}

int igDirectory::loadRef() {
    igResult waited;
    igResult signalled;
    int count;

    if (_loadingSemaphore == 0) {
        count = _loadedRefCount + 1;
        _loadedRefCount = count;
        return count;
    }
    waited = _loadingSemaphore->obtainResource(true);
    count = _loadedRefCount;
    if (waited.v == g_resultSuccess.v) {
        count += 1;
        _loadedRefCount = count;
        signalled = _loadingSemaphore->releaseResource();
    }
    return count;
}

int igDirectory::loadRelease() {
    int left;
    if (_loadingSemaphore == 0) {
        left = _loadedRefCount - 1;
        _loadedRefCount = left;
    } else {
        _loadingSemaphore->obtainResource(true);
        left = _loadedRefCount - 1;
        _loadedRefCount = left;
    }
    if (left <= 0) {
        if (_loadingSemaphore != 0) {
            _loadingSemaphore->releaseResource();
        }
        if (_managingResource != 0) {
            igDirectoryList *list = _managingResource->_directoryList;
            list->remove(list->find(this, 0));
        }
    } else {
        if (_loadingSemaphore != 0) {
            _loadingSemaphore->releaseResource();
        }
    }
    return left;
}

void igDirectory::createLoadingSemaphore() {
    if (_loadingSemaphore == 0) {
        _loadingSemaphore = igSemaphore::_instantiateRef();
        _loadingSemaphore->activate();
    }
}
}
}
