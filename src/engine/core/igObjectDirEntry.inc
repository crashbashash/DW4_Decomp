static inline const char *entryNameOf(const igObjectDirEntry *entry) {
    return entry->_name != 0 ? (const char *)entry->_name : (char *)emptyString;
}

static inline igObjectList *asObjectEntryList(igObject *object) {
    if (object != 0 && object->isOfType(igObjectList::getClassMeta()) != 0) {
        return (igObjectList *)object;
    }
    return 0;
}

namespace Gap {
namespace Core {

void igObjectDirEntry::releaseDefaults() {
    setRef(0);
    igObject::releaseDefaults();
}

igDirEntry *igObjectDirEntry::share(igIGBFile *file) {
    igSmartPointer<igObjectList> lists(file->_entryPool);
    if (lists.p == 0) {
        return this;
    }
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
    igObjectDirEntry *entry;
    int count = entries->_count;
    _index = -1;
    igObjectList *list = entries.p;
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

void igObjectDirEntry::refEntry(void *ref) {
    igObject::ref((igObject *)ref);
}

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

/* The entry counts the object it holds, though the field is reflected as a raw reference. */
void igObjectDirEntry::setRef(void *ref) {
    igObject::ref((igObject *)ref);
    igObject *previousObject = (igObject *)_ref;
    igObject::release(previousObject);
    _ref = ref;
}

/* Write the referenced object's persistent fields at the file's object cursor and move past them. */
void igObjectDirEntry::writeWrite(igIGBFile *igb) {
    char *cursor = (char *)igb->getObjectBufferPlace();
    igb->setObjectBufferPlace(cursor + ((igObject *)_ref)->writeToMemory(cursor, igb, igb->_metaObjectListInFile, igb->_endianSwap));
}

/* A class can have its objects written as another class's: _writeProxy, when set, returns that class. The entry then
 * carries its type instead of the object's. */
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
    igObject *object = (igObject *)_ref;
    igMetaObject *objectMeta = object->getMeta();
    igMetaObject *meta = objectMeta;
    igGetMetaObjectFunction *writeProxy = objectMeta->_writeProxy;
    if (writeProxy != 0) {
        meta = writeProxy();
    }
    _typeMetaIndex = igMetaObject::appendUniqueMetaObjectToListWithParents(file->_metaObjectListInFile.p, meta);
    int bufferSize = file->_objectBufferSize;
    file->_objectBufferSize = bufferSize + object->getIoSize();
    file->_objectCount = file->_objectCount + 1;
}

void igObjectDirEntry::readFinishConstruction(bool doMakeConcrete) {
    igObject *object = (igObject *)_ref;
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

/* Reads the object's fields at the file's object cursor and moves past them, for files of version 3. */
void igObjectDirEntry::readReadVersion3(igIGBFile *igb) {
    igObject *object = (igObject *)_ref;
    int read = object->readFromMemoryVersion3((void *)igb->getObjectBufferPlace(), igb, igb->_metaObjectListInFile, igb->_endianSwap);
    char *cursor = (char *)igb->getObjectBufferPlace();
    igb->setObjectBufferPlace(cursor + read);
}

/* The same for the present format. */
void igObjectDirEntry::readRead(igIGBFile *igb) {
    igObject *object = (igObject *)_ref;
    int read = object->readFromMemory((void *)igb->getObjectBufferPlace(), igb, igb->_metaObjectListInFile, igb->_endianSwap);
    char *cursor = (char *)igb->getObjectBufferPlace();
    igb->setObjectBufferPlace(cursor + read);
}

void igObjectDirEntry::readSetup(igIGBFile *igb) {
    igMemoryPool *pool;
    int index = _typeMetaIndex;
    if (index == -1) {
        _typeMeta = igMetaObject::findType(_typeMetaName.p);
    } else {
        _typeMeta = igb->_metaObjectListInFile->get(index);
    }
    if (_typeMeta != 0) {
        int poolHandle = _memoryPoolHandle;
        if (poolHandle == -1 || poolHandle == kIGMemoryPoolHandleDefaultID || poolHandle == kIGMemoryPoolHandleCurrentID) {
            pool = igb->_objectMemoryPool;
        } else {
            pool = igGetMemoryPool(poolHandle);
            if (pool == 0) {
                pool = igb->_objectMemoryPool;
            }
        }
        igObject *object = _typeMeta->createPersistentInstance(pool);
        if (object == 0) {
            igb->_hasCriticalFailure = true;
            igb->setRef(_index, 0);
            return;
        }
        igb->setRef(_index, object);
        object->release();
    } else {
        igb->setRef(_index, 0);
    }
}

void igObjectDirEntry::refRef(void *refParam) {
    igObject::ref((igObject *)refParam);
}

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
