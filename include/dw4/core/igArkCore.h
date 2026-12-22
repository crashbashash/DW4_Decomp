#ifndef DW4_CORE_IGARKCORE_H
#define DW4_CORE_IGARKCORE_H

#include "dw4/core/igMemory.h"
#include "dw4/core/igStringRef.h"
#include "dw4/support/gap_classes.h"

namespace Gap {
namespace Core {
class __internalObjectList;

/* The version of the engine's headers, which every caller of igRefAlchemy passes on. */
#define IG_ALCHEMY_VERSION 0xC80

/* A function to run once a class is registered, or when the object system goes. */
typedef void (*igDeferredFunctionPtr)();

/* The functions a registration leaves to run after it. The first capacity is 4; a full list multiplies its capacity
 * by 3/2 of itself, so 4 becomes 24 and 24 becomes 864. */
class __internalFunctionList {
public:
    static void *operator new(unsigned int size) { return igMemory::igMalloc(size); }
    static void *operator new(unsigned int size, igMemoryPool *pool) { return igMemory::igMallocFromPool(size, pool); }
    static void operator delete(void *memory) { igMemory::operator delete(memory); }

    __internalFunctionList();
    ~__internalFunctionList();
    void append(igDeferredFunctionPtr function);
    int getCount() const { return _count; }
    igDeferredFunctionPtr get(int i) { return _data[i]; }

private:
    igDeferredFunctionPtr *_data;
    int _count;
    int _allocCount;
};

typedef void igClassSetupFunction(igMetaObject *);
typedef void igClassCleanupFunction(igMetaObject *meta);
typedef igMetaObject *igGetMetaObjectFunction();
typedef igMetaEnum *igGetMetaEnumFunction();
typedef void igFieldInvarianceFunction(igObject *obj);
/* What constructs and destroys the C++ value of an igStructMetaField. */
typedef void CppConstructorFunction(void *value);
typedef void CppDestructorFunction(void *value);
/* A metafield type's _instantiateFromPool, given the metadata pool. */
typedef igMetaField *(*FieldFactory)(igMemoryPool *pool);

/* The running engine (alchemy-kit_202309 igCore/igArkCore.h): the registered classes, the managers and pools built at
 * start-up, and what the registry file says about statistics and event tracking. ArkCore is the one instance. */
class igArkCore {
public:
    igArkCore();
    void *operator new(unsigned int size);
    void operator delete(void *ptr);

    void init();
    void preExit();
    void exit();
    void memoryTrackingExit();
    void initBootstrap();
    void exitBootstrap();

    void addObjectMeta(igMetaObject *meta);
    igMetaObject *getObjectMeta(const char *metaName);
    void registerMetaEnum(igMetaEnum *metaEnum);
    void registerClassDestructor(void (*f)());
    void registerClassRegistrationCallback(void (*f)(igMetaObject *));
    void callClassRegistrationFunctions(igMetaObject *meta);

    bool _isBootstrapped;
    int _numBSMetaObjects;
    int _numBSMetaFields;
    int _numTrackedObjects;
    int _numTrackedFields;
    static const char *_alchemyIniContents;

    void checkAlchemyVersion(int alchemyVersion);

    __internalObjectList *getObjectMetaList() { return _metaObjectList; }
    bool isInitStarted() { return _initStarted; }
    bool isPreExitStarted() { return _preExitStarted; }
    igRegistry *getRegistry() { return _registry; }
    igDriverDatabase *getDriverDatabase() { return _driverDatabase; }
    igResource *getResource() { return _resource; }
    int getVTableOffset() { return _vTableOffset; }
    igPluginHelper *getPluginHelper() { return _pluginHelper; }
    const char *getAlchemyPath();
    const char *getApplicationPath();
    igMemoryPool *getInitialMemoryPool() { return _initMemoryPool; }
    void setInitialMemoryPool(igMemoryPool *pool) { _initMemoryPool = pool; }
    igMemoryPool *getSystemMemoryPool() { return _systemMemoryPool; }
    void setSystemMemoryPool(igMemoryPool *pool) { _systemMemoryPool = pool; }
    void setDriverMemoryPool(igMemoryPool *pool) { _driverMemoryPool = pool; }
    igMemoryPool *getScratchPadMemoryPool() { return _scratchMemoryPool; }
    void setScratchPadMemoryPool(igMemoryPool *pool) { _scratchMemoryPool = pool; }
    int getMoveVTablesToScratchPad() { return _moveVTablesToScratchPad; }
    igStringTable *getClassNamesToVTableCache() { return _classNamesToVTableCache; }
    igEventTracker *getEventTracker() { return _eventTracker; }
    void setEventTracker(igEventTracker *eventTracker) { _eventTracker = eventTracker; }
    igSymbolTable *getSymbolTable() { return _symbolTable; }
    void setSymbolTable(igSymbolTable *symbolTable) { _symbolTable = symbolTable; }
    void setUseGlobalEventTracker(bool value) { _useGlobalEventTracker = value; }
    void setSaveEventTrackerOnExit(bool value) { _saveEventTrackerOnExit = value; }
    bool getShowLeaksOnExit() { return _showLeaksOnExit; }
    void setShowLeaksOnExit(bool value) { _showLeaksOnExit = value; }
    bool getShowMemoryStatisticsOnExit() { return _showMemoryStatisticsOnExit; }
    void setShowMemoryStatisticsOnExit(bool value) { _showMemoryStatisticsOnExit = value; }
    bool getShowObjectStatisticsOnExit() { return _showObjectStatisticsOnExit; }
    void setShowObjectStatisticsOnExit(bool value) { _showObjectStatisticsOnExit = value; }
    int getEventTrackerInitialCapacity() { return _eventTrackerInitialCapacity; }
    void setEventTrackerInitialCapacity(int value) { _eventTrackerInitialCapacity = value; }
    unsigned int getEventTrackerEventTypeFilter() { return _eventTrackerEventTypeFilter; }
    void setEventTrackerEventTypeFilter(unsigned int value) { _eventTrackerEventTypeFilter = value; }
    unsigned int getEventTrackerMarkerTypeFilter() { return _eventTrackerMarkerTypeFilter; }
    void setEventTrackerMarkerTypeFilter(unsigned int value) { _eventTrackerMarkerTypeFilter = value; }
    unsigned int getEventTrackerNotificationTypeFilter() { return _eventTrackerNotificationTypeFilter; }
    void setEventTrackerNotificationTypeFilter(unsigned int value) { _eventTrackerNotificationTypeFilter = value; }
    unsigned int getEventTrackerNotificationCodeFilter() { return _eventTrackerNotificationCodeFilter; }
    void setEventTrackerNotificationCodeFilter(unsigned int value) { _eventTrackerNotificationCodeFilter = value; }
    void setMemoryEventFormat(const char *value);
    void setMarkerEventFormat(const char *value);
    void setNotificationEventFormat(const char *value);
    const char *getEventTrackerFileName() { return _eventTrackerFileName; }
    void setEventTrackerFileName(const char *value);
    const char *getSystemPoolEventTrackerFileName() { return _systemPoolEventTrackerFileName; }
    void setSystemPoolEventTrackerFileName(const char *value);
    void setSymbolsFileName(const char *value);
    __internalObjectList *getMetaEnums() { return _metaEnums; }

protected:
    bool _initStarted;
    bool _preExitStarted;
    bool _exitStarted;
    __internalObjectList *_metaObjectList;
    int _currentMemoryPoolIndex;
    int _currentResourceTracker;
    __internalObjectList *_metaEnums;
    __internalFunctionList *_classDestructorFunctions;
    __internalFunctionList *_classRegistrationFunctions;

private:
    igMemoryPool *_initMemoryPool;
    igMemoryPool *_systemMemoryPool;
    igRegistry *_registry;
    igDriverDatabase *_driverDatabase;
    igResource *_resource;
    igMemoryPool *_resourceTempMemoryPool;
    unsigned int _resourceTempMemoryPoolSize;
    igPluginHelper *_pluginHelper;
    igSymbolTable *_symbolTable;
    igEventTracker *_eventTracker;
    igMemoryPool *_driverMemoryPool;
    bool _systemMemoryPoolSwapped;
    igMemoryPool *_scratchMemoryPool;
    int _moveVTablesToScratchPad;
    igStringTable *_classNamesToVTableCache;
    int _unknown108; /* never read; the kit has _globalRuntimeProfiler and _statisticContext here, whose classes DW4 lacks */
    igMetaObject *_dummyMetaObject; /* nothing sets it here; exitBootstrap releases it */
    bool _useGlobalEventTracker;
    bool _saveEventTrackerOnExit;
    bool _showLeaksOnExit;
    bool _showMemoryStatisticsOnExit;
    bool _showObjectStatisticsOnExit;
    bool _failOnDllVersionMismatch;
    bool _warnOnDllDateMismatch;
    int _eventTrackerInitialCapacity;
    unsigned int _eventTrackerEventTypeFilter;
    unsigned int _eventTrackerMarkerTypeFilter;
    unsigned int _eventTrackerNotificationTypeFilter;
    unsigned int _eventTrackerNotificationCodeFilter;
    char _memoryEventFormat[128];
    char _markerEventFormat[128];
    char _notificationEventFormat[128];
    char _eventTrackerFileName[128];
    char _systemPoolEventTrackerFileName[128];
    char _symbolsFileName[128];
    int _stringPoolStatisticsLevel;
    int _vTableOffset;
    igStringRef _alchemyPath;
    igStringRef _applicationPath;

    void setupPaths();
};

extern igArkCore *ArkCore;
/* The resource manager of ArkCore. */
extern igResource *igIGBResource;

void igSetAlchemyIniContents(const char *contents);
void igRefAlchemy(int version = IG_ALCHEMY_VERSION);
void igReleaseAlchemy();
}
using Core::igDeferredFunctionPtr;
using Core::__internalFunctionList;
using Core::igClassSetupFunction;
using Core::igClassCleanupFunction;
using Core::igGetMetaObjectFunction;
using Core::igGetMetaEnumFunction;
using Core::igFieldInvarianceFunction;
using Core::CppConstructorFunction;
using Core::CppDestructorFunction;
using Core::FieldFactory;
using Core::igArkCore;
using Core::ArkCore;
using Core::igIGBResource;
using Core::igSetAlchemyIniContents;
using Core::igRefAlchemy;
using Core::igReleaseAlchemy;
}
using Gap::Core::igDeferredFunctionPtr;
using Gap::Core::__internalFunctionList;
using Gap::Core::igClassSetupFunction;
using Gap::Core::igClassCleanupFunction;
using Gap::Core::igGetMetaObjectFunction;
using Gap::Core::igGetMetaEnumFunction;
using Gap::Core::igFieldInvarianceFunction;
using Gap::Core::CppConstructorFunction;
using Gap::Core::CppDestructorFunction;
using Gap::Core::FieldFactory;
using Gap::Core::igArkCore;
using Gap::Core::ArkCore;
using Gap::Core::igIGBResource;
using Gap::Core::igSetAlchemyIniContents;
using Gap::Core::igRefAlchemy;
using Gap::Core::igReleaseAlchemy;

#endif
