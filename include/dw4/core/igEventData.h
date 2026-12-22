#ifndef DW4_CORE_IGEVENTDATA_H
#define DW4_CORE_IGEVENTDATA_H

#include "dw4/core/igMemory.h"
#include "dw4/core/igEventTracker.h"

namespace Gap {
namespace Core {

const int kEventDataTypeBits = 2;
const int kEventDataTypeBitMask = 0x3;
const int kEventDataMaxArgs = 16;

/* What igRuntimeProfiler records with an event, as its first three arguments. */
struct igRuntimeProfilerData {
    unsigned int _uiTimeStamp;
    unsigned int _uiID;
    unsigned int _uiUserData;
};

/* One event on its way into an igEventTracker or out of it (alchemy-kit_202309 igCore/igEventTracker.h). The descriptor
 * holds the type of each argument, two bits apiece. */
class igEventData {
public:
    static void operator delete(void *p) { igMemory::operator delete(p); }

    enum EventArgType { kNoArg, kInteger, kUnsignedInteger, kString };

    igEventData();
    igEventData(const igEventData &other);
    igEventData(igEventTracker::EventType eventType, igMemory *address, int size, int alignment, const char *group = 0,
                const char *className = 0, const char *memberName = 0, const char *annotation = 0, const char *sourceFile = 0,
                unsigned int line = 0, const char *poolName = 0);
    igEventData(igEventTracker::MarkerType markerType, int markerIndex = 0, const char *markerLabel = 0, const char *group = 0,
                const char *className = 0, const char *memberName = 0, const char *annotation = 0, const char *sourceFile = 0,
                unsigned int line = 0);
    ~igEventData();
    void reset();

    igEventTracker::EventType getEventType() const { return _eventType; }
    void setEventType(igEventTracker::EventType eventType) { _eventType = eventType; }
    int getOrdinal() const { return _ordinal; }
    void setOrdinal(int ordinal) { _ordinal = ordinal; }
    igMemory *getAddress() const { return _address; }
    void setAddress(igMemory *value) { _address = value; }
    int getSize() const { return _size; }
    void setSize(int value) { _size = value; }
    int getAlignment() const { return _alignment; }
    void setAlignment(int value) { _alignment = value; }
    igEventTracker::MarkerType getMarkerType() const { return _markerType; }
    void setMarkerType(igEventTracker::MarkerType markerType) { _markerType = markerType; }
    int getMarkerIndex() const { return _markerIndex; }
    void setMarkerIndex(int value) { _markerIndex = value; }
    const char *getMarkerLabel() const { return _markerLabel; }
    void setMarkerLabel(const char *value) { _markerLabel = value; }
    igEventTracker::NotificationType getNotificationType() const { return _notificationType; }
    void setNotificationType(igEventTracker::NotificationType value) { _notificationType = value; }
    igEventTracker::NotificationCode getNotificationCode() const { return _notificationCode; }
    void setNotificationCode(igEventTracker::NotificationCode value) { _notificationCode = value; }
    const char *getNotificationMessage() const { return _notificationMessage; }
    void setNotificationMessage(const char *value) { _notificationMessage = value; }
    const char *getGroup() const { return _group; }
    void setGroup(const char *value) { _group = value; }
    const char *getClassName() const { return _className; }
    void setClassName(const char *value) { _className = value; }
    const char *getMemberName() const { return _memberName; }
    void setMemberName(const char *value) { _memberName = value; }
    const char *getAnnotation() const { return _annotation; }
    void setAnnotation(const char *value) { _annotation = value; }
    const char *getTag() const { return _tag; }
    void setTag(const char *value) { _tag = value; }
    const char *getPoolName() const { return _poolName; }
    void setPoolName(const char *value) { _poolName = value; }
    const char *getSourceFile() const { return _sourceFile; }
    void setSourceFile(const char *value) { _sourceFile = value; }
    unsigned int getLine() const { return _line; }
    void setLine(unsigned int value) { _line = value; }
    igCallStack getCallStack() const { return _callStack; }
    void setCallStack(igCallStack value) { _callStack = value; }
    unsigned int getDescriptor() const { return _descriptor; }
    void setDescriptor(unsigned int descriptor) { _descriptor = descriptor; }

    int getCount() const;
    EventArgType getType(int index) const;
    int getInteger(int index) const;
    void setInteger(int index, int value);
    unsigned int getUnsignedInteger(int index) const;
    void setUnsignedInteger(int index, unsigned int value);
    const char *getString(int index) const;
    void setString(int index, const char *value);
    void getRuntimeProfilerData(int index, igRuntimeProfilerData *data);

protected:
    igEventTracker::EventType _eventType;
    int _ordinal;
    igMemory *_address;
    int _size;
    int _alignment;
    igEventTracker::MarkerType _markerType;
    int _markerIndex;
    const char *_markerLabel;
    igEventTracker::NotificationType _notificationType;
    igEventTracker::NotificationCode _notificationCode;
    const char *_notificationMessage;
    const char *_group;
    const char *_className;
    const char *_memberName;
    const char *_annotation;
    const char *_tag;
    const char *_poolName;
    const char *_sourceFile;
    unsigned int _line;
    igCallStack _callStack;
    unsigned int _descriptor;
    union {
        int _integerValue;
        unsigned int _unsignedIntegerValue;
        const char *_string;
    } _arguments[kEventDataMaxArgs];
};
}
}

#endif
