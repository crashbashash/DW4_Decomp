#ifndef DW4_CORE_IGMEMORYPOOLINFO_H
#define DW4_CORE_IGMEMORYPOOLINFO_H

#include "dw4/core/igInfo.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igResult.h"
#include "dw4/core/igStringRef.h"

namespace Gap {
namespace Core {
/* The description of one pool: its class, its sizes, the handle it is known by and its options. 84 bytes. */
class igMemoryPoolInfo : public igInfo {
public:
    igStringRef _handleName;                       /* +20 */
    igStringRef _aliasedTo;                        /* +24 */
    int _size;                                     /* +28 */
    int _maxSize;                                  /* +32 */
    int _address;                                  /* +36 */
    igStringRef _class;                            /* +40 */
    igStringRef _arenaType;                        /* +44 */
    igStringRef _source;                           /* +48 */
    igStringRef _scope;                            /* +52 */
    igStringRef _debugOptions;                     /* +56 */
    igStringRef _releaseOptions;                   /* +60 */
    igStringRef _debugChecking;                    /* +64 */
    igStringRef _releaseChecking;                  /* +68 */
    igStringRef _debugMessages;                    /* +72 */
    igStringRef _releaseMessages;                  /* +76 */
    int _eventTrackerCapacity;                     /* +80 */
    IG_OBJECT_DEFINE(igMemoryPoolInfo)
private:
    static igMetaField *k_handleName;
    static igMetaField *k_aliasedTo;
    static igMetaField *k_size;
    static igMetaField *k_maxSize;
    static igMetaField *k_address;
    static igMetaField *k_class;
    static igMetaField *k_arenaType;
    static igMetaField *k_source;
    static igMetaField *k_scope;
    static igMetaField *k_debugOptions;
    static igMetaField *k_releaseOptions;
    static igMetaField *k_debugChecking;
    static igMetaField *k_releaseChecking;
    static igMetaField *k_debugMessages;
    static igMetaField *k_releaseMessages;
    static igMetaField *k_eventTrackerCapacity;
public:
    inline void setHandleName(const char *handleNameParam) { _handleName = handleNameParam; }
    inline const char *getHandleName() const { return _handleName; }
    inline void setAliasedTo(const char *aliasedToParam) { _aliasedTo = aliasedToParam; }
    inline const char *getAliasedTo() const { return _aliasedTo; }
    inline void setSize(int sizeParam) { _size = sizeParam; }
    inline int getSize() const { return _size; }
    inline void setMaxSize(int maxSizeParam) { _maxSize = maxSizeParam; }
    inline int getMaxSize() const { return _maxSize; }
    inline void setAddress(int addressParam) { _address = addressParam; }
    inline int getAddress() const { return _address; }
    inline void setClass(const char *classParam) { _class = classParam; }
    inline const char *getClass() const { return _class; }
    inline void setArenaType(const char *arenaTypeParam) { _arenaType = arenaTypeParam; }
    inline const char *getArenaType() const { return _arenaType; }
    inline void setSource(const char *sourceParam) { _source = sourceParam; }
    inline const char *getSource() const { return _source; }
    inline void setScope(const char *scopeParam) { _scope = scopeParam; }
    inline const char *getScope() const { return _scope; }
    inline void setDebugOptions(const char *debugOptionsParam) { _debugOptions = debugOptionsParam; }
    inline const char *getDebugOptions() const { return _debugOptions; }
    inline void setReleaseOptions(const char *releaseOptionsParam) { _releaseOptions = releaseOptionsParam; }
    inline const char *getReleaseOptions() const { return _releaseOptions; }
    inline void setDebugChecking(const char *debugCheckingParam) { _debugChecking = debugCheckingParam; }
    inline const char *getDebugChecking() const { return _debugChecking; }
    inline void setReleaseChecking(const char *releaseCheckingParam) { _releaseChecking = releaseCheckingParam; }
    inline const char *getReleaseChecking() const { return _releaseChecking; }
    inline void setDebugMessages(const char *debugMessagesParam) { _debugMessages = debugMessagesParam; }
    inline const char *getDebugMessages() const { return _debugMessages; }
    inline void setReleaseMessages(const char *releaseMessagesParam) { _releaseMessages = releaseMessagesParam; }
    inline const char *getReleaseMessages() const { return _releaseMessages; }
    inline void setEventTrackerCapacity(int eventTrackerCapacityParam) { _eventTrackerCapacity = eventTrackerCapacityParam; }
    inline int getEventTrackerCapacity() const { return _eventTrackerCapacity; }
    virtual void clean();
    virtual igResult loadFromRegistry(igRegistry *registry, const char *sectionName);
    virtual igResult loadFromRegistry(igRegistry *registry, int sectionHandle);
    virtual void dump();
};
}
}

#endif
