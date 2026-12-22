namespace Gap {
namespace Core {

igSmartPointer<igDirectory> igResource::getDirectory(const char *name) {
    if (strcmp(name, "igImageDirectory") == 0) {
        return igSmartPointer<igDirectory>(getImageDirectory());
    }
    return igSmartPointer<igDirectory>(_directoryList->search((igStringMetaField *)igDirectory::k_name, name));
}

void igResource::appendDirectory(igDirectory *directory)
{
    _directoryList->append(directory);
}

void igResource::addAlignmentPair(const char *name, int value) {
    if (_alignmentStrings.p == 0) {
        _alignmentStrings = igSmartPointer<igStringObjList>(igStringObjList::_instantiateRefFromPool(getMemoryPool()));
        _alignmentValues = igSmartPointer<igIntList>(igIntList::_instantiateRefFromPool(getMemoryPool()));
    }
    igSmartPointer<igStringObj> entry = igStringObj::_instantiateRefFromPool(getMemoryPool());
    entry->set(name);
    _alignmentStrings->append(entry);
    _alignmentValues->append(value);
}

igDirectory *igResource::getImageDirectory() {
    if (_imageDirectory.p == 0) {
        _imageDirectory = igSmartPointer<igDirectory>(igDirectory::_instantiateRefFromPool(getMemoryPool()));
        _imageDirectory->setName("igImageDirectory");
        _imageDirectory->setManagingResource(this);
        appendDirectory(_imageDirectory);
    }
    fflush(_impure_ptr->_stdout);
    return _imageDirectory;
}
}
}

static void asyncLoadThreadProc(int *result, igDirectory *file) {
    igResource *resource;

    if (file == 0) {
        *result = g_resultFailure.v;
    } else {
        resource = file->_managingResource;
        if (file->_loadedRefCount > 1) {
            resource->doLoad((igIGBFile *)file);
            resource->unload(file->_name.p);
        }
        *result = g_resultSuccess.v;
    }
}

namespace Gap {
namespace Core {

int igResource::_asynchronousLoadingThreadStackSize = 0x100000;

void igResource::enableAsynchronousLoading() {
    _loadQueue = igSmartPointer<igQueue>(igQueue::_instantiateRefFromPool(getMemoryPool()));
    _loadQueue->activate();
    _loadThread = _loadQueue->addServiceFunction((igQueue::igQueueFunction *)asyncLoadThreadProc, _asynchronousLoadingThreadStackSize);
    _loadThread->setPriority(igThread::kLast);
    _asyncLoadState = 1;
    igGetMemoryPool(kIGMemoryPoolHandleDefault)->setAutoLockAllocationState(1);
}

void igResource::disableAsynchronousLoading() {
    if (_asyncLoadState != 0) {
        _asyncLoadState = 0;
        igResult inserted = _loadQueue->insert(0, true);
        igThread *thread = _loadThread.p;
        igThread *current = igThreadManager::getThreadManager()->getCallingThread();
        igResult joined = current->join(thread);
        _loadQueue->removeAllServiceFunctions();
        _loadQueue.clear();
        _loadThread.clear();
    }
}

void igResource::releaseDefaults() {
    if (_asyncLoadState == 1) {
        disableAsynchronousLoading();
    }
    _alignmentStrings.clear();
    _alignmentValues.clear();
    igObject::releaseDefaults();
}
}
}

/* The pool the resource assigns to its files: the configured one, else the resource's own allocator. */
#define RESOURCE_POOL(pool) ((pool).p != 0 ? (pool).p : getMemoryPool())

namespace Gap {
namespace Core {

/* Returns the directory named `path`, else creates its IGB file (configured like the resource's
 * files, in the resource's pools) and reads it synchronously through the search paths. */
igDirectory *igResource::loadSynchronous(char const *path) {
    igIGBFile *o;
    o = (igIGBFile *)getDirectory(path).p;
    if (o != 0) {
        o->loadRef();
        return o;
    }
    igSmartPointer<igIGBFile> file = igIGBFile::_instantiateRefFromPool(RESOURCE_POOL(_temporaryMemoryPool));
    file->_sharingState = _IGBSharingState;
    file->_forceChunkSize = _IGBChunkSize;
    file->_useMemoryPoolAssignmentsState = _useMemoryPoolAssignmentsState;
    file->setTemporaryMemoryPool(RESOURCE_POOL(_temporaryMemoryPool));
    file->setDataMemoryPool(RESOURCE_POOL(_dataMemoryPool));
    file->setObjectMemoryPool(RESOURCE_POOL(_objectMemoryPool));
    if (_asyncLoadState == 1) {
        file->_autoReadFilePostProcessState = _postProcessAsyncronousFilesState;
    }
    file->_validState = 0;
    file->_loadPendingState = 1;
    file->setName(path);
    file->setManagingResource(this);
    file->loadRef();
    appendDirectory(file);
    return doLoad(file);
}

igDirectory *igResource::load(const char *path) {
    igResult queued;
    igDirectory *r;
    igMemoryPool *pool;
    r = getDirectory(path).p;
    if (r != 0) {
        r->loadRef();
        return r;
    }
    igSmartPointer<igIGBFile> file = igIGBFile::_instantiateRefFromPool(_temporaryMemoryPool.p);
    file->_sharingState = _IGBSharingState;
    file->_forceChunkSize = _IGBChunkSize;
    file->_useMemoryPoolAssignmentsState = _useMemoryPoolAssignmentsState;
    pool = _temporaryMemoryPool;
    if (pool != 0) file->setTemporaryMemoryPool(pool);
    pool = _dataMemoryPool;
    if (pool != 0) file->setDataMemoryPool(pool);
    pool = _objectMemoryPool;
    if (pool != 0) file->setObjectMemoryPool(pool);
    if (_asyncLoadState == 1) {
        file->_autoReadFilePostProcessState = _postProcessAsyncronousFilesState;
        file->createLoadingSemaphore();
    }
    file->_validState = 0;
    file->_loadPendingState = 1;
    file->setName(path);
    file->setManagingResource(this);
    file->loadRef();
    appendDirectory(file);
    if (_asyncLoadState == 0) {
        return doLoad(file);
    }
    file->loadRef();
    queued = _loadQueue->insert(file.p, true);
    return file;
}

igIGBFile *igResource::doLoad(igIGBFile *file) {
    char buf[2048];
    int r;
    if (file == 0) return 0;
    r = 0;
    if (_relativeFilePath.p != 0 && strlen(_relativeFilePath.p) != 0) {
        sprintf(buf, "%s/%s", _relativeFilePath.p, file->_name.p);
        r = file->readFile(buf) > 0;
    }
    if (r == 0) {
        if (_absoluteFilePath.p != 0 && strlen(_absoluteFilePath.p) != 0) {
            sprintf(buf, "%s/%s", _absoluteFilePath.p, file->_name.p);
            r = file->readFile(buf) > 0;
        }
    }
    if (r == 0) {
        file->readFile(file->_name.p);
    }
    return file;
}

bool igResource::isLoadFinished(igDirectory *directory) {
    return !directory->_loadPendingState;
}

/* The directory is read from `found` twice. The second read, the call's argument, goes through the
 * smart pointer's accessor: calling a member takes `found`'s address, so the release in its
 * destructor binds the object to a temporary once instead of reading `found` again after the count
 * is stored, and the read is repeated behind the store through `entry`. The first read is the
 * member itself, an unmarked read the early return's release shares; the shared class's accessors
 * are `const`, and a read through one is not shared with the destructor's (the original accessor
 * left an unmarked read, as a non-const one does). */
void igResource::unload(const char *name) {
    igSmartPointer<igDirectory> found = getDirectory(name);
    igDirectory *entry = found.p;
    if (entry == 0) {
        return;
    }
    bool current = false;
    if (entry == _imageDirectory.p) {
        current = true;
    }
    if (entry->_managingResource == 0) {
        entry->_managingResource = this;
    }
    int remaining = found.get()->loadRelease();
    if (current && remaining <= 0) {
        _imageDirectory.clear();
    }
}

void igResource::unloadAll() {
    _directoryList->removeAll();
    _imageDirectory.clear();
}

void igResource::unloadAllIGBs() {
    int i;
    for (i = _directoryList->_count - 1; i >= 0; i--) {
        if (_directoryList->get(i)->isOfType(igIGBFile::getClassMeta()) != 0) {
            _directoryList->remove(i);
        }
    }
}

igResource *igResource::getGlobalResource() {
    return ArkCore->getResource();
}

/* Returns the `wanted`th info object (counting from 0) of the kind named `metaName` in the resource's
 * directory `name`, or 0. */
igInfo *igResource::getInfoByType(const char *name, const char *metaName, int wanted) {
    igSmartPointer<igDirectory> directory = getDirectory(name);
    igSmartPointer<igMetaObject> meta(igMetaObject::findType(metaName));
    int found;
    unsigned int i;
    if (directory.get() == 0 || meta.get() == 0) {
        return 0;
    }
    found = 0;
    for (i = 0; i < directory->getInfoCount(); i++) {
        if (directory->getInfo(i)->isOfType(meta.get()) != 0) {
            if (found++ == wanted) {
                return directory->getInfo(i);
            }
        }
    }
    return 0;
}
}
}

static inline igObjectRefMetaField *AsObjectRefMetaField(igMetaField *p) {
    if (p != 0 && p->isOfType(igObjectRefMetaField::getClassMeta()) != 0) { return (igObjectRefMetaField *)p; }
    return 0;
}

static inline igObjectList *AsObjectList(igObject *p) {
    if (p != 0 && p->isOfType(igObjectList::getClassMeta()) != 0) { return (igObjectList *)p; }
    return 0;
}

static inline igObjectDirEntry *AsObjectDirEntry(igDirEntry *p) {
    if (p != 0 && p->isOfType(igObjectDirEntry::getClassMeta()) != 0) { return (igObjectDirEntry *)p; }
    return 0;
}

/* Replaces every object of the class named `fromName` in the directory by a new instance of the
 * class named `toName`, copying the fields the two classes share by name and kind beyond igObject's;
 * a converted object that is an igInfo is also added to the directory's info list. */
static void convertObjectsOfType(igDirectory *directory, const char *fromName, const char *toName) {
    igMetaObject *fromMeta;
    igMetaObject *toMeta;
    int count;
    int i;
    int fieldCount;
    int field;
    igObjectDirEntry *entry;
    if (directory != 0) {
        fromMeta = igMetaObject::findType(fromName);
        toMeta = igMetaObject::findType(toName);
        if (fromMeta != 0) {
            count = directory->_count;
            for (i = 0; i < count; i++) {
                entry = AsObjectDirEntry(directory->get(i));
                if (entry != 0 && ((igObject *)entry->_ref)->isOfType(fromMeta) != 0) {
                    if (toMeta == 0) return;
                    igSmartPointer<igObject> source((igObject *)entry->_ref);
                    igSmartPointer<igObject> target(toMeta->createInstance());
                    {
                        /* drop the reference the creation returned */
                        igObject *created = target.p;
                        created->release();
                    }
                    fieldCount = fromMeta->getMetaFieldCount();
                    for (field = igObject::getClassMeta()->getMetaFieldCount(); field < fieldCount; field++) {
                        igMetaField *from = fromMeta->getIndexedMetaField(field);
                        igMetaField *to = toMeta->getMetaField(from->_fieldName);
                        if (to != 0) {
                            bool compatible = to->isOfType(from->getMeta()) != 0;
                            /* matching construct: the negation is materialised (sltu; xori; bnez); `!compatible`
                             * folds into the branch, and only the explicit xor keeps it (understanding-shapes.md,
                             * "A negated flag ... normalises first") */
                            if (compatible ^ true) continue;
                            from->copyShallow((igObject *)((char *)target.p + to->_offset - from->_offset), source.p);
                        }
                    }
                    directory->replaceObjectInstance(source, target);
                    if (target->isOfType(igInfo::getClassMeta()) != 0) {
                        directory->appendInfo((igInfo *)target.p);
                    }
                }
            }
        }
    }
}

static void wrapRootInSceneInfo(igDirectory *directory) {
    igMetaObject *nodeMeta, *infoMeta;
    igObject *root;
    igObject *info;
    if (directory != 0) {
        nodeMeta = igMetaObject::findType("igNode");
        if (nodeMeta != 0) {
            root = directory->findObjectRefByEntryName("root");
            if (root != 0 && root->isOfType(nodeMeta) != 0) {
                infoMeta = igMetaObject::findType("igSceneInfo");
                if (infoMeta != 0) {
                    igObject *t;
                    igObjectRefMetaField *sceneGraphField, *camerasField, *sceneGraphListField;
                    igObjectList *sceneGraphList;
                    info = infoMeta->createInstance();
                    t = *(igObject **)&info;
                    if (t) t->ref();
                    {
                        igObject *u = info;
                        u->release();
                    }
                    sceneGraphField = AsObjectRefMetaField(info->getMeta()->getMetaField("_sceneGraph"));
                    sceneGraphField->set(info, root);
                    camerasField = AsObjectRefMetaField(info->getMeta()->getMetaField("_cameras"));
                    sceneGraphListField = AsObjectRefMetaField(info->getMeta()->getMetaField("_sceneGraphList"));
                    sceneGraphList = AsObjectList(sceneGraphListField->get(info));
                    if (sceneGraphList != 0) sceneGraphList->appendUnique(root);
                    camerasField->set(info, 0);
                    directory->appendInfo((igInfo *)info);
                    {
                        igObject *u = info;
                        igObject::release(u);
                    }
                }
            }
        }
    }
}

namespace Gap {
namespace Core {

/* With _autoCompatibility, brings directory `name` up to date: converts its igSceneWrapper objects
 * to igSceneInfo, wraps a bare root in one and marks the directory compatible. */
void igResource::makeCompatible(char const *name) {
    igDirectory *directory;
    if (_autoCompatibility != 0) {
        directory = getDirectory(name).p;
        if (directory != 0) {
            convertObjectsOfType(directory, "igSceneWrapper", "igSceneInfo");
            wrapRootInSceneInfo(directory);
            directory->_compatibleState = 1;
        }
    }
}
}
}
