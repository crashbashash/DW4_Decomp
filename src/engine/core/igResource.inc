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

/* What the loading thread does with each file of its queue: reads it and gives back the queue's own reference.
 * A bug of the original: when everybody else has unloaded the file meanwhile, it does neither, and the file stays in the
 * list without ever having been read.
 * The null that ends the queue answers with a failure, which ends the thread. */
static void asyncLoadThreadProc(int *result, igDirectory *file) {
    if (file == 0) {
        *result = g_resultFailure.v;
    } else {
        igResource *resource = file->_managingResource;
        if (file->_loadedRefCount > 1) {
            resource->doLoad((igIGBFile *)file);
            resource->unload(file->_name.p);
        }
        *result = g_resultSuccess.v;
    }
}

namespace Gap {
namespace Core {

int igResource::_asynchronousLoadingThreadStackSize = 1024 * 1024;

void igResource::enableAsynchronousLoading() {
    _loadQueue = igSmartPointer<igQueue>(igQueue::_instantiateRefFromPool(getMemoryPool()));
    _loadQueue->activate();
    _loadThread = _loadQueue->addServiceFunction((igQueue::igQueueFunction *)asyncLoadThreadProc, _asynchronousLoadingThreadStackSize);
    _loadThread->setPriority(igThread::kLast);
    _asyncLoadState = 1;
    igGetMemoryPool(kIGMemoryPoolHandleDefault)->setAutoLockAllocationState(true);
}

void igResource::disableAsynchronousLoading() {
    if (_asyncLoadState) {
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
    igIGBFile *loaded = (igIGBFile *)getDirectory(path).p;
    if (loaded != 0) {
        loaded->loadRef();
        return loaded;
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
    file->_validState = false;
    file->_loadPendingState = true;
    file->setName(path);
    file->setManagingResource(this);
    file->loadRef();
    appendDirectory(file);
    return doLoad(file);
}

igDirectory *igResource::load(const char *path) {
    igResult queued;
    igDirectory *loaded = getDirectory(path).p;
    if (loaded != 0) {
        loaded->loadRef();
        return loaded;
    }
    igSmartPointer<igIGBFile> file = igIGBFile::_instantiateRefFromPool(_temporaryMemoryPool.p);
    file->_sharingState = _IGBSharingState;
    file->_forceChunkSize = _IGBChunkSize;
    file->_useMemoryPoolAssignmentsState = _useMemoryPoolAssignmentsState;
    igMemoryPool *pool = _temporaryMemoryPool;
    if (pool != 0) {
        file->setTemporaryMemoryPool(pool);
    }
    pool = _dataMemoryPool;
    if (pool != 0) {
        file->setDataMemoryPool(pool);
    }
    pool = _objectMemoryPool;
    if (pool != 0) {
        file->setObjectMemoryPool(pool);
    }
    if (_asyncLoadState == 1) {
        file->_autoReadFilePostProcessState = _postProcessAsyncronousFilesState;
        file->createLoadingSemaphore();
    }
    file->_validState = false;
    file->_loadPendingState = true;
    file->setName(path);
    file->setManagingResource(this);
    file->loadRef();
    appendDirectory(file);
    if (!_asyncLoadState) {
        return doLoad(file);
    }
    file->loadRef();
    queued = _loadQueue->insert(file.p, true);
    return file;
}

/* Reads the file below the relative path, else below the absolute one, else by its name alone. */
igIGBFile *igResource::doLoad(igIGBFile *file) {
    char path[2048];
    if (file == 0) {
        return 0;
    }
    int read = 0;
    if (_relativeFilePath.p != 0 && strlen(_relativeFilePath.p) != 0) {
        sprintf(path, "%s/%s", _relativeFilePath.p, file->_name.p);
        read = file->readFile(path) > 0;
    }
    if (read == 0 && _absoluteFilePath.p != 0 && strlen(_absoluteFilePath.p) != 0) {
        sprintf(path, "%s/%s", _absoluteFilePath.p, file->_name.p);
        read = file->readFile(path) > 0;
    }
    if (read == 0) {
        file->readFile(file->_name.p);
    }
    return file;
}

bool igResource::isLoadFinished(igDirectory *directory) {
    return !directory->_loadPendingState;
}

/* matching construct: `entry` holds the directory beside `found`, and the call goes through get(), so that it is read twice
 * as in retail. */
void igResource::unload(const char *name) {
    igSmartPointer<igDirectory> found = getDirectory(name);
    igDirectory *entry = found.p;
    if (entry == 0) {
        return;
    }
    bool isImages = false;
    if (entry == _imageDirectory.p) {
        isImages = true;
    }
    if (entry->_managingResource == 0) {
        entry->_managingResource = this;
    }
    int remaining = found.get()->loadRelease();
    if (isImages && remaining <= 0) {
        _imageDirectory.clear();
    }
}

void igResource::unloadAll() {
    _directoryList->removeAll();
    _imageDirectory.clear();
}

void igResource::unloadAllIGBs() {
    for (int i = _directoryList->_count - 1; i >= 0; i--) {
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
    if (directory.get() == 0 || meta.get() == 0) {
        return 0;
    }
    int found = 0;
    for (unsigned int i = 0; i < directory->getInfoCount(); i++) {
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

/* Replaces every object of the class named `fromName` in the directory by a new instance of the
 * class named `toName`, copying the fields the two classes share by name and kind beyond igObject's;
 * a converted object that is an igInfo is also added to the directory's info list. */
static void convertObjectsOfType(igDirectory *directory, const char *fromName, const char *toName) {
    if (directory != 0) {
        igMetaObject *fromMeta = igMetaObject::findType(fromName);
        igMetaObject *toMeta = igMetaObject::findType(toName);
        if (fromMeta != 0) {
            int count = directory->_count;
            for (int i = 0; i < count; i++) {
                igObjectDirEntry *entry = igObjectDirEntry::dynamicCast(directory->get(i));
                if (entry != 0 && ((igObject *)entry->_ref)->isOfType(fromMeta) != 0) {
                    if (toMeta == 0) {
                        return;
                    }
                    igSmartPointer<igObject> source((igObject *)entry->_ref);
                    igSmartPointer<igObject> target(toMeta->createInstance());
                    target->release(); /* the creation's own reference */
                    int fieldCount = fromMeta->getMetaFieldCount();
                    for (int field = igObject::getClassMeta()->getMetaFieldCount(); field < fieldCount; field++) {
                        igMetaField *from = fromMeta->getIndexedMetaField(field);
                        igMetaField *to = toMeta->getMetaField(from->_fieldName);
                        if (to != 0) {
                            bool compatible = to->isOfType(from->getMeta()) != 0;
                            /* matching construct: `!compatible` folds into the branch (12 words) */
                            if (compatible ^ true) {
                                continue;
                            }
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
    if (directory != 0) {
        igMetaObject *nodeMeta = igMetaObject::findType("igNode");
        if (nodeMeta != 0) {
            igObject *root = directory->findObjectRefByEntryName("root");
            if (root != 0 && root->isOfType(nodeMeta) != 0) {
                igMetaObject *infoMeta = igMetaObject::findType("igSceneInfo");
                if (infoMeta != 0) {
                    igSmartPointer<igObject> info(infoMeta->createInstance());
                    info->release(); /* the creation's own reference */
                    igObjectRefMetaField *sceneGraphField = igObjectRefMetaField::dynamicCast(info->getMeta()->getMetaField("_sceneGraph"));
                    sceneGraphField->set(info.p, root);
                    igObjectRefMetaField *camerasField = igObjectRefMetaField::dynamicCast(info->getMeta()->getMetaField("_cameras"));
                    igObjectRefMetaField *sceneGraphListField = igObjectRefMetaField::dynamicCast(info->getMeta()->getMetaField("_sceneGraphList"));
                    igObjectList *sceneGraphList = igObjectList::dynamicCast(sceneGraphListField->get(info.p));
                    if (sceneGraphList != 0) {
                        sceneGraphList->appendUnique(root);
                    }
                    camerasField->set(info.p, 0);
                    directory->appendInfo((igInfo *)info.p);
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
    if (_autoCompatibility) {
        igDirectory *directory = getDirectory(name).p;
        if (directory != 0) {
            convertObjectsOfType(directory, "igSceneWrapper", "igSceneInfo");
            wrapRootInSceneInfo(directory);
            directory->_compatibleState = true;
        }
    }
}
}
}
