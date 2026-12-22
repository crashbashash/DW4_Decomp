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
    if (_managingResource != 0) {
        for (int i = 0; i < _externalDirectoryList->_count; i++) {
            _managingResource->unload(_externalDirectoryList->get(i)->_name.p);
        }
    }
    int infoCount = getInfoCount();
    for (int i = 0; i < infoCount; i++) {
        igInfo *info = getInfo(i);
        if (info->_directory == this) {
            info->_directory = 0;
        }
    }
    igObject::releaseDefaults();
    if (_loadingSemaphore != 0 && _loadingSemaphore->isActive()) {
        igResult destroyed = _loadingSemaphore->deactivate();
    }
}

igDirEntry *igDirectory::fastFindRefEntry(void *ref) const {
    igPointerList *refs = _refList;
    if (refs != 0) {
        int idx = refs->sortedFind(ref);
        if (refs->get(idx) == ref) {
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
    igPointerList *refs = _refList;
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

namespace Gap {
namespace Core {
/* Points every reference to `fromReference`'s object (directory slots and the object-reference fields of
 * the directory's objects) at `toReference`'s; returns the number replaced. */
/* Puts `toReference` in the place of `fromReference`: in the directory itself and in every field of its objects. Returns the
 * number of places. */
int igDirectory::replaceObjectInstance(igSmartPointer<igObject> fromReference, igSmartPointer<igObject> toReference) {
    int changed = 0;
    for (int i = 0; i < _count; i++) {
        igObject *from = fromReference.p;
        if (getRef(i) == from) {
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
        igObjectDirEntry *entry = igObjectDirEntry::dynamicCast(get(i));
        if (entry != 0) {
            igSmartPointer<igObject> source((igObject *)entry->_ref);
            if (source.get() == 0) {
                continue;
            }
            int fieldCount = source.get()->getMeta()->getMetaFieldCount();
            for (int j = 0; j < fieldCount; j++) {
                igObjectRefMetaField *field = igObjectRefMetaField::dynamicCast(source.get()->getMeta()->getIndexedMetaField(j));
                if (field != 0 && field->get(source.get()) == fromReference.p) {
                    field->set(source.get(), toReference.p);
                    changed++;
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
    int idx = _infoList->find(info, 0);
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

/* matching construct: `index >= 0` is another comparison in the code */
igInfo *igDirectory::getInfo(int index) {
    if (!(index <= -1) && index < _infoList->_count) {
        return _infoList->get(index);
    }
    return 0;
}

bool igDirectory::attemptResolve(igDirectory *parentDir, void *ref) {
    for (int i = 0; i < _infoList->_count; i++) {
        igInfo *info = _infoList->get(i);
        if (info->_resolveState == 1 && info->attemptResolve(parentDir, ref) == 1) {
            return 1;
        }
    }
    return 0;
}

bool igDirectory::contains(void *ref) {
    igSmartPointer<igDirEntry> entry(fastFindRefEntry(ref));
    if (entry.get() != 0) {
        return 1;
    }
    return 0;
}
}
}

static int addObjectCallback(igObject *object, igMetaField *field, void *travData) {
    igDirectory *directory = (igDirectory *)travData;
    int i;
    if (object == 0) {
        return 1;
    }
    if (field != 0) {
        return field->addToDirectory(object, directory) == -1;
    }
    if (directory->contains(object) == 1) {
        return 1;
    }
    int externalCount = directory->_externalDirectoryList->_count;
    for (i = 0; i < externalCount; i++) {
        if (directory->_externalDirectoryList->get(i)->attemptResolve(directory, object) == 1) {
            return 1;
        }
    }
    directory->addObjectRef(object, 0, igDirEntry::kLocal);
    return 0;
}

namespace Gap {
namespace Core {
int igDirectory::addObject(igObject *obj, const char *name, igDirEntry::ResolveMethod resolveMethod) {
    if (obj != 0) {
        obj->traverseFields(addObjectCallback, this);
        int index = binaryFind((igRefMetaField *)igDirEntry::k_ref, obj);
        get(index)->setName(name);
        return index;
    }
    return -1;
}

/* The place of the entry with `key` in the field the directory is sorted by, or the place where it belongs. */
int igDirectory::binaryFind(const igRefMetaField *field, const void *key) const {
    int lo;
    const void *value;
    if (field == 0) return -1;
    int count = _count;
    int hi = count - 1;
    if (count <= 0) return 0;
    lo = 0;
    while (lo < hi) {
        int mid = (lo + hi) >> 1;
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

/* Adds an entry for an object and returns its index; -1 without an object or when the directory has it already. The
 * entries are in the order of the addresses they refer to. An object going into a file is made ready for it, and becomes
 * abstract when its class is written as another class (the class's write proxy). */
int igDirectory::addObjectRef(igObject *obj, const char *name, igDirEntry::ResolveMethod resolveMethod) {
    int index = 0;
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
            igGetMetaObjectFunction *writeProxy = obj->getMeta()->_writeProxy;
            if (writeProxy != 0) {
                _concreteState = 0;
                obj->makeAbstract(writeProxy());
            }
        }
    }
    igSmartPointer<igObjectDirEntry> entry = igObjectDirEntry::_instantiateRefFromPool(getMemoryPool());
    entry->_index = index;
    insert(index, entry);
    if (name != 0) {
        entry->setName(name);
    }
    entry->_resolveMethod = resolveMethod;
    entry->_refType = igDirEntry::kObjectRef;
    entry->setRef(obj);
    if (_useMemoryPoolAssignmentsState) {
        /* the pool the object is to be read into: its class's when that is asked for, else the one it is in. -1 stands
         * for the default pool and the current one */
        igMetaObject *meta = obj->getMeta();
        igMemoryPool *pool = 0;
        if (_forceWriteMemoryPoolInfoFromMetaState && meta != 0 && meta->getPool() != 0) {
            pool = igGetMemoryPool(meta->getPool());
        }
        if (pool == 0) {
            pool = obj->getMemoryPool();
        }
        if (pool != 0) {
            int handle = igGetCurrentMemoryPoolContext()->getMemoryPoolHandle(pool);
            if (handle == kIGMemoryPoolHandleDefaultID || handle == kIGMemoryPoolHandleCurrentID) {
                handle = -1;
            }
            entry->setMemoryPoolHandle(handle);
        }
    }
    if (obj != 0) {
        entry->setTypeMeta(obj->getMeta());
    }
    return index;
}

/* Adds an entry for `mem`, whose elements are of `memType`; -1 when there is none or it is in already. When the file is to
 * name the pools of its memory, the entry gets the handle of the field's pool, else of the pool that holds `mem`. */
int igDirectory::addMemoryRef(igMemoryRefMetaField *containingMetaField, void *mem, igMetaField *memType, int alignmentIndex, const char *name, igDirEntry::ResolveMethod resolveMethod, bool doRefOnRead) {
    if (mem == 0) return -1;
    int index = 0;
    if (_count > 0) {
        index = binaryFind((igRefMetaField *)igDirEntry::k_ref, mem);
        if (index < _count && getRef(index) == mem) return -1;
    }
    if (memType == 0) memType = igCharMetaField::getMetaField();
    igSmartPointer<igMemoryDirEntry> record = igMemoryDirEntry::_instantiateRefFromPool(getMemoryPool());
    record->_index = index;
    insert(index, record);
    if (name) record->setName(name);
    record->_resolveMethod = resolveMethod;
    record->_refType = igDirEntry::kMemoryRef;
    record->setMemType(memType);
    int size = ((igMemoryRef)mem)->getSize();
    record->_memSize = size;
    record->_alignmentTypeIndex = alignmentIndex;
    record->setRef(mem);
    record->_refCounted = doRefOnRead;
    if (_useMemoryPoolAssignmentsState) {
        igMemoryPool *pool = 0;
        if (_forceWriteMemoryPoolInfoFromMetaState && containingMetaField && containingMetaField->getPool()) pool = igGetMemoryPool(containingMetaField->getPool());
        if (pool == 0) pool = igMemoryPool::getContainingMemoryPool(mem);
        if (pool) {
            int handle = igGetCurrentMemoryPoolContext()->getMemoryPoolHandle(pool);
            if (handle == kIGMemoryPoolHandleDefaultID || handle == kIGMemoryPoolHandleCurrentID) handle = -1;
            record->setMemoryPoolHandle(handle);
        }
    }
    return record->_index;
}

int igDirectory::addRawRef(void *raw, const char *name, igDirEntry::ResolveMethod resolveMethod) {
    if (raw == 0) {
        return -1;
    }
    int index = binaryFind((igRefMetaField *)igDirEntry::k_ref, raw);
    if (_count > 0 && index < _count && getRef(index) == raw) {
        return -1;
    }
    igSmartPointer<igDirEntry> entry = igDirEntry::_instantiateRefFromPool(getMemoryPool());
    entry->setName(name);
    entry->_resolveMethod = resolveMethod;
    entry->_refType = igDirEntry::kRawRef;
    entry->setRef(raw);
    entry->_index = index;
    insert(index, entry);
    return entry->_index;
}

void *igDirectory::findRefByEntryName(const char *name) const {
    igDirEntry *entry = search((igStringMetaField *)igNamedObject::k_name, name);
    if (entry == 0) {
        return 0;
    }
    return entry->getRef();
}

igObject *igDirectory::findObjectRefByEntryName(const char *name) const {
    igDirEntry *entry = search((igStringMetaField *)igNamedObject::k_name, name);
    if (entry == 0) return 0;
    if (entry->isOfType(igObjectDirEntry::getClassMeta()) != 0) return (igObject *)entry->getRef();
    return 0;
}

igDirEntry *igDirectory::findEntryByEntryName(const char *name) const {
    return search((igStringMetaField *)igNamedObject::k_name, name);
}

void igDirectory::makeAllConcrete() {
    if (_concreteState != 1) {
        unsigned count = _count;
        for (unsigned i = 0; i < count; i++) {
            igObjectDirEntry *entry = (igObjectDirEntry *)get(i);
            if (entry != 0 && entry->isOfType(igObjectDirEntry::getClassMeta()) != 0) {
                if (entry->_typeMeta != 0 && entry->_typeMeta->_abstractProxy != 0) {
                    ((igObject *)entry->getRef())->makeConcrete(entry->_typeMeta);
                }
            }
        }
        _concreteState = 1;
    }
}

void igDirectory::setDirectoryName(const char *newName) {
    _name = newName;
}

bool igDirectory::resolveExternal(igExternalDirEntry *externalEntry) {
    if (externalEntry->_entryName.p != 0) {
        igDirEntry *entry = findEntryByEntryName(externalEntry->_entryName.p);
        if (entry) {
            externalEntry->setRef(entry->getRef());
            return 1;
        }
    } else {
        int index = externalEntry->_entryIndex;
        int count = _count;
        if (index >= 0 && index < count) {
            igDirEntry *entry = get(index);
            externalEntry->setRef(entry->getRef());
            return 1;
        }
    }
    return 0;
}

unsigned int igDirectory::getInfoCount() const {
    return _infoList->_count;
}

int igDirectory::loadRef() {
    int count;

    if (_loadingSemaphore == 0) {
        count = _loadedRefCount + 1;
        _loadedRefCount = count;
        return count;
    }
    igResult waited = _loadingSemaphore->obtainResource(true);
    count = _loadedRefCount;
    if (waited == g_resultSuccess) {
        count++;
        _loadedRefCount = count;
        igResult signalled = _loadingSemaphore->releaseResource();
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
