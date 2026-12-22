igMemoryPoolContext *Gap::Core::igAlchemyMemoryPoolContext;
__internalObjectList *g_metaFieldList;

void Gap::Core::igArkCore::initBootstrap()
{
    void *m;
    __internalObjectList *l;
    unsigned int n;
    _initStarted = 1;
    Gap::Core::igSystemMemoryStartup();
    _vTableOffset = 0;
    if (igAlchemyMemoryPoolContext == 0) {
        igAlchemyMemoryPoolContext = new igMemoryPoolContext;
    }
    igAlchemyMemoryPoolContext->bootstrapMemoryPoolInitialization();
    _metaObjectList = __internalObjectList::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleBootstrap));
    l = _metaObjectList;
    if (l->_data == 0) n = 0; else n = ((Gap::igMemoryRef)l->_data)->getSize() >> 2;
    if ((int)n < 0x401) l->setCapacity(0x400);
    _metaEnums = __internalObjectList::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleBootstrap));
    _classDestructorFunctions = new __internalFunctionList;
    _classRegistrationFunctions = new __internalFunctionList;
    igMetaObject::arkRegister();
    _isBootstrapped = 1;
    _numBSMetaObjects = _metaObjectList->_count;
    _numBSMetaFields = g_metaFieldList->_count;
    igMetaEnum::arkRegister();
    igMallocMemoryPool::arkRegister();
    igArenaMemoryPool::arkRegister();
    igAliasMemoryPool::arkRegister();
    igPageMemoryPool::arkRegister();
    igMemoryDictionary::arkRegister();
    igCharList::arkRegister();
    igCharListNoClean::arkRegister();
    igIntList::arkRegister();
    igIntListNoClean::arkRegister();
    igUnsignedIntList::arkRegister();
    igUnsignedIntListNoClean::arkRegister();
    igStringTable::arkRegister();
    igSymbolTable::arkRegister();
    igCallStackTable::arkRegister();
    igCallStackTracer::arkRegister();
    igPsx2CallStackTracer::arkRegister();
    igLocationTable::arkRegister();
    igEventTracker::arkRegister();
    igFloatMetaField::arkRegister();
    igLongMetaField::arkRegister();
    igUnsignedCharMetaField::arkRegister();
    igRefMetaField::setMetaField(igRawRefMetaField::getMetaField());
    igAlchemyMemoryPoolContext->bootstrapPostInitialization();
}

const char *Gap::Core::igArkCore::getAlchemyPath()
{
    return _alchemyPath;
}

const char *Gap::Core::igArkCore::getApplicationPath()
{
    return _applicationPath;
}

void Gap::Core::igArkCore::setupPaths()
{
    igStringRef env;
    env = getenv("IG_ROOT");
    _alchemyPath = env;
    _applicationPath = (char *)".";
    _applicationPath = (char *)"..";
}

bool g_useOwnerAllocator;

/* The current allocator when objects follow their owner's, otherwise the system pool. */
static inline igMemoryPool *ownerOrSystemPool() {
    igMemoryPool *current = Memory_GetCurrentAllocator();
    return g_useOwnerAllocator != 0 ? current : igGetMemoryPool(kIGMemoryPoolHandleSystem);
}

/* Give the file an empty prefix. */
static inline void clearPrefix(const igSmartPointer<igObject> &holder) {
    char *interned;
    /* matching construct: register-allocator tracer — the file pointer, numbered after the token, takes s1; assigning
     * `_prefix = (const char *)0` computes the member's address into s2 first */
    igPsx2File *file = (igPsx2File *)holder.p;
    interned = (char *)Gap::Core::igInternalStringPool::getDefault()->setString((char *)0);
    releaseString(file->_prefix.p);
    file->_prefix.p = interned;
}

static inline void setRegistryFile(igRegistry *registry, const igSmartPointer<igObject> &value) {
    igObject *file = value.p;
    if (file != 0) file->ref();
    igObject::release(registry->_registryFile);
    registry->_registryFile.p = (igFile *)file;
}

char *g_alchemyVersionString = "Intrinsic Alchemy  v3.2 -0810 (Static/Release) \nBuilt by terada on Tue Aug 10 11:05:06 JST 2004";
bool g_loadAlchemyIni = 1;
igResource *Gap::Core::igIGBResource;
const char *Gap::Core::igArkCore::_alchemyIniContents;
igTimer *g_globalTimer;
char *g_alchemyIniPath;
int g_igPsx2_atfilePrefix;

/* Set the object system up after its classes are registered: read alchemy.ini (from a file, or from the
 * text the game embeds), open the media, create the driver database, the plugin helper and the resource
 * manager with its "system" directory, read the core settings, and cache the vtables the ini lists. */
void Gap::Core::igArkCore::init()
{
    setupPaths();
    _registry = igRegistry::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleBootstrap));
    if (g_loadAlchemyIni && Gap::igAutoLoadRegistry()) {
        if (g_alchemyIniPath != 0) {
            igSmartPointer<igObject> file(igPsx2File::_instantiateRefFromPool(ownerOrSystemPool()));
            clearPrefix(file);
            setRegistryFile(_registry, file);
            _registry->load(g_alchemyIniPath, (char *)"");
        } else {
            if (_alchemyIniContents != 0) {
                igSmartPointer<igObject> file(igMemoryFile::_instantiateRefFromPool(ownerOrSystemPool()));
                igMemoryFile::setMemoryFile((char const *)("alchemy.ini"), (void const *)_alchemyIniContents, strlen(_alchemyIniContents));
                setRegistryFile(_registry, file);
            }
            _registry->load((char *)"", (char *)"");
        }
    }
    bool useFileIO = true;
    _registry->getValue(2,"useFileIO", useFileIO, true, false);
    if (useFileIO) {
        igSmartPointer<igPsx2Media> media = igPsx2Media::_instantiateRefFromPool(ownerOrSystemPool());
        if (media->_initialized == 1) {
            igMedia::registerMedia(media);
            igMedia::setDefaultMedia(media);
            igMediaFile::arkRegister();
            igFile::getClassMeta()->_abstractProxy = igMediaFile::getClassMeta;
        }
    } else {
        igPsx2_LoadIopModule((char *)"libsd.irx", 1, 0, 0);
    }
    if (g_igPsx2_atfilePrefix != 0) {
        igPsx2_SetupOutputFiles();
    }
    _driverDatabase = igDriverDatabase::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleBootstrap));
    _driverDatabase->detectAllProperties(0);
    igIGBFile::arkRegister();
    _pluginHelper = igPluginHelper::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleBootstrap));
    _pluginHelper->loadDefaultRepositories();
    _pluginHelper->appendRepository("Alchemy", "plugins", igPluginRepository::ALCHEMY_BASE);
    _numTrackedObjects = _metaObjectList->_count;
    _numTrackedFields = g_metaFieldList->_count;
    Gap::Core::igReportHandler::checkIniFile();
    _resource = igResource::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleBootstrap));
    igIGBResource = _resource;
    igSmartPointer<igDirectory> directory = igDirectory::_instantiateRefFromPool(ownerOrSystemPool());
    directory->setName("system");
    _resource->appendDirectory(directory.p);
    directory->loadRef();
    igSmartPointer<igObject> metaFieldInfo(igMetaFieldInfo::_instantiateRefFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData)));
    ((igNamedObject *)metaFieldInfo.p)->setName("metafield info");
    directory->appendInfo((igInfo *)metaFieldInfo.p);
    _registry->getValue(2,"failOnDllVersionMismatch", _failOnDllVersionMismatch, 1, 0);
    _registry->getValue(2,"warnOnDllDateMismatch", _warnOnDllDateMismatch, 1, 0);
    _registry->getValue(2,"resourceTempMemoryPoolSize", *(int *)(&_resourceTempMemoryPoolSize), 0, 0);
    if (igAlchemyMemoryPoolContext != 0) {
        igAlchemyMemoryPoolContext->globalMemoryPoolInitialize();
    }
    if (_resourceTempMemoryPoolSize != 0) {
        _resourceTempMemoryPool = igStackMemoryPool::_instantiateFromPool(0);
        int memory = (int)Gap::Core::igMemory::igMalloc(_resourceTempMemoryPoolSize);
        memset((void *)memory, 0, _resourceTempMemoryPoolSize);
        _resourceTempMemoryPool->setRawMemoryForPool((void *)memory, _resourceTempMemoryPoolSize, 1);
        _resourceTempMemoryPool->setPoolSize(_resourceTempMemoryPool->getMaxSize());
        if (_useGlobalEventTracker && _saveEventTrackerOnExit) {
            igEventTracker *tracker = igEventTracker::_instantiateFromPool(igMemoryPool::getNonTrackedMemoryPool());
            tracker->setCapacity(0x4000);
            tracker->activate();
            _resourceTempMemoryPool->setEventTracker(tracker);
        }
        _resourceTempMemoryPool->activate();
        _resource->setTemporaryMemoryPool(_resourceTempMemoryPool);
    }
    _registry->getValue(2,"stringPoolStatisticsLevel", *(&_stringPoolStatisticsLevel), 0, 0);
    igFile::setSearchPathFromRegistry();
    g_globalTimer = igTimer::_instantiateFromPool(_systemMemoryPool);
    g_globalTimer->start();
    IG_PRINTF(("\n%s\n\n", g_alchemyVersionString));
    if (_moveVTablesToScratchPad != 0) {
        int section = _registry->findSection("CLASSES_TO_VTABLE_CACHE", 1);
        if (section != -1) {
            int count = _registry->getRawValueCount();
            int i;
            _classNamesToVTableCache = igStringTable::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleBootstrap));
            _classNamesToVTableCache->setCapacity(512);
            _classNamesToVTableCache->setHashCapacity(16);
            _classNamesToVTableCache->activate();
            for (i = 0; i < count; i++) {
                igRegistryValue *entry = _registry->getRawValue(i);
                if (entry != 0 && entry->_section == section) {
                    igStringObj *value = entry->_value;
                    if (value == 0 || value->getBuffer() == 0 || *value->getBuffer() != '0') {
                        const char *className = entry->_valueName->getBuffer();
                        _classNamesToVTableCache->append(className);
                        if (_scratchMemoryPool != 0) {
                            igMetaObject *meta = getObjectMeta(className);
                            if (meta != 0) {
                                meta->moveVTable(_scratchMemoryPool);
                            }
                        }
                    }
                }
            }
        }
    }
    Gap::Core::igStringPoolAlgorithm::enableLock(true);
}

void Gap::Core::igArkCore::preExit()
{
    igEventTracker *tracker;

    _preExitStarted = 1;
    tracker = _eventTracker;
    if (tracker != 0) {
        tracker->preExitSetup();
        _eventTracker->setEventTag("exitPre");
    }
}

/* Release one reference the object system holds, without testing for none. */
static inline void releaseObject(igObject *object) {
    object->release();
}

namespace Gap {
namespace Core {

igInternalMemoryPoolList *igMemoryPool::_MemoryPools;
igInternalMemoryPoolList *igMemoryPool::_RawMemoryPools;
}
}

/* Undo init: stop the resource manager, run the exit callbacks, drop the classes
 * registered since the set-up, and release the configuration registry, the resource manager and the
 * other managers the set-up created. */
void Gap::Core::igArkCore::exit()
{
    igResource *resource;
    igMemoryPool *pool;
    igEventTracker *tracker;
    int count;
    int i;
    _resource->unloadAllIGBs();
    if (_resource->_asyncLoadState) {
        _resource->disableAsynchronousLoading();
    }
    resource = _resource;
    resource->_temporaryMemoryPool.clear();
    resource = _resource;
    resource->_objectMemoryPool.clear();
    resource = _resource;
    resource->_dataMemoryPool.clear();
    Gap::Core::igStringPoolAlgorithm::enableLock(false);
    count = igMemoryPool::_RawMemoryPools->getCount();
    for (i = 0; i < count; i++) {
        pool = igMemoryPool::_RawMemoryPools->get(i);
        if (pool != 0) {
            pool->setAutoLockAllocationState(0);
            tracker = pool->getEventTracker();
            if (tracker != 0) {
                tracker->enableLock(false);
            }
        }
    }
    count = igMemoryPool::_MemoryPools->getCount();
    for (i = 0; i < count; i++) {
        pool = igMemoryPool::_MemoryPools->get(i);
        if (pool != 0) {
            pool->setAutoLockAllocationState(0);
            tracker = pool->getEventTracker();
            if (tracker != 0) {
                tracker->enableLock(false);
            }
        }
    }
    if (igAlchemyMemoryPoolContext != 0) {
        igAlchemyMemoryPoolContext->resetMemoryPoolInfos();
    }
    memoryTrackingExit();
    _exitStarted = 1;
    for (i = _classDestructorFunctions->getCount(); --i >= 0;) {
        _classDestructorFunctions->get(i)();
    }
    delete _classDestructorFunctions;
    _classDestructorFunctions = 0;
    _resource->unloadAll();
    releaseObject(_driverDatabase);
    releaseObject(g_globalTimer);
    g_metaFieldList->setCount(_numTrackedFields);
    for (i = _metaObjectList->_count - 1; i >= _numTrackedObjects; i--) {
        _metaObjectList->set(i, (igObject *)0);
    }
    releaseObject(_pluginHelper);
    _pluginHelper = 0;
    if (_resourceTempMemoryPool != 0) {
        _resourceTempMemoryPool->deactivate();
        void *memory = _resourceTempMemoryPool->getRawMemoryForPool();
        if (memory != 0) {
            _resourceTempMemoryPool->setRawMemoryForPool(0, 0, 0);
            Gap::Core::igMemory::igFree((Gap::igMemoryRef)memory);
        }
        resource = _resource;
        resource->_temporaryMemoryPool.clear();
        releaseObject(_resourceTempMemoryPool);
        _resourceTempMemoryPool = 0;
    }
    if (_classNamesToVTableCache != 0) {
        releaseObject(_classNamesToVTableCache);
        _classNamesToVTableCache = 0;
    }
    if (_symbolTable != 0) {
        releaseObject(_symbolTable);
        _symbolTable = 0;
    }
    releaseObject(_registry);
    releaseObject(_resource);
    Gap::Core::igReportHandler::arkCoreExit();
    Gap::Core::igOutput::setStandardOutFile(0);
    Gap::Core::igOutput::setStandardErrorFile(0);
    _alchemyPath = (char *)0;
    _applicationPath = (char *)0;
}

void Gap::Core::igArkCore::memoryTrackingExit()
{
    if (_eventTracker != 0) {
        _eventTracker->inExitSetup();
        _eventTracker->setEventTag("exitIn");
    }
    if (_saveEventTrackerOnExit != 0 && igAlchemyMemoryPoolContext != 0) {
        igAlchemyMemoryPoolContext->globalEventTrackingOutput();
    }
}

void Gap::Core::igArkCore::exitBootstrap()
{
    int i;
    int pool;
    igObject *o;
    o = _metaEnums;
    o->release();
    _metaEnums = 0;
    igFile::setSearchPath(0);
    delete _classRegistrationFunctions;
    if (igAlchemyMemoryPoolContext != 0) {
        igAlchemyMemoryPoolContext->globalMemoryPoolReset();
    }
    g_metaFieldList->setCount(_numBSMetaFields);
    for (i = _numTrackedObjects - 1; i >= _numBSMetaObjects; i--) {
        _metaObjectList->set(i, (igObject *)0);
    }
    _isBootstrapped = 0;
    o = g_metaFieldList;
    o->release();
    o = _metaObjectList;
    o->release();
    o = _unknown112;
    igObject::release(o);
    delete Gap::Core::igInternalStringPool::getDefault();
    _initStarted = 0;
    if (igAlchemyMemoryPoolContext != 0) {
        igAlchemyMemoryPoolContext->bootstrapMemoryPoolReset();
        delete igAlchemyMemoryPoolContext;
        igAlchemyMemoryPoolContext = 0;
    }
    Gap::Core::igSystemMemoryShutdown();
}

void Gap::Core::igArkCore::addObjectMeta(igMetaObject *meta)
{
    _metaObjectList->append(meta);
}

igMetaObject *Gap::Core::igArkCore::getObjectMeta(const char *metaName)
{
    if (_isBootstrapped) {
        return (igMetaObject *)_metaObjectList->search((igStringMetaField *)igMetaObject::k_name, metaName);
    }
    return 0;
}

void Gap::Core::igArkCore::registerMetaEnum(igMetaEnum *metaEnum)
{
    _metaEnums->append(metaEnum);
}

void Gap::Core::igArkCore::registerClassDestructor(void (*f)())
{
    _classDestructorFunctions->append(f);
}

/* Runs for the classes registered so far as well. */
void Gap::Core::igArkCore::registerClassRegistrationCallback(void (*f)(igMetaObject *))
{
    int i;

    for (i = 0; i < _metaObjectList->_count; i++) {
        f(((igMetaObject **)_metaObjectList->_data)[i]);
    }
    _classRegistrationFunctions->append((igDeferredFunctionPtr)f);
}

void Gap::Core::igArkCore::callClassRegistrationFunctions(igMetaObject *meta)
{
    int n = _classRegistrationFunctions->getCount();
    int i = 0;
    while (i < n) {
        ((void (*)(igMetaObject *))_classRegistrationFunctions->get(i))(meta);
        i++;
    }
}

const char *Gap::Core::igEventTracker::kDefaultMemoryEventReportFormat = "ka(s)[i]: p(l)r', %s'";

void Gap::Core::igArkCore::setMemoryEventFormat(const char *value)
{
    if (value != 0) {
        strncpy(_memoryEventFormat, value, 127);
        _memoryEventFormat[127] = 0;
    } else {
        _memoryEventFormat[0] = 0;
    }
    if ((value != 0) && (*value != 0)) {
        igEventTracker::kDefaultMemoryEventReportFormat = _memoryEventFormat;
    }
}

const char *Gap::Core::igEventTracker::kDefaultMarkerEventReportFormat = "k[i] u v w j ";

void Gap::Core::igArkCore::setMarkerEventFormat(const char *value)
{
    if (value != 0) {
        strncpy(_markerEventFormat, value, 127);
        _markerEventFormat[127] = 0;
    } else {
        _markerEventFormat[0] = 0;
    }
    if ((value != 0) && (*value != 0)) {
        igEventTracker::kDefaultMarkerEventReportFormat = _markerEventFormat;
    }
}

const char *Gap::Core::igEventTracker::kDefaultNotificationEventReportFormat = "p(l)[i]: x: y - zc^s+o'0x%x' : f(l)^'\n    %s'";

void Gap::Core::igArkCore::setNotificationEventFormat(const char *value)
{
    if (value != 0) {
        strncpy(_notificationEventFormat, value, 127);
        _notificationEventFormat[127] = 0;
    } else {
        _notificationEventFormat[0] = 0;
    }
    if ((value != 0) && (*value != 0)) {
        igEventTracker::kDefaultNotificationEventReportFormat = _notificationEventFormat;
    }
}

void Gap::Core::igArkCore::setEventTrackerFileName(const char *value)
{
    if (value != 0 && *value != 0) {
        strncpy(_eventTrackerFileName, value, sizeof(_eventTrackerFileName) - 1);
        _eventTrackerFileName[sizeof(_eventTrackerFileName) - 1] = 0;
        return;
    }
    _eventTrackerFileName[0] = 0;
}

void Gap::Core::igArkCore::setSystemPoolEventTrackerFileName(const char *value)
{
    if (value != 0 && *value != 0) {
        strncpy(_systemPoolEventTrackerFileName, value, sizeof(_systemPoolEventTrackerFileName) - 1);
        _systemPoolEventTrackerFileName[sizeof(_systemPoolEventTrackerFileName) - 1] = 0;
        return;
    }
    _systemPoolEventTrackerFileName[0] = 0;
}

void Gap::Core::igArkCore::setSymbolsFileName(const char *value)
{
    if (value != 0) {
        strncpy(_symbolsFileName, value, sizeof(_symbolsFileName) - 1);
        _symbolsFileName[sizeof(_symbolsFileName) - 1] = 0;
        return;
    }
    _symbolsFileName[0] = 0;
}

namespace Gap {
namespace Core {

__internalFunctionList::__internalFunctionList()
{
    _data = 0;
    _allocCount = 0;
    _count = 0;
}

__internalFunctionList::~__internalFunctionList()
{
    if (_data) {
        igMemory::igFree((Gap::igMemoryRef)_data);
    }
}

void __internalFunctionList::append(igDeferredFunctionPtr function)
{
    int allocCount = _allocCount;
    if (_count == allocCount) {
        if (allocCount == 0) {
            _allocCount = 4;
        } else {
            _allocCount *= (allocCount * 3) / 2;
        }
        if (_data == 0) {
            _data = (igDeferredFunctionPtr *)igMemory::igMallocFromPool(_allocCount * 4, ArkCore->getSystemMemoryPool());
        } else {
            _data = (igDeferredFunctionPtr *)igMemory::igRealloc((Gap::igMemoryRef)_data, _allocCount * 4);
        }
    }
    _data[_count++] = function;
}
}
}

void *Gap::Core::igArkCore::operator new(unsigned int size)
{
    return ::malloc(size);
}

void Gap::Core::igArkCore::operator delete(void *ptr)
{
    ::free(ptr);
}

