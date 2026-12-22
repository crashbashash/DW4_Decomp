#ifndef DW4_CORE_IGMEMORYPOOLCONTEXT_H
#define DW4_CORE_IGMEMORYPOOLCONTEXT_H

#include "dw4/core/igEventTracker.h"
#include "dw4/core/igMemoryPoolContextInfo.h"
#include "dw4/core/igMemoryPoolHandles.h"

/* The set of pools the program allocates from (alchemy-kit_202309 igCore/igMemoryPoolContext.h): one pool for each
 * handle, with its name and the info it is built from. The program has one context, made before the object system
 * runs, so the class is not registered and allocates itself. */
namespace Gap {
namespace Core {

enum EIGMemoryPoolContextFlags {
    kIGMemoryPoolContextEnableEventTracking = 0x00000001,
    kIGMemoryPoolContextSeparateEventTrackers = 0x00000002,
    kIGMemoryPoolContextUseAliasMemoryPool = 0x00000004,
    kIGMemoryPoolContextActivated = 0x00000008
};

/* When a pool is made and reset: the scope whose transitions it follows, and what happens at one. */
enum EIGMemoryPoolContextScope {
    kIGMemoryPoolContextScopeLongTerm = 0,
    kIGMemoryPoolContextScopeLevel = 1,
    kIGMemoryPoolContextScopeFrame = 2,
    kIGMemoryPoolContextScopeCreate = 0x01000000,
    kIGMemoryPoolContextScopeReset = 0x02000000,
    kIGMemoryPoolContextScopeOnDemand = 0x04000000,
    kIGMemoryPoolContextScopeMask = 0xff000000
};

const int kIGMemoryPoolContextMaxStackSize = 4;

class igMemoryPoolContext : public igObject {
private:
    int _nextUserHandle;
    int _memoryPoolContextFlags;
    igSmartPointer<igMemoryPoolContextInfo> _memoryPoolContextInfo;

protected:
    /* The block a pool was given to serve from, which the context frees with the pool. */
    enum EMemoryPoolFlags {
        kOwnsAlchemyMemory = 0x0001,
        kOwnsSystemMemory = 0x0002
    };

    struct MemoryPoolDescriptor {
        igMemoryPool *_memoryPool;
        char _memoryPoolName[128];
        igMemoryPoolInfo *_memoryPoolInfo;
        int _memoryPoolFlags;
        int _memoryPoolScopeOptions;
    };

    MemoryPoolDescriptor _memoryPools[kIGMemoryPoolHandleMaxID];

    static int _bootstrapPoolPreSize;
    static int _systemPoolPreSize;
    static int _metaPoolPreSize;
    static int _stringPoolPreSize;

    static igMemoryPoolContext *_memoryPoolContextStack[kIGMemoryPoolContextMaxStackSize];
    static int _memoryPoolContextStackIndex;

    static igMetaObject *_Meta;

public:
    igMemoryPoolContext();
    void *operator new(size_t size);
    void operator delete(void *ptr);

    inline igMemoryPool *getMemoryPool() const { return igObject::getMemoryPool(); }

    virtual void userDeallocateFields();
    virtual void userResetFields(bool resetPersistent);
    virtual void clean();
    inline virtual igMetaObject *getMeta() const { return _Meta; }

    virtual igMemoryPool *getMemoryPool(int handle);
    virtual igMemoryPool *getMemoryPool(const char *name);
    virtual void setMemoryPool(int handle, igMemoryPool *pool);
    virtual const char *getMemoryPoolName(int handle);
    virtual const char *getMemoryPoolName(igMemoryPool *pool);
    virtual void setMemoryPoolName(int handle, const char *name);
    virtual int getMemoryPoolHandle(const char *name);
    virtual int getMemoryPoolHandleFromHandleName(const char *name);
    virtual int getMemoryPoolHandle(igMemoryPool *pool);
    virtual igResult loadFromRegistry(igRegistry *registry, const char *sectionName);
    virtual igResult loadFromRegistry(igRegistry *registry, int sectionHandle);
    virtual igResult readMemoryPoolContextInfo(igMemoryPoolContextInfo *memoryPoolContextInfo);
    virtual igResult writeMemoryPoolContextInfo(igMemoryPoolContextInfo *memoryPoolContextInfo, bool initialize);
    virtual igResult readMemoryPoolInfo(int handle, igMemoryPoolInfo *memoryPoolInfo);
    virtual igResult writeMemoryPoolInfo(int handle, igMemoryPoolInfo *memoryPoolInfo, bool initialize);
    virtual void setMemoryContextPoolFlags(int flags);
    virtual void activate();
    virtual void deactivate();
    virtual void reset();
    virtual void bootstrapMemoryPoolInitialization();
    virtual void bootstrapPostInitialization();
    virtual void bootstrapMemoryPoolReset();
    virtual void setDefaults();
    virtual igResult globalMemoryPoolInitialize();
    virtual void globalMemoryPoolReset();
    virtual igResult initializeMemoryPoolInfos(igRegistry *registry, const char *registrySectionName);
    virtual void resetMemoryPoolInfos();
    virtual igResult initializeCustomPools();
    virtual igResult initializePool(int handle, bool force);
    virtual igResult initializeOnDemandPool(int handle);
    virtual void destroyPool(int handle);
    virtual void globalEventTrackingInitialize();
    virtual void globalEventTrackingReset();
    virtual void globalEventTrackingOutput();
    virtual igResult handleStateTransition(unsigned int scopeCode, bool isExit);
    virtual void setEventTag(const char *tag);
    virtual void pushEventTag(const char *tag, const char **stack, int count);
    virtual void popEventTag(const char **stack, int count);
    virtual void setEventClassName(const char *className);
    virtual void pushEventClassName(const char *className, const char **stack, int count);
    virtual void popEventClassName(const char **stack, int count);
    virtual void appendMarker(igEventTracker::MarkerType markerType, int markerIndex, const char *markerLabel);
    virtual void displayPoolStatistics(const char *label, igMemoryPool *pool);
    virtual void displayPoolStatistics(const char *label);
    virtual ~igMemoryPoolContext();

    inline igMemoryPoolContextInfo *getMemoryPoolContextInfo() const { return _memoryPoolContextInfo; }
    inline int getMemoryContextPoolFlags() const { return _memoryPoolContextFlags; }
    inline bool isMemoryContextPoolFlag(int mask) const { return _memoryPoolContextFlags & mask ? true : false; }
    inline void setMemoryContextPoolFlag(int mask, bool state) { setMemoryContextPoolFlags(state ? _memoryPoolContextFlags | mask : _memoryPoolContextFlags & ~mask); }
    inline bool isEnableEventTracking() const { return isMemoryContextPoolFlag(kIGMemoryPoolContextEnableEventTracking); }
    inline void setEnableEventTracking(bool state) { setMemoryContextPoolFlag(kIGMemoryPoolContextEnableEventTracking, state); }
    inline bool isSeparateEventTrackers() const { return isMemoryContextPoolFlag(kIGMemoryPoolContextSeparateEventTrackers); }
    inline void setSeparateEventTrackers(bool state) { setMemoryContextPoolFlag(kIGMemoryPoolContextSeparateEventTrackers, state); }
    inline bool isUseAliasMemoryPool() const { return isMemoryContextPoolFlag(kIGMemoryPoolContextUseAliasMemoryPool); }
    inline void setUseAliasMemoryPool(bool state) { setMemoryContextPoolFlag(kIGMemoryPoolContextUseAliasMemoryPool, state); }
    inline bool isActive() const { return isMemoryContextPoolFlag(kIGMemoryPoolContextActivated); }
    inline void setActive(bool state) { setMemoryContextPoolFlag(kIGMemoryPoolContextActivated, state); }

    static igMemoryPoolContext *getCurrentMemoryPoolContext();
    static igResult pushMemoryPoolContext(igMemoryPoolContext *context);
    static igMemoryPoolContext *popMemoryPoolContext();
    static inline void setBootstrapPoolPreSize(int bootstrapPoolPreSizeParam) { _bootstrapPoolPreSize = bootstrapPoolPreSizeParam; }
    static inline void setSystemPoolPreSize(int systemPoolPreSizeParam) { _systemPoolPreSize = systemPoolPreSizeParam; }
    static inline void setMetaPoolPreSize(int metaPoolPreSizeParam) { _metaPoolPreSize = metaPoolPreSizeParam; }
    static inline void setStringPoolPreSize(int stringPoolPreSizeParam) { _stringPoolPreSize = stringPoolPreSizeParam; }
};

extern igMemoryPoolContext *igAlchemyMemoryPoolContext;
igMemoryPoolContext *igGetCurrentMemoryPoolContext();

}
using Core::igMemoryPoolContext;
using Core::igAlchemyMemoryPoolContext;
using Core::igGetCurrentMemoryPoolContext;
}
using Gap::igMemoryPoolContext;
using Gap::igAlchemyMemoryPoolContext;
using Gap::igGetCurrentMemoryPoolContext;

#endif
