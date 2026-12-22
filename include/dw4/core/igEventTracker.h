#ifndef DW4_CORE_IGEVENTTRACKER_H
#define DW4_CORE_IGEVENTTRACKER_H

#include "dw4/core/igObject.h"
#include "dw4/core/igCallStackTable.h"
#include "dw4/core/igCallStackTracer.h"
#include "dw4/core/igCharListNoClean.h"
#include "dw4/core/igCore.h"
#include "dw4/core/igIntListNoClean.h"
#include "dw4/core/igLocationTable.h"
#include "dw4/core/igMemory.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igResult.h"
#include "dw4/core/igSemaphore.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/core/igStringTable.h"

namespace Gap { namespace Core { class igEventData; } }
namespace Gap { namespace Core { class igMemory; } }

namespace Gap {
namespace Core {
/* Records what happens to memory, markers and notifications, each with its call stack, and answers questions about
 * the records. 9520 bytes. */
class igEventTracker : public igObject {
public:
    enum EventTrackerFlags { kActive = 1, kBusy = 2, kLocationsPrimed = 4, kCheckForDoubleDeletions = 8, kColorItems = 16 };
    enum EventType { kEventTypeAny, kMemoryAllocation, kMemoryDetach, kMemoryDeallocation, kMemoryRead, kMemoryWrite, kObjectAllocation, kObjectDetach, kObjectDeallocation, kObjectRead, kObjectWrite, kMemberRead, kMemberWrite, kMarker, kNotification, kCustom, kEventTypeLast = 32 };
    enum MarkerType { kMarkerTypeAny, kSceneStart, kSceneEnd, kInputStart, kInputEnd, kUpdateStart, kUpdateEnd, kTraverseStart, kTraverseEnd, kDrawStart, kDrawEnd, kFunctionStart, kFunctionEnd, kSectionStart, kSectionEnd, kRuntimeProfiler, kMarkerTypeUser, kMarkerTypeLast = 32 };
    enum NotificationType { kNotificationTypeAny, kInformational, kWarning, kError, kNotificationTypeUser, kNotificationTypeLast = 16 };
    enum NotificationCode { kNotificationCodeAny, kNotificationCodeUser = 32, kNotificationCodeLast = 64 };
    enum FieldPresentFlag { kHasMemoryFields = 1, kHasGroupOffset = 2, kHasAnnotationOffset = 4, kHasSourceFileOffset = 8, kHasPoolName = 16, kHasCallStackOffset = 32, kHasClassNameOffset = 64, kHasMemberNameOffset = 128, kHasTagOffset = 256, kHasMarkerType = 512, kHasMarkerIndex = 1024, kHasMarkerLabel = 2048, kHasNotificationType = 4096, kHasNotificationCode = 8192, kHasNotificationMessage = 16384, kHasArguments = 32768 };
    igSmartPointer<igSemaphore> _lock;             /* +8 */
    int _flags;                                    /* +12 */
    unsigned int _eventTypeFilterFlags;            /* +16 */
    unsigned int _memoryFieldFilterFlags;          /* +20 */
    unsigned int _markerTypeFilterFlags;           /* +24 */
    unsigned int _notificationTypeFilterFlags;     /* +28 */
    unsigned int _notificationCodeFilterFlags;     /* +32 */
    int _capacity;                                 /* +36 */
    int _count;                                    /* +40 */
    int _detachAllocationsCounter;                 /* +44 */
    igSmartPointer<igStringTable> _names;          /* +48 */
    igSmartPointer<igStringTable> _groups;         /* +52 */
    igSmartPointer<igStringTable> _classNames;     /* +56 */
    igSmartPointer<igStringTable> _memberNames;    /* +60 */
    igSmartPointer<igStringTable> _annotations;    /* +64 */
    igSmartPointer<igStringTable> _sourceFileNames; /* +68 */
    igSmartPointer<igCallStackTable> _callStacks;  /* +72 */
    igSmartPointer<igLocationTable> _locations;    /* +76 */
    igSmartPointer<igCharListNoClean> _eventRecords; /* +80 */
    igSmartPointer<igIntListNoClean> _hashIndex;   /* +84 */
    unsigned int _codeReferenceAddress;            /* +88 */
    igSmartPointer<igCallStackTracer> _callStackTracer; /* +92 */
    int _eventFormatOffsets[32];                   /* +96 */
    const char *_defaultMemoryEventFormat;         /* +224 */
    int _eventTypeNameOffsets[32];                 /* +228 */
    int _markerTypeNameOffsets[32];                /* +356 */
    int _notificationTypeNameOffsets[16];          /* +484 */
    int _notificationCodeNameOffsets[64];          /* +548 */
    char _formatBuffer[8196];                      /* +804 */
    char _eventTag[256];                           /* +9000 */
    int _eventTagOffset;                           /* +9256 */
    char _eventClassName[256];                     /* +9260 */
    int _eventClassNameOffset;                     /* +9516 */
    IG_OBJECT_DEFINE(igEventTracker)
    static igMetaEnum *getEventTypeMetaEnum();
    static igMetaEnum *getMarkerTypeMetaEnum();
    static igMetaEnum *getNotificationTypeMetaEnum();
    static igMetaEnum *getNotificationCodeMetaEnum();
private:
    static igMetaEnum *EventType_Meta;
    static igMetaEnum *MarkerType_Meta;
    static igMetaEnum *NotificationType_Meta;
    static igMetaEnum *NotificationCode_Meta;
    static igMetaField *k_lock;
protected:
    static igMetaField *k_flags;
public:
    static igMetaField *k_eventTypeFilterFlags;
    static igMetaField *k_memoryFieldFilterFlags;
    static igMetaField *k_markerTypeFilterFlags;
    static igMetaField *k_notificationTypeFilterFlags;
    static igMetaField *k_notificationCodeFilterFlags;
    static igMetaField *k_capacity;
    static igMetaField *k_count;
    static igMetaField *k_detachAllocationsCounter;
    static igMetaField *k_names;
    static igMetaField *k_groups;
    static igMetaField *k_classNames;
    static igMetaField *k_memberNames;
    static igMetaField *k_annotations;
    static igMetaField *k_sourceFileNames;
    static igMetaField *k_callStacks;
    static igMetaField *k_locations;
    static igMetaField *k_eventRecords;
    static igMetaField *k_hashIndex;
    static igMetaField *k_codeReferenceAddress;
    static igMetaField *k_callStackTracer;
    static igMetaField *k_eventFormatOffsets;
    static igMetaField *k_defaultMemoryEventFormat;
    static igMetaField *k_eventTypeNameOffsets;
    static igMetaField *k_markerTypeNameOffsets;
    static igMetaField *k_notificationTypeNameOffsets;
    static igMetaField *k_notificationCodeNameOffsets;
    static igMetaField *k_formatBuffer;
    static igMetaField *k_eventTag;
    static igMetaField *k_eventTagOffset;
    static igMetaField *k_eventClassName;
    static igMetaField *k_eventClassNameOffset;
    inline igStringTable *getClassNames() const { return _classNames; }
    static int kLargestRecordSize;
    static int kMaxCallStackDepth;
    static const char *kDefaultMemoryEventReportFormat;
    static const char *kDefaultMarkerEventReportFormat;
    static const char *kDefaultNotificationEventReportFormat;
    static const char *kDefaultCustomEventReportFormat;
    static const char *kEventTrackerObjectName;
    static const char *eventTypeNames[kEventTypeLast];
    static const char *markerTypeNames[kMarkerTypeLast];
    static const char *notificationTypeNames[kNotificationTypeLast];
    static const char *notificationCodeNames[kNotificationCodeLast];
    void setCapacity(int capacity);
    int getCount();
    inline const char *getEventTag() { return _eventTag; }
    void setEventTag(const char *tag);
    inline const char *getEventClassName() { return _eventClassName; }
    void setEventClassName(const char *className);
    virtual void activate();
    virtual void deactivate();
    virtual void reset();
    inline bool isBusy() const { return _flags & kBusy ? true : false; }
    inline void setBusy(bool state) { _flags = (state ? _flags | kBusy : _flags & ~kBusy); }
    inline bool isLocationsPrimed() const { return _flags & kLocationsPrimed ? true : false; }
    inline void setLocationsPrimed(bool state) { _flags = (state ? _flags | kLocationsPrimed : _flags & ~kLocationsPrimed); }
    inline bool isCheckForDoubleDeletions() const { return _flags & kCheckForDoubleDeletions ? true : false; }
    inline void setColorItems(bool state) { _flags = (state ? _flags | kColorItems : _flags & ~kColorItems); }
    void enableLock(bool enable);
    inline bool isEventTypeFilterFlag(EventType type) const { return _eventTypeFilterFlags & (1 << (unsigned int)type) ? true : false; }
    inline void setMemoryFieldFilterFlags(unsigned int flags) { _memoryFieldFilterFlags = flags; }
    inline bool isMemoryFieldFilterFlag(unsigned int mask) const { return (_memoryFieldFilterFlags & mask) ? true : false; }
    inline bool isMarkerTypeFilterFlag(MarkerType type) const { return _markerTypeFilterFlags & (1 << (unsigned int)type) ? true : false; }
    inline bool isNotificationTypeFilterFlag(NotificationType type) const { return _notificationTypeFilterFlags & (1 << (unsigned int)type) ? true : false; }
    inline bool isNotificationCodeFilterFlag(NotificationCode code) const { return _notificationTypeFilterFlags & (1 << (unsigned int)code) ? true : false; }
    inline bool isDetachAllocations() const { return _detachAllocationsCounter ? true : false; }
    inline void setDetachAllocations(bool state) { _detachAllocationsCounter += (state ? 1 : -1); }
    virtual int recordEvent(igEventData *eventData, int stackFramesToSkip);
    virtual igResult getEvent(int offset, igEventData *eventData) const;
    virtual igResult getEventType(int offset, EventType &eventType) const;
    virtual igResult getMemoryEventAddress(int offset, igMemory *&address) const;
    virtual igResult getMemoryEventSize(int offset, int &size) const;
    virtual int findMemoryEvent(igMemory *address) const;
    virtual void getEventStatistics(int startIndex, int endIndex, unsigned int &totalEventCount, unsigned int *perEventCounts, unsigned int &leakCount, unsigned int &allocationSizeSum, unsigned int &deallocationSizeSum, unsigned int &outstandingSizeSum, unsigned int &outstandingSizeAtHighest, unsigned int &largestAllocationSize, unsigned int &outstandingSizeAtMarker0, MarkerType markerType0, int markerIndex0, unsigned int &outstandingSizeAtMarker1, MarkerType markerType1, int markerIndex1);
    virtual void getObjectStatistics(int startIndex, int endIndex, const char *className, unsigned int &allocationCount, unsigned int &deallocationCount, unsigned int &allocationSum, unsigned int &deallocationSum);
    virtual int nextRecordOffset(int offset) const;
    virtual int getOutstandingAllocationCount() const;
    virtual int nextOutstandingAllocationOffset(int &index) const;
    virtual void forceDeallocationEvent(const char *subString);
    virtual char *formatEvent(igEventData *eventData, char *buffer, int maxLen);
    const char *getEventFormat(EventType type);
    const char *getEventTypeName(EventType type);
    const char *getMarkerTypeName(MarkerType type);
    const char *getNotificationTypeName(NotificationType type);
    const char *getNotificationCodeName(int code);
    virtual igResult ConvertAddressToString(igCodeAddress address, const char *format, char *output, int maxLength);
    virtual igResult ConvertAddressToComponents(igCodeAddress address, char *symbolName, int symbolNameMaxLen, int &symbolOffset, char *sourceFileName, int sourceFileNameMaxLen, int &sourceLine);
    virtual void printEvent(int offset);
    virtual void printAllEvents();
    virtual void printOutstandingAllocations();
    virtual igResult writeToFile(const char *fileName);
    virtual void primeLocationTable();
    virtual void preExitSetup();
    virtual void inExitSetup();
    virtual void userResetFields(bool resetPersistent);
protected:
    virtual int hashMemoryEvent(igMemory *address) const;
public:
    virtual void addHashMemoryEvent(igMemory *address, int offset);
    virtual void rehash(int size);
};
}
}

#endif
