static inline const char *entryNameOf(const igObjectDirEntry *entry) {
    return entry->_name != 0 ? (const char *)entry->_name : ((char *)emptyString);
}

static inline igObjectList *asObjectEntryList(igObject *object) {
    if (object != 0 && object->isOfType(igObjectList::getClassMeta()) != 0) return (igObjectList *)object;
    return 0;
}

namespace Gap {
namespace Core {

/* Drop the entry's object reference: the _ref setter retains the new value and releases the old one,
 * so calling it with 0 releases the held object; the igObject default then runs. */
void igObjectDirEntry::releaseDefaults() {
    setRef(0);
    igObject::releaseDefaults();
}

igDirEntry *igObjectDirEntry::share(igIGBFile *file) {
    igSmartPointer<igObjectList> lists(file->_entryPool);
    if (lists.p == 0) return this;
    int index = getMeta()->_index;
    if (lists->_count <= index) {
        lists->setCount(index + 1);
        lists->set(index, 0);
    }
    igSmartPointer<igObjectList> entries(asObjectEntryList(lists->get(index)));
    if (entries.p == 0) {
        entries = igObjectList::_instantiateRefFromPool(file->_temporaryMemoryPool);
        lists->set(index, entries);
    }
    int i;
    igObjectList *list;
    igObjectDirEntry *entry;
    int count;
    count = entries->_count;
    _index = -1;
    list = entries.p;
    for (i = 0; i < count; i++) {
        entry = (igObjectDirEntry *)list->get(i);
        if (entry->_typeMeta == _typeMeta && entryNameOf(entry) == entryNameOf(this) &&
            entry->_memoryPoolHandle == _memoryPoolHandle) {
            return (igDirEntry *)list->get(i);
        }
    }
    list->append(this);
    return this;
}

/* Takes one more reference on `ref` (null-safe). */
void igObjectDirEntry::refEntry(void *ref) {
    igObject::ref((igObject *)ref);
}

/* Releases one reference to `ref`, destroying it when its count reaches zero. */
void igObjectDirEntry::releaseEntry(void *ref) {
    igObject::release((igObject *)ref);
}

void igObjectDirEntry::setTypeMeta(igMetaObject *meta) {
    _typeMeta = meta;
    if (meta) {
        _typeMetaName = meta->getName();
    } else {
        _typeMetaName = "NoMeta";
    }
}

/* _ref is reflected as a raw ref, but an object entry counts the object it holds: retain the new one,
 * release the old one, then store the new one. */
void igObjectDirEntry::setRef(void *ref) {
    igObject *previousObject;
    igObject::ref((igObject *)ref);
    previousObject = (igObject *)_ref;
    igObject::release(previousObject);
    _ref = ref;
}

/* Write the referenced object's persistent fields at the file's object cursor and move past them. */
void igObjectDirEntry::writeWrite(igIGBFile *igb) {
    char *cursor = (char *)igb->getObjectBufferPlace();
    igb->setObjectBufferPlace(cursor + ((igObject *)_ref)->writeToMemory(cursor, igb, igb->_metaObjectListInFile, igb->_endianSwap));
}

void igObjectDirEntry::writeMakeProxy(igIGBFile *igb) {
    igObject *object = (igObject *)_ref;
    if (object != 0) {
        igGetMetaObjectFunction *writeProxy = object->getMeta()->_writeProxy;
        if (writeProxy != 0) {
            setTypeMeta(writeProxy());
        }
    }
}

void igObjectDirEntry::writeComputeBufferSize(igIGBFile *file) {
    int bufferSize;
    igGetMetaObjectFunction *writeProxy;
    igObject *object;
    igMetaObject *meta;

    object = (igObject *)_ref;
    igMetaObject *objectMeta = object->getMeta();
    meta = objectMeta;
    writeProxy = objectMeta->_writeProxy;
    if (writeProxy != 0) {
        meta = writeProxy();
    }
    _typeMetaIndex = igMetaObject::appendUniqueMetaObjectToListWithParents(file->_metaObjectListInFile.p, meta);
    bufferSize = file->_objectBufferSize;
    file->_objectBufferSize = bufferSize + object->getIoSize();
    file->_objectCount = file->_objectCount + 1;
}

void igObjectDirEntry::readFinishConstruction(bool doMakeConcrete) {
    igObject *object;

    object = (igObject *)_ref;
    if (object != 0) {
        if (doMakeConcrete) {
            igIGBFile::finishConstructDerivedFromFile(object, _typeMeta);
            return;
        }
        igIGBFile::finishConstructDerivedFromFile(object, 0);
    }
}

void igObjectDirEntry::readPostRead(igIGBFile *igb)
{
    ((igObject *)_ref)->postFileRead();
}

/* Read the referenced object's fields from the file's object cursor and move past them. */
void igObjectDirEntry::readReadVersion3(igIGBFile *igb) {
    igObject *object = (igObject *)_ref;
    int read = object->readFromMemoryVersion3((void *)igb->getObjectBufferPlace(), igb, igb->_metaObjectListInFile, igb->_endianSwap);
    char *cursor = (char *)igb->getObjectBufferPlace();
    igb->setObjectBufferPlace(cursor + read);
}

/* Resolve the referenced object's references to other entries the same way, from the object cursor. */
void igObjectDirEntry::readRead(igIGBFile *igb) {
    igObject *object = (igObject *)_ref;
    int read = object->readFromMemory((void *)igb->getObjectBufferPlace(), igb, igb->_metaObjectListInFile, igb->_endianSwap);
    char *cursor = (char *)igb->getObjectBufferPlace();
    igb->setObjectBufferPlace(cursor + read);
}

void igObjectDirEntry::readSetup(igIGBFile *igb) {
    int index;
    igObject *obj;
    igMemoryPool *pool;
    int sel;
    index = _typeMetaIndex;
    if (index == -1) {
        _typeMeta = igMetaObject::findType(_typeMetaName.p);
    } else {
        _typeMeta = igb->_metaObjectListInFile->get(index);
    }
    if (_typeMeta != 0) {
        sel = _memoryPoolHandle;
        if (sel == -1 || sel == 1 || sel == 2) {
            pool = igb->_objectMemoryPool;
        } else {
            pool = igGetMemoryPool(sel);
            if (pool == 0) {
                pool = igb->_objectMemoryPool;
            }
        }
        obj = _typeMeta->createPersistentInstance(pool);
        if (obj == 0) {
            igb->_hasCriticalFailure = 1;
            igb->setRef(_index, 0);
            return;
        }
        igb->setRef(_index, obj);
        obj->release();
    } else {
        igb->setRef(_index, 0);
    }
}

/* Takes one more reference on `refParam` (null-safe). */
void igObjectDirEntry::refRef(void *refParam) {
    igObject::ref((igObject *)refParam);
}

/* Releases one reference to `refParam`, destroying it when its count reaches zero. */
void igObjectDirEntry::releaseRef(void *refParam) {
    igObject::release((igObject *)refParam);
}

void igObjectDirEntry::setMemoryPoolHandle(int handle) {
    _memoryPoolHandle = handle;
}

int igObjectDirEntry::getMemoryPoolHandle() {
    return _memoryPoolHandle;
}
}
}
