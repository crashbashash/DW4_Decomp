#include "dw4/runtime/init_cpp.h"

extern "C" void __do_global_ctors()
{
    __init_cpp();
}

extern "C" void __do_global_dtors()
{
    __fini_cpp();
}

/* Its table is the only thing in the library that leads to the program's start-up constructors and destructors. */
class GlobalCtorLink {
public:
    virtual void runCtorsAndDtors();
    virtual void link();
};

void GlobalCtorLink::runCtorsAndDtors() {
    __do_global_ctors();
    __do_global_dtors();
}

void GlobalCtorLink::link()
{
}

long long g_objectSystemRefCount;

void Gap::Core::igRefAlchemy(int version)
{
    if (g_objectSystemRefCount++ == 0) {
        /* The first set-up writes the two status constants again, with the values the static initialiser
         * gives them. */
        const_cast<igResult &>(g_resultSuccess).v = 0;
        const_cast<igResult &>(g_resultFailure).v = 1;
        igPsx2_InitializeIop();
        ArkCore = new igArkCore;
        ArkCore->initBootstrap();
        igStringObj::arkRegister();
        igStringObjList::arkRegister();
        igFile::arkRegister();
        igRegistry::arkRegister();
        igResource::arkRegister();
        GlobalCtorLink ctors;
        ctors.link();
        ArkCore->init();
    }
    ArkCore->checkAlchemyVersion(version);
}

void Gap::Core::igReleaseAlchemy()
{
    if (!ArkCore->isPreExitStarted()) {
        ArkCore->preExit();
    }
    if (--g_objectSystemRefCount == 0) {
        ArkCore->exit();
        ArkCore->exitBootstrap();
        delete ArkCore;
        ArkCore = 0;
    }
}

igMetaEnum *g_emptyMetaEnum;

igMetaEnum *igMetaEnum_GetEmpty(void) {
    if (g_emptyMetaEnum == 0) {
        g_emptyMetaEnum = igMetaEnum::createMetaEnum("", 0, 0, 0);
    }
    return g_emptyMetaEnum;
}

void Gap::Core::igSetAlchemyIniContents(const char *contents)
{
    igArkCore::_alchemyIniContents = contents;
}

void Gap::Core::igArkCore::checkAlchemyVersion(int alchemyVersion)
{
    if (alchemyVersion != IG_ALCHEMY_VERSION && _failOnDllVersionMismatch == 1) {
        IG_REPORT_ALWAYS(ERROR, ("The headers used to build the Alchemy Core (version %d) do not match the currently registring dll or application (version %d).\nThis usually means some API changed and you are likely to get unexpected behaviour.\nTo try and load the dll or application anyways, try putting \nfailOnDllVersionMismatch = false in the CORE section of your alchemy.ini", IG_ALCHEMY_VERSION, alchemyVersion));
    }
}

Gap::Core::igArkCore::igArkCore()
{
    _initStarted = 0;
    _preExitStarted = 0;
    _exitStarted = 0;
    _isBootstrapped = 0;
    _metaObjectList = 0;
    _initMemoryPool = 0;
    _currentResourceTracker = 0;
    _metaEnums = 0;
    _classDestructorFunctions = 0;
    _classRegistrationFunctions = 0;
    _registry = 0;
    _resourceTempMemoryPool = 0;
    _resourceTempMemoryPoolSize = 0;
    _useGlobalEventTracker = 0;
    _saveEventTrackerOnExit = 0;
    _showLeaksOnExit = 0;
    _showMemoryStatisticsOnExit = 0;
    _showObjectStatisticsOnExit = 0;
    _failOnDllVersionMismatch = 0;
    _warnOnDllDateMismatch = 0;
    _eventTrackerInitialCapacity = 0x80000;
    _eventTrackerEventTypeFilter = -1;
    _eventTrackerMarkerTypeFilter = -1;
    _eventTrackerNotificationTypeFilter = -1;
    _eventTrackerNotificationCodeFilter = -1;
    _memoryEventFormat[0] = 0;
    _markerEventFormat[0] = 0;
    _notificationEventFormat[0] = 0;
    _eventTrackerFileName[0] = 0;
    _symbolsFileName[0] = 0;
    _symbolTable = 0;
    _eventTracker = 0;
    _systemMemoryPool = 0;
    _systemMemoryPoolSwapped = 0;
    _scratchMemoryPool = 0;
    _driverMemoryPool = 0;
    _moveVTablesToScratchPad = 0;
    _classNamesToVTableCache = 0;
    _driverDatabase = 0;
    _vTableOffset = 0;
    _pluginHelper = 0;
    _unknown108 = 0;
    _dummyMetaObject = 0;
}

igMemoryPoolContext *Gap::Core::igAlchemyMemoryPoolContext;
__internalObjectList *g_metaFieldList;

void Gap::Core::igArkCore::initBootstrap()
{
    _initStarted = 1;
    Gap::Core::igSystemMemoryStartup();
    _vTableOffset = 0;
    if (igAlchemyMemoryPoolContext == 0) {
        igAlchemyMemoryPoolContext = new igMemoryPoolContext;
    }
    igAlchemyMemoryPoolContext->bootstrapMemoryPoolInitialization();
    _metaObjectList = __internalObjectList::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleBootstrap));
    __internalObjectList *list = _metaObjectList;
    if (list->getCapacity() <= 0x400) list->setCapacity(0x400);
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
    _applicationPath = ".";
    _applicationPath = "..";
}

bool g_useOwnerAllocator;

/* The current allocator when objects follow their owner's, otherwise the system pool. */
static inline igMemoryPool *ownerOrSystemPool() {
    igMemoryPool *current = Memory_GetCurrentAllocator();
    return g_useOwnerAllocator != 0 ? current : igGetMemoryPool(kIGMemoryPoolHandleSystem);
}

/* matching construct: file->setPrefix(0) with the text entered first: the setter's own order swaps two registers */
static inline void clearPrefix(const igSmartPointer<igPsx2File> &holder) {
    char *interned;
    igPsx2File *file = holder.p;
    interned = (char *)Gap::Core::igInternalStringPool::getDefault()->setString(0);
    releaseString(file->_prefix.p);
    file->_prefix.p = interned;
}

char *g_alchemyVersionString = "Intrinsic Alchemy  v3.2 -0810 (Static/Release) \nBuilt by terada on Tue Aug 10 11:05:06 JST 2004";
bool g_loadAlchemyIni = 1;
igResource *Gap::Core::igIGBResource;
const char *Gap::Core::igArkCore::_alchemyIniContents;
igTimer *g_globalTimer;
char *g_alchemyIniPath;
char *g_igPsx2_atfilePrefix;

/* Set the object system up after its classes are registered: read alchemy.ini (from a file, or from the
 * text the game embeds), open the media, create the driver database, the plugin helper and the resource
 * manager with its "system" directory, read the core settings, and cache the vtables the ini lists. */
void Gap::Core::igArkCore::init()
{
    setupPaths();
    _registry = igRegistry::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleBootstrap));
    if (g_loadAlchemyIni && Gap::igAutoLoadRegistry()) {
        if (g_alchemyIniPath != 0) {
            igSmartPointer<igPsx2File> file(igPsx2File::_instantiateRefFromPool(ownerOrSystemPool()));
            clearPrefix(file);
            _registry->setRegistryFileStructure(file);
            _registry->load(g_alchemyIniPath, "");
        } else {
            if (_alchemyIniContents != 0) {
                igSmartPointer<igMemoryFile> file(igMemoryFile::_instantiateRefFromPool(ownerOrSystemPool()));
                igMemoryFile::setMemoryFile("alchemy.ini", _alchemyIniContents, strlen(_alchemyIniContents));
                _registry->setRegistryFileStructure(file);
            }
            _registry->load("", "");
        }
    }
    bool useFileIO = true;
    _registry->getValue(igRegistry::SECTION_CORE, "useFileIO", useFileIO, true, false);
    if (useFileIO) {
        igSmartPointer<igPsx2Media> media = igPsx2Media::_instantiateRefFromPool(ownerOrSystemPool());
        if (media->_initialized == 1) {
            igMedia::registerMedia(media);
            igMedia::setDefaultMedia(media);
            igMediaFile::arkRegister();
            igFile::getClassMeta()->_abstractProxy = igMediaFile::getClassMeta;
        }
    } else {
        igPsx2_LoadIopModule("libsd.irx", kIopModuleSony, 0, 0);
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
    _resource->appendDirectory(directory);
    directory->loadRef();
    igSmartPointer<igMetaFieldInfo> metaFieldInfo(igMetaFieldInfo::_instantiateRefFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData)));
    metaFieldInfo->setName("metafield info");
    directory->appendInfo(metaFieldInfo);
    _registry->getValue(igRegistry::SECTION_CORE, "failOnDllVersionMismatch", _failOnDllVersionMismatch, 1, 0);
    _registry->getValue(igRegistry::SECTION_CORE, "warnOnDllDateMismatch", _warnOnDllDateMismatch, 1, 0);
    _registry->getValue(igRegistry::SECTION_CORE, "resourceTempMemoryPoolSize", *(int *)(&_resourceTempMemoryPoolSize), 0, 0);
    if (igAlchemyMemoryPoolContext != 0) {
        igAlchemyMemoryPoolContext->globalMemoryPoolInitialize();
    }
    if (_resourceTempMemoryPoolSize != 0) {
        _resourceTempMemoryPool = igStackMemoryPool::_instantiateFromPool(0);
        void *memory = Gap::Core::igMemory::igMalloc(_resourceTempMemoryPoolSize);
        memset(memory, 0, _resourceTempMemoryPoolSize);
        _resourceTempMemoryPool->setRawMemoryForPool(memory, _resourceTempMemoryPoolSize, 1);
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
    _registry->getValue(igRegistry::SECTION_CORE, "stringPoolStatisticsLevel", _stringPoolStatisticsLevel, 0, 0);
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
    igMemoryPool *pool;
    igEventTracker *tracker;
    int count;
    int i;
    _resource->unloadAllIGBs();
    if (_resource->_asyncLoadState) {
        _resource->disableAsynchronousLoading();
    }
    _resource->setTemporaryMemoryPool(0);
    _resource->setObjectMemoryPool(0);
    _resource->setDataMemoryPool(0);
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
        _metaObjectList->set(i, 0);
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
        _resource->setTemporaryMemoryPool(0);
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
    _alchemyPath = 0;
    _applicationPath = 0;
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
    _metaEnums->release();
    _metaEnums = 0;
    igFile::setSearchPath(0);
    delete _classRegistrationFunctions;
    if (igAlchemyMemoryPoolContext != 0) {
        igAlchemyMemoryPoolContext->globalMemoryPoolReset();
    }
    g_metaFieldList->setCount(_numBSMetaFields);
    for (i = _numTrackedObjects - 1; i >= _numBSMetaObjects; i--) {
        _metaObjectList->set(i, 0);
    }
    _isBootstrapped = 0;
    g_metaFieldList->release();
    _metaObjectList->release();
    igObject::release(_dummyMetaObject);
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
        f((igMetaObject *)_metaObjectList->get(i));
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
