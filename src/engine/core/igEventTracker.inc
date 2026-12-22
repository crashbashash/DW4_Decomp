/* Its address, recorded when a tracker is activated, tells how far the program was moved since it was linked. */
static void codeReference()
{
}

namespace Gap {
namespace Core {
int igEventTracker::kLargestRecordSize = 64;
int igEventTracker::kMaxCallStackDepth = 18;
const char *igEventTracker::kDefaultMemoryEventReportFormat = "ka(s)[i]: p(l)r', %s'";
const char *igEventTracker::kDefaultMarkerEventReportFormat = "k[i] u v w j ";
const char *igEventTracker::kDefaultNotificationEventReportFormat = "p(l)[i]: x: y - zc^s+o'0x%x' : f(l)^'\n    %s'";
const char *igEventTracker::kDefaultCustomEventReportFormat = "k[i] t d";
const char *igEventTracker::kEventTrackerObjectName = "MemoryData";

const char *igEventTracker::eventTypeNames[kEventTypeLast] = {
    "kEventTypeAny", "kMemoryAllocation", "kMemoryDetach", "kMemoryDeallocation", "kMemoryRead", "kMemoryWrite",
    "kObjectAllocation", "kObjectDetach", "kObjectDeallocation", "kObjectRead", "kObjectWrite", "kMemberRead",
    "kMemberWrite", "kMarker", "kNotification", "kCustom", "kCustom", "kCustom", "kCustom", "kCustom", "kCustom",
    "kCustom", "kCustom", "kCustom", "kCustom", "kCustom", "kCustom", "kCustom", "kCustom", "kCustom", "kCustom",
    "kCustom"
};

const char *igEventTracker::markerTypeNames[kMarkerTypeLast] = {
    "kMarkerTypeAny", "kSceneStart", "kSceneEnd", "kInputStart", "kInputEnd", "kUpdateStart", "kUpdateEnd",
    "kTraverseStart", "kTraverseEnd", "kDrawStart", "kDrawEnd", "kFunctionStart", "kFunctionEnd", "kSectionStart",
    "kSectionEnd", "kRuntimeProfiler", "kMarkerTypeUser", "kMarkerTypeUser", "kMarkerTypeUser", "kMarkerTypeUser",
    "kMarkerTypeUser", "kMarkerTypeUser", "kMarkerTypeUser", "kMarkerTypeUser", "kMarkerTypeUser", "kMarkerTypeUser",
    "kMarkerTypeUser", "kMarkerTypeUser", "kMarkerTypeUser", "kMarkerTypeUser", "kMarkerTypeUser", "kMarkerTypeUser"
};

const char *igEventTracker::notificationTypeNames[kNotificationTypeLast] = {
    "", "Informational", "Warning", "Error", "kNotificationTypeUser", "kNotificationTypeUser",
    "kNotificationTypeUser", "kNotificationTypeUser", "kNotificationTypeUser", "kNotificationTypeUser",
    "kNotificationTypeUser", "kNotificationTypeUser", "kNotificationTypeUser", "kNotificationTypeUser",
    "kNotificationTypeUser", "kNotificationTypeUser"
};

const char *igEventTracker::notificationCodeNames[kNotificationCodeLast] = {
    "kNotificationCodeAny", "kNotificationReserved", "kNotificationReserved", "kNotificationReserved",
    "kNotificationReserved", "kNotificationReserved", "kNotificationReserved", "kNotificationReserved",
    "kNotificationReserved", "kNotificationReserved", "kNotificationReserved", "kNotificationReserved",
    "kNotificationReserved", "kNotificationReserved", "kNotificationReserved", "kNotificationReserved",
    "kNotificationReserved", "kNotificationReserved", "kNotificationReserved", "kNotificationReserved",
    "kNotificationReserved", "kNotificationReserved", "kNotificationReserved", "kNotificationReserved",
    "kNotificationReserved", "kNotificationReserved", "kNotificationReserved", "kNotificationReserved",
    "kNotificationReserved", "kNotificationReserved", "kNotificationReserved", "kNotificationReserved",
    "kNotificationCodeUser", "kNotificationCodeUser", "kNotificationCodeUser", "kNotificationCodeUser",
    "kNotificationCodeUser", "kNotificationCodeUser", "kNotificationCodeUser", "kNotificationCodeUser",
    "kNotificationCodeUser", "kNotificationCodeUser", "kNotificationCodeUser", "kNotificationCodeUser",
    "kNotificationCodeUser", "kNotificationCodeUser", "kNotificationCodeUser", "kNotificationCodeUser",
    "kNotificationCodeUser", "kNotificationCodeUser", "kNotificationCodeUser", "kNotificationCodeUser",
    "kNotificationCodeUser", "kNotificationCodeUser", "kNotificationCodeUser", "kNotificationCodeUser",
    "kNotificationCodeUser", "kNotificationCodeUser", "kNotificationCodeUser", "kNotificationCodeUser",
    "kNotificationCodeUser", "kNotificationCodeUser", "kNotificationCodeUser", "kNotificationCodeUser"
};

void igEventTracker::enableLock(bool enable)
{
    if (enable) {
        if (_lock == 0) {
            igSmartPointer<igSemaphore> lock = igSemaphore::_instantiateRefFromPool(getMemoryPool());
            lock->activate();
            _lock = lock;
        }
    } else {
        if (_lock != 0) {
            igSmartPointer<igSemaphore> lock(_lock);
            _lock = 0;
            if (lock != 0) {
                lock->deactivate();
            }
        }
    }
}

void igEventTracker::setCapacity(int capacity)
{
    _capacity = capacity;
}

int igEventTracker::getCount()
{
    return _count;
}

void igEventTracker::setEventTag(const char *tag)
{
    igScopeLock guard(_lock);
    if (isBusy()) {
        return;
    }
    setBusy(true);
    if (tag != 0) {
        strncpy(_eventTag, tag, sizeof(_eventTag) - 1);
    } else {
        _eventTag[0] = 0;
    }
    if (_eventTag[0] != 0) {
        _eventTagOffset = _groups->appendUnique(_eventTag);
    } else {
        _eventTagOffset = -1;
    }
    setBusy(false);
}

void igEventTracker::setEventClassName(const char *className)
{
    igScopeLock guard(_lock);
    if (isBusy()) {
        return;
    }
    setBusy(true);
    if (className != 0) {
        strncpy(_eventClassName, className, sizeof(_eventClassName) - 1);
    } else {
        _eventClassName[0] = 0;
    }
    if (_eventClassName[0] != 0) {
        _eventClassNameOffset = _classNames->appendUnique(_eventClassName);
    } else {
        _eventClassNameOffset = -1;
    }
    setBusy(false);
}

/* Makes room for the tables and starts recording. Each table gets a first size (characters for the text tables) and the
 * size of its hash table. A bug of the original: the source file names are set up twice, here and in deactivate and
 * reset, and the member names never. */
void igEventTracker::activate()
{
    _groups->setCapacity(0x100);
    _groups->setHashCapacity(0x20);
    _groups->activate();
    _classNames->setCapacity(0x1000);
    _classNames->setHashCapacity(0x100);
    _classNames->activate();
    _sourceFileNames->setCapacity(0x200);
    _sourceFileNames->setHashCapacity(0x20);
    _sourceFileNames->activate();
    _annotations->setCapacity(0x10000);
    _annotations->setHashCapacity(0x1000);
    _annotations->activate();
    _sourceFileNames->setCapacity(0x2000);
    _sourceFileNames->setHashCapacity(0x100);
    _sourceFileNames->activate();
    _callStacks->setCapacity(0x10000);
    _callStacks->setHashCapacity(0x1000);
    _callStacks->activate();
    if (_callStackTracer->supportsSymbols()) {
        _locations->setCapacity(0x4000);
        _locations->setHashCapacity(0x4000);
        _locations->activate();
    }
    _eventRecords->setCapacity(_capacity * 20); /* bytes: 20 for each event */
    rehash(_capacity * 2);
    codeReference();
    _codeReferenceAddress = (unsigned int)codeReference;
    enableLock(true);
}

void igEventTracker::deactivate()
{
    if (!isBusy()) {
        setBusy(true);
        _groups->deactivate();
        _classNames->deactivate();
        _sourceFileNames->deactivate();
        _annotations->deactivate();
        _sourceFileNames->deactivate();
        _callStacks->deactivate();
        if (_callStackTracer->supportsSymbols()) {
            _locations->deactivate();
        }
        _eventRecords->setCount(0);
        _eventRecords->setCapacity(0);
        enableLock(false);
        setBusy(false);
    }
}

void igEventTracker::reset()
{
    igScopeLock guard(_lock);
    _count = 0;
    _groups->reset();
    _classNames->reset();
    _sourceFileNames->reset();
    _annotations->reset();
    _sourceFileNames->reset();
    _callStacks->reset();
    _eventRecords->setCount(0);
    rehash(_hashIndex->getCapacity());
}
}
}

/* The value seven bits at a time, low bits first; bit 7 marks a byte that is not the last. */
static inline void writeUnsignedValue(char *&cursor, unsigned int value)
{
    do {
        *cursor = value & 0x7F;
        value >>= 7;
        if (value != 0) {
            *cursor |= 0x80;
        }
        cursor++;
    } while (value != 0);
}

/* As writeUnsignedValue, ending when the rest is all sign bits; bit 6 of the last byte is the sign, so
 * a byte of pure sign is added when the last data byte's bit 6 disagrees. */
static inline void writeSignedValue(char *&cursor, int value)
{
    char *next = cursor;
    int sign;
    char signBit;
    if (value < 0) {
        sign = -1;
        signBit = 0x40;
    } else {
        sign = 0;
        signBit = 0;
    }
    for (;;) {
        *next = value & 0x7F;
        value >>= 7;
        if (value == sign) {
            if ((*next & 0x40) != signBit) {
                *next |= 0x80;
                next++;
                *next = sign & 0x7F;
            }
            break;
        }
        *next |= 0x80;
        next++;
    }
    cursor = next + 1;
}

static inline void writeUnsignedShort(char *&cursor, unsigned int value)
{
    *cursor++ = value;
    *cursor++ = value >> 8;
}

static inline void writeUnsignedInteger(char *&cursor, unsigned int value)
{
    writeUnsignedShort(cursor, value);
    writeUnsignedShort(cursor, value >> 16);
}

namespace Gap {
namespace Core {
/* The event's own format for a field, else the usual one. */
static inline const char *formatOr(const char *spec, const char *usual)
{
    return spec[0] != 0 ? spec : usual;
}

/* Appends an event to the record list: its type, a length byte, the flags of the fields that follow, then those
 * fields; strings go to the string tables and are stored as offsets. Returns the event's offset, or -1 when its type
 * is filtered out or the tracker is already recording. */
int igEventTracker::recordEvent(igEventData *eventData, int stackFramesToSkip)
{
    unsigned int flags;
    int group;
    int className;
    int memberName;
    int annotation;
    int sourceFile;
    int poolName;
    int callStack;
    int index;
    igEventData::EventArgType type;
    int offset;
    char *cursor;
    if (!isEventTypeFilterFlag(eventData->getEventType())) {
        return -1;
    }
    switch (eventData->getEventType()) {
    case kEventTypeAny:
    case kMemoryAllocation:
    case kMemoryDetach:
    case kMemoryDeallocation:
    case kMemoryRead:
    case kMemoryWrite:
    case kObjectAllocation:
    case kObjectDetach:
    case kObjectDeallocation:
    case kObjectRead:
    case kObjectWrite:
    case kMemberRead:
    case kMemberWrite:
        break;
    case kMarker:
        if (!isMarkerTypeFilterFlag(eventData->getMarkerType())) {
            return -1;
        }
        break;
    case kNotification:
        if (!isNotificationTypeFilterFlag(eventData->getNotificationType())) {
            return -1;
        }
        if (!isNotificationCodeFilterFlag(eventData->getNotificationCode())) {
            return -1;
        }
        break;
    case kCustom:
        break;
    }
    {
        igScopeLock guard(_lock);
        char buffer[32];
        if (isBusy()) {
            return -1;
        }
        setBusy(true);
        group = -1;
        flags = 0;
        className = -1;
        memberName = -1;
        annotation = -1;
        callStack = -1;
        cursor = buffer;
        index = 0;
        sourceFile = -1;
        poolName = -1;
        offset = _eventRecords->getCount();
        writeUnsignedValue(cursor, eventData->getEventType());
        if (isMemoryFieldFilterFlag(kHasGroupOffset)) {
            if (eventData->getGroup() != 0 && *eventData->getGroup() != 0) {
                group = _groups->appendUnique(eventData->getGroup());
            }
        }
        if (isMemoryFieldFilterFlag(kHasClassNameOffset)) {
            if (eventData->getClassName() != 0 && *eventData->getClassName() != 0) {
                className = _classNames->appendUnique(eventData->getClassName());
            } else {
                className = _eventClassNameOffset;
            }
        }
        if (isMemoryFieldFilterFlag(kHasMemberNameOffset)) {
            if (eventData->getMemberName() != 0 && *eventData->getMemberName() != 0) {
                memberName = _memberNames->appendUnique(eventData->getMemberName());
            }
        }
        if (isMemoryFieldFilterFlag(kHasAnnotationOffset)) {
            if (eventData->getAnnotation() != 0 && *eventData->getAnnotation() != 0) {
                annotation = _annotations->appendUnique(eventData->getAnnotation());
            }
        }
        if (isMemoryFieldFilterFlag(kHasSourceFileOffset)) {
            if (eventData->getSourceFile() != 0 && *eventData->getSourceFile() != 0) {
                sourceFile = _sourceFileNames->appendUnique(eventData->getSourceFile());
            }
        }
        if (isMemoryFieldFilterFlag(kHasPoolName)) {
            if (eventData->getPoolName() != 0 && *eventData->getPoolName() != 0) {
                poolName = _groups->appendUnique(eventData->getPoolName());
            }
        }
        if (isMemoryFieldFilterFlag(kHasCallStackOffset)) {
            if (stackFramesToSkip != -1) {
                igCallStack frames = _callStackTracer->traceCallStack(kMaxCallStackDepth, stackFramesToSkip + 1);
                callStack = _callStacks->appendUnique(frames);
                if (callStack != -1) {
                    flags |= kHasCallStackOffset;
                }
            }
        }
        if (group != -1) flags |= kHasGroupOffset;
        if (className != -1) flags |= kHasClassNameOffset;
        if (memberName != -1) flags |= kHasMemberNameOffset;
        if (annotation != -1) flags |= kHasAnnotationOffset;
        if (isMemoryFieldFilterFlag(kHasTagOffset) && _eventTagOffset != -1) flags |= kHasTagOffset;
        if (sourceFile != -1 || eventData->getLine() != 0) flags |= kHasSourceFileOffset;
        if (poolName != -1) flags |= kHasPoolName;
        if (callStack != -1) flags |= kHasCallStackOffset;
        if (isMemoryFieldFilterFlag(kHasArguments) && eventData->getDescriptor() != 0) flags |= kHasArguments;
        switch (eventData->getEventType()) {
        case kEventTypeAny:
        case kMemoryAllocation:
        case kMemoryDetach:
        case kMemoryDeallocation:
        case kMemoryRead:
        case kMemoryWrite:
        case kObjectAllocation:
        case kObjectDetach:
        case kObjectDeallocation:
        case kObjectRead:
        case kObjectWrite:
        case kMemberRead:
        case kMemberWrite: {
            EventType previousType;
            int size;
            flags |= kHasMemoryFields;
            if (isCheckForDoubleDeletions() && eventData->getEventType() == kMemoryDeallocation) {
                int previous = findMemoryEvent(eventData->getAddress());
                if (previous != -1) {
                    if (getEventType(previous, previousType) == g_resultSuccess && previousType == kMemoryDeallocation) {
                        annotation = _annotations->appendUnique("Double-deletion");
                        flags |= kHasAnnotationOffset;
                    }
                }
            }
            cursor++;
            writeUnsignedValue(cursor, flags);
            writeUnsignedInteger(cursor, (unsigned int)eventData->getAddress());
            if ((size = eventData->getSize()) == 0 && (eventData->getEventType() == kMemoryDeallocation || eventData->getEventType() == kObjectDeallocation)) {
                int previous = findMemoryEvent(eventData->getAddress());
                if (previous != -1) {
                    getMemoryEventSize(previous, size);
                }
            }
            writeSignedValue(cursor, size);
            writeSignedValue(cursor, eventData->getAlignment());
            addHashMemoryEvent(eventData->getAddress(), offset);
            break;
        }
        case kMarker: {
            int name = -1;
            if (eventData->getMarkerType() != 0) flags |= kHasMarkerType;
            if (eventData->getMarkerIndex() != 0) flags |= kHasMarkerIndex;
            if (eventData->getMarkerLabel() != 0 && *eventData->getMarkerLabel() != 0) {
                name = _annotations->appendUnique(eventData->getMarkerLabel());
                if (name != -1) flags |= kHasMarkerLabel;
            }
            cursor++;
            writeUnsignedValue(cursor, flags);
            if (eventData->getMarkerType() != 0) writeUnsignedValue(cursor, eventData->getMarkerType());
            if (eventData->getMarkerIndex() != 0) writeSignedValue(cursor, eventData->getMarkerIndex());
            if (name != -1) writeSignedValue(cursor, name);
            break;
        }
        case kNotification: {
            int text = -1;
            if (eventData->getNotificationType() != 0) flags |= kHasNotificationType;
            if (eventData->getNotificationCode() != 0) flags |= kHasNotificationCode;
            if (eventData->getNotificationMessage() != 0 && *eventData->getNotificationMessage() != 0) {
                text = _annotations->appendUnique(eventData->getNotificationMessage());
                if (text != -1) flags |= kHasNotificationMessage;
            }
            cursor++;
            writeUnsignedValue(cursor, flags);
            if (eventData->getNotificationType() != 0) writeUnsignedValue(cursor, eventData->getNotificationType());
            if (eventData->getNotificationCode() != 0) writeSignedValue(cursor, eventData->getNotificationCode());
            if (text != -1) writeSignedValue(cursor, text);
            break;
        }
        case kCustom:
            cursor++;
            writeUnsignedValue(cursor, flags);
            break;
        default:
            cursor++;
            writeUnsignedValue(cursor, flags);
            break;
        }
        writeSignedValue(cursor, _count);
        if (group != -1) writeSignedValue(cursor, group);
        if (className != -1) writeSignedValue(cursor, className);
        if (memberName != -1) writeSignedValue(cursor, memberName);
        if (annotation != -1) writeSignedValue(cursor, annotation);
        if (isMemoryFieldFilterFlag(kHasTagOffset)) {
            if (_eventTagOffset != -1) writeSignedValue(cursor, _eventTagOffset);
        }
        if (sourceFile != -1) {
            writeSignedValue(cursor, sourceFile);
            writeUnsignedValue(cursor, eventData->getLine());
        }
        if (poolName != -1) writeSignedValue(cursor, poolName);
        if (callStack != -1) writeSignedValue(cursor, callStack);
        if (isMemoryFieldFilterFlag(kHasArguments)) {
            if (eventData->getDescriptor() != 0) {
                writeUnsignedValue(cursor, eventData->getDescriptor());
                do {
                    type = eventData->getType(index);
                    switch (type) {
                    case igEventData::kNoArg:
                        break;
                    case igEventData::kInteger:
                        writeSignedValue(cursor, eventData->getInteger(index));
                        break;
                    case igEventData::kUnsignedInteger:
                        writeUnsignedValue(cursor, eventData->getUnsignedInteger(index));
                        break;
                    case igEventData::kString: {
                        const char *string = eventData->getString(index);
                        if (string != 0 && *string != 0) {
                            int argument = _annotations->appendUnique(string);
                            if (argument != -1) writeSignedValue(cursor, argument);
                        }
                        break;
                    }
                    }
                    index++;
                } while (type != igEventData::kNoArg);
            }
        }
        int length = cursor - buffer;
        buffer[1] = (char)length - 2;
        if (_eventRecords->getCount() + length > _eventRecords->getCapacity()) {
            _eventRecords->setCapacity(_eventRecords->getCapacity() * 2);
        }
        _eventRecords->append(length, buffer);
        _count++;
        setBusy(false);
    }
    if (isDetachAllocations() && (eventData->getEventType() == kMemoryAllocation || eventData->getEventType() == kObjectAllocation)) {
        igEventData detach(*eventData);
        if (eventData->getEventType() == kMemoryAllocation) {
            detach.setEventType(kMemoryDetach);
        } else {
            detach.setEventType(kObjectDetach);
        }
        recordEvent(&detach, stackFramesToSkip + 1);
    }
    return offset;
}
}
}

/* An unaligned little-endian word. */
static inline void readUnsignedInteger(const char *&cursor, unsigned int &value)
{
    value = (unsigned char)cursor[0] | (((unsigned char)cursor[1] << 8) | (((unsigned char)cursor[3] << 24) | ((unsigned char)cursor[2] << 16)));
    cursor += 4;
}

static inline void readUnsignedValue(const char *&cursor, unsigned int &value)
{
    const char *next = cursor;
    int shift = 0;
    value = 0;
    for (;;) {
        value |= (*next & 0x7F) << shift;
        if ((*next++ & 0x80) == 0) {
            break;
        }
        shift += 7;
    }
    cursor = next;
}

/* What writeSignedValue wrote: it ends, like an unsigned value, on the first byte with bit 7 clear. When that byte's bit 6
 * is set the value is negative, and the bits above its top set bit are filled in. */
static inline void readSignedValue(const char *&cursor, int &value)
{
    const char *next = cursor;
    int shift = 0;
    value = 0;
    for (;;) {
        char byte = *next;
        value |= (byte & 0x7F) << shift;
        if ((byte & 0x80) == 0) {
            if (byte & 0x40) {
                int mask = 0x80000000;
                while ((value & mask) == 0) {
                    mask >>= 1;
                }
                value |= mask;
            }
            break;
        }
        next++;
        shift += 7;
    }
    cursor = next + 1;
}

namespace Gap {
namespace Core {
/* Reads the event stored at `offset`: its type, length and flags, then each field its flag says is present, then
 * the arguments. */
igResult igEventTracker::getEvent(int offset, igEventData *eventData) const
{
    igScopeLock guard(_lock);
    unsigned int flags;
    igEventData::EventArgType argType;
    unsigned int type;
    int value;
    unsigned int unsignedValue;
    if (offset < 0 || offset >= _eventRecords->getCount()) {
        return g_resultFailure;
    }
    const char *cursor = _eventRecords->getArray() + offset;
    int index = 0;
    eventData->reset();
    readUnsignedValue(cursor, type);
    eventData->setEventType((EventType)type);
    if (eventData->getEventType() >= kEventTypeLast) {
        return g_resultFailure;
    }
    if (*cursor > kLargestRecordSize) {
        return g_resultFailure;
    }
    cursor++;
    readUnsignedValue(cursor, flags);
    if (flags & kHasMemoryFields) {
        readUnsignedInteger(cursor, unsignedValue);
        eventData->setAddress((igMemory *)unsignedValue);
        readSignedValue(cursor, value);
        eventData->setSize(value);
        readSignedValue(cursor, value);
        eventData->setAlignment(value);
    }
    if (flags & kHasMarkerType) {
        readUnsignedValue(cursor, unsignedValue);
        eventData->setMarkerType((MarkerType)unsignedValue);
    }
    if (flags & kHasMarkerIndex) {
        readSignedValue(cursor, value);
        eventData->setMarkerIndex(value);
    }
    if (flags & kHasMarkerLabel) {
        readSignedValue(cursor, value);
        eventData->setMarkerLabel(_annotations->get(value));
    }
    if (flags & kHasNotificationType) {
        readUnsignedValue(cursor, unsignedValue);
        eventData->setNotificationType((NotificationType)unsignedValue);
    }
    if (flags & kHasNotificationCode) {
        readSignedValue(cursor, value);
        eventData->setNotificationCode((NotificationCode)value);
    }
    if (flags & kHasNotificationMessage) {
        readSignedValue(cursor, value);
        eventData->setNotificationMessage(_annotations->get(value));
    }
    readSignedValue(cursor, value);
    eventData->setOrdinal(value);
    if (flags & kHasGroupOffset) {
        readSignedValue(cursor, value);
        eventData->setGroup(_groups->get(value));
    }
    if (flags & kHasClassNameOffset) {
        readSignedValue(cursor, value);
        eventData->setClassName(_classNames->get(value));
    }
    if (flags & kHasMemberNameOffset) {
        readSignedValue(cursor, value);
        eventData->setMemberName(_memberNames->get(value));
    }
    if (flags & kHasAnnotationOffset) {
        readSignedValue(cursor, value);
        eventData->setAnnotation(_annotations->get(value));
    }
    if (flags & kHasTagOffset) {
        readSignedValue(cursor, value);
        eventData->setTag(_groups->get(value));
    }
    if (flags & kHasSourceFileOffset) {
        readSignedValue(cursor, value);
        eventData->setSourceFile(_sourceFileNames->get(value));
        readUnsignedValue(cursor, unsignedValue);
        eventData->setLine(unsignedValue);
    }
    if (flags & kHasPoolName) {
        readSignedValue(cursor, value);
        eventData->setPoolName(_groups->get(value));
    }
    if (flags & kHasCallStackOffset) {
        readSignedValue(cursor, value);
        eventData->setCallStack(_callStacks->get(value));
    }
    if (flags & kHasArguments) {
        readUnsignedValue(cursor, unsignedValue);
        eventData->setDescriptor(unsignedValue);
        do {
            argType = eventData->getType(index);
            switch (argType) {
            case igEventData::kNoArg:
                break;
            case igEventData::kInteger:
                readSignedValue(cursor, value);
                eventData->setInteger(index, value);
                break;
            case igEventData::kUnsignedInteger:
                readUnsignedValue(cursor, unsignedValue);
                eventData->setUnsignedInteger(index, unsignedValue);
                break;
            case igEventData::kString:
                readSignedValue(cursor, value);
                eventData->setString(index, _annotations->get(value));
                break;
            }
            index++;
        } while (argType != igEventData::kNoArg);
    }
    return g_resultSuccess;
}

igResult igEventTracker::getEventType(int offset, EventType &eventType) const
{
    const char *cursor = _eventRecords->getArray() + offset;
    unsigned int type;
    readUnsignedValue(cursor, type);
    eventType = (EventType)type;
    if (eventType >= kEventTypeLast) {
        return g_resultFailure;
    }
    return g_resultSuccess;
}

igResult igEventTracker::getMemoryEventAddress(int offset, igMemory *&address) const
{
    const char *cursor = _eventRecords->getArray() + offset;
    unsigned int type;
    readUnsignedValue(cursor, type);
    if ((int)type >= kEventTypeLast) {
        return g_resultFailure;
    }
    if (*cursor > kLargestRecordSize) {
        return g_resultFailure;
    }
    unsigned int flags;
    const char *fields = cursor + 1;
    readUnsignedValue(fields, flags);
    if (flags & kHasMemoryFields) {
        readUnsignedInteger(fields, (unsigned int &)address);
    } else {
        return g_resultFailure;
    }
    return g_resultSuccess;
}

/* The size in the record at `offset`; a failure when that is no event of memory. */
igResult igEventTracker::getMemoryEventSize(int offset, int &size) const
{
    const char *cursor = _eventRecords->getArray() + offset;
    unsigned int type;
    readUnsignedValue(cursor, type);
    if ((int)type >= kEventTypeLast) {
        return g_resultFailure;
    }
    if (*cursor > kLargestRecordSize) {
        return g_resultFailure;
    }
    unsigned int flags;
    const char *fields = cursor + 1;
    readUnsignedValue(fields, flags);
    if (flags & kHasMemoryFields) {
        igMemory *address;
        readUnsignedInteger(fields, (unsigned int &)address);
        readUnsignedValue(fields, (unsigned int &)size);
    } else {
        return g_resultFailure;
    }
    return g_resultSuccess;
}

/* Walks the events from `startIndex` to `endIndex` totalling memory: bytes allocated and freed, the net amount and
 * its peak, the largest allocation, and the net amount at the chosen occurrence of two markers (-1: the last one);
 * then counts the allocations in that range still outstanding. */
void igEventTracker::getEventStatistics(int startIndex, int endIndex, unsigned int &totalEventCount, unsigned int *perEventCounts,
                                        unsigned int &leakCount, unsigned int &allocationSizeSum,
                                        unsigned int &deallocationSizeSum, unsigned int &outstandingSizeSum,
                                        unsigned int &outstandingSizeAtHighest, unsigned int &largestAllocationSize,
                                        unsigned int &outstandingSizeAtMarker0, MarkerType markerType0, int markerIndex0,
                                        unsigned int &outstandingSizeAtMarker1, MarkerType markerType1, int markerIndex1)
{
    int i = 0;
    int offset = 0;
    igEventData eventData;
    int marker0Seen = -1;
    int marker1Seen = -1;
    int count = _hashIndex->getCount();
    if (endIndex == -1) {
        endIndex = _count - 1;
    }
    totalEventCount = 0;
    if (perEventCounts != 0) {
        memset(perEventCounts, 0, kEventTypeLast * sizeof(unsigned int));
    }
    leakCount = 0;
    allocationSizeSum = 0;
    deallocationSizeSum = 0;
    outstandingSizeSum = 0;
    outstandingSizeAtHighest = 0;
    largestAllocationSize = 0;
    outstandingSizeAtMarker0 = 0;
    outstandingSizeAtMarker1 = 0;
    for (; i < startIndex; i++) {
        offset = nextRecordOffset(offset);
    }
    do {
        if (getEvent(offset, &eventData) != g_resultSuccess) {
            break;
        }
        EventType eventType = eventData.getEventType();
        totalEventCount++;
        if (perEventCounts != 0 && eventType >= 0 && eventType < kEventTypeLast) {
            perEventCounts[eventType]++;
        }
        switch (eventType) {
        case kMemoryAllocation:
            allocationSizeSum += eventData.getSize();
            outstandingSizeSum = allocationSizeSum - deallocationSizeSum;
            if (outstandingSizeAtHighest < outstandingSizeSum) {
                outstandingSizeAtHighest = outstandingSizeSum;
            }
            if (largestAllocationSize < (unsigned int)eventData.getSize()) {
                largestAllocationSize = eventData.getSize();
            }
            break;
        case kMemoryDeallocation:
            deallocationSizeSum += eventData.getSize();
            outstandingSizeSum = allocationSizeSum - deallocationSizeSum;
            break;
        case kMarker:
            if (markerType0 == eventData.getMarkerType()) {
                marker0Seen++;
                if (marker0Seen == markerIndex0 || markerIndex0 == -1) {
                    outstandingSizeAtMarker0 = outstandingSizeSum;
                }
            }
            if (markerType1 == eventData.getMarkerType()) {
                marker1Seen++;
                if (marker1Seen == markerIndex1 || markerIndex1 == -1) {
                    outstandingSizeAtMarker1 = outstandingSizeSum;
                }
            }
            break;
        case kEventTypeAny:
        case kMemoryDetach:
        case kMemoryRead:
        case kMemoryWrite:
        case kObjectAllocation:
        case kObjectDetach:
        case kObjectDeallocation:
        case kObjectRead:
        case kObjectWrite:
        case kMemberRead:
        case kMemberWrite:
        case kNotification:
        case kCustom:
            break;
        }
        offset = nextRecordOffset(offset);
        i++;
    } while (i < endIndex && offset != -1);
    for (i = 0; i < count; i++) {
        offset = _hashIndex->get(i);
        if (offset != -1 && getEvent(offset, &eventData) != g_resultFailure) {
            if (eventData.getOrdinal() >= startIndex && eventData.getOrdinal() <= endIndex) {
                if (eventData.getEventType() != kMemoryDeallocation && eventData.getEventType() != kObjectDeallocation &&
                    eventData.getEventType() != kMemoryDetach && eventData.getEventType() != kObjectDetach) {
                    leakCount++;
                }
            }
        }
    }
}

void igEventTracker::getObjectStatistics(int startIndex, int endIndex, const char *className, unsigned int &allocationCount,
                                         unsigned int &deallocationCount, unsigned int &allocationSum,
                                         unsigned int &deallocationSum)
{
    int i = 0;
    int offset = 0;
    igEventData eventData;
    if (endIndex == -1) {
        endIndex = _count - 1;
    }
    allocationCount = 0;
    deallocationCount = 0;
    allocationSum = 0;
    deallocationSum = 0;
    for (; i < startIndex; i++) {
        offset = nextRecordOffset(offset);
    }
    do {
        if (getEvent(offset, &eventData) != g_resultSuccess) {
            break;
        }
        if (eventData.getClassName() != 0 && *eventData.getClassName() != 0 &&
            strcmp(eventData.getClassName(), className) == 0) {
            switch (eventData.getEventType()) {
            case kObjectAllocation:
                allocationCount++;
                allocationSum += eventData.getSize();
                break;
            case kObjectDeallocation:
                deallocationCount++;
                deallocationSum += eventData.getSize();
                break;
            }
        }
        offset = nextRecordOffset(offset);
        i++;
    } while (i < endIndex && offset != -1);
}

/* The offset of the last event for the block at `address`, or -1. */
int igEventTracker::findMemoryEvent(igMemory *address) const
{
    int index = hashMemoryEvent(address);
    int offset;
    int size = _hashIndex->getCount();
    int tries = 0;
    igMemory *eventAddress;
    for (;;) {
        offset = _hashIndex->get(index);
        if (offset == -1) {
            return -1;
        }
        getMemoryEventAddress(offset, eventAddress);
        if (eventAddress == address) {
            return offset;
        }
        index++;
        if (index >= size) {
            index = 0;
        }
        tries++;
        if (tries >= size) {
            return -1;
        }
    }
}

int igEventTracker::nextRecordOffset(int offset) const
{
    int size = _eventRecords->getCount();
    if (size < offset) {
        return -1;
    }
    const char *cursor = _eventRecords->getArray() + offset;
    if ((unsigned int)*cursor++ >= kEventTypeLast) {
        return -1;
    }
    int length = *cursor;
    if (kLargestRecordSize < length) {
        return -1;
    }
    offset += length + 2;
    if (offset >= size) {
        offset = -1;
    }
    return offset;
}

int igEventTracker::getOutstandingAllocationCount() const
{
    igScopeLock guard(_lock);
    int i;
    int count = _hashIndex->getCount();
    igEventData eventData;
    int outstanding = 0;
    for (i = 0; i < count; i++) {
        int offset = _hashIndex->get(i);
        if (offset != -1 && getEvent(offset, &eventData) != g_resultFailure) {
            if (eventData.getEventType() != kMemoryDeallocation && eventData.getEventType() != kObjectDeallocation &&
                eventData.getEventType() != kMemoryDetach && eventData.getEventType() != kObjectDetach) {
                outstanding++;
            }
        }
    }
    return outstanding;
}

int igEventTracker::nextOutstandingAllocationOffset(int &index) const
{
    igScopeLock guard(_lock);
    int count = _hashIndex->getCount();
    igEventData eventData;
    for (; index < count; index++) {
        int offset = _hashIndex->get(index);
        if (offset != -1 && getEvent(offset, &eventData) != g_resultFailure) {
            if (eventData.getEventType() != kMemoryDeallocation && eventData.getEventType() != kObjectDeallocation &&
                eventData.getEventType() != kMemoryDetach && eventData.getEventType() != kObjectDetach) {
                index++;
                return offset;
            }
        }
    }
    return -1;
}

/* Marks as freed every allocation still recorded whose call stack, below `main`, passes through a function whose name
 * contains `subString`. */
void igEventTracker::forceDeallocationEvent(const char *subString)
{
    igScopeLock guard(_lock);
    int count = _hashIndex->getCount();
    igEventData eventData;
    char symbolName[256];
    int symbolOffset;
    int sourceLine;
    if (!_callStackTracer->supportsSymbols()) {
        return;
    }
    for (int i = 0; i < count; i++) {
        int offset = _hashIndex->get(i);
        if (offset != -1 && getEvent(offset, &eventData) != g_resultFailure &&
            eventData.getEventType() != kMemoryDeallocation) {
            if (eventData.getCallStack() == 0) {
                continue;
            }
            while (*eventData.getCallStack() != 0) {
                ConvertAddressToComponents(*eventData.getCallStack(), symbolName, sizeof(symbolName) - 1, symbolOffset, 0, 0, sourceLine);
                if (strcmp(symbolName, "main") == 0) {
                    break;
                }
                if (strstr(symbolName, subString) != 0) {
                    eventData.setEventType(kMemoryDeallocation);
                    eventData.setSourceFile(0);
                    eventData.setLine(0);
                    recordEvent(&eventData, -1);
                }
                eventData.setCallStack(eventData.getCallStack() + 1);
            }
        }
    }
}

int igEventTracker::hashMemoryEvent(igMemory *address) const
{
    unsigned int size = _hashIndex->getCount();
    if (size != 0) {
        return (unsigned int)address % size;
    }
    return 0;
}

void igEventTracker::addHashMemoryEvent(igMemory *address, int offset)
{
    int index;
    int tries;
    int size;
    int maxTries;
    igMemory *eventAddress;
restart:
    size = _hashIndex->getCount();
    maxTries = size / 2;
    tries = 0;
    if (size) {
        index = hashMemoryEvent(address);
        for (;;) {
            int entry = _hashIndex->get(index);
            if (entry == -1) {
                _hashIndex->set(index, offset);
                break;
            }
            getMemoryEventAddress(entry, eventAddress);
            if (eventAddress == address) {
                _hashIndex->set(index, offset);
                break;
            }
            index++;
            if (index >= size) {
                index = 0;
            }
            tries++;
            if (tries >= maxTries) {
                rehash(size * 2);
                /* matching construct: a call of itself, an outer loop and a loop on the size are each 8 bytes longer */
                goto restart;
            }
        }
    }
}

/* Gives the hash index `size` buckets and enters every memory event. */
void igEventTracker::rehash(int size)
{
    setCapacity(size);
    _hashIndex->setCapacity(size);
    _hashIndex->setCount(size);
    _hashIndex->setAll(-1);
    const char *start = _eventRecords->getArray();
    const char *end = start + _eventRecords->getCount();
    const char *cursor = start;
    igMemory *address;
    while (cursor < end) {
        int length = cursor[1];
        int offset = cursor - start;
        cursor += 2;
        if (getMemoryEventAddress(offset, address) == g_resultSuccess) {
            addHashMemoryEvent(address, offset);
        }
        cursor += length;
    }
}

/* A marker of igRuntimeProfiler is known by the number of its arguments, those of igRuntimeProfilerData. */
enum { kProfilerArguments = sizeof(igRuntimeProfilerData) / sizeof(unsigned int) };

/* Formats one event as a line of text. Each format character is a field, optionally followed by a
 * data slot number, a quoted printf specification ('...') and a call-stack frame format (^...^):
 * a address, c call stack one frame a line, d arguments, e alignment, f source file name, g group,
 * i ordinal, j tag or a profiler event's user data, k one character for the event type, l source line,
 * m member name, n annotation, o class name, p source path, q pool name, r call stack on one line,
 * s size, t event type name, u marker type name, v marker index, w marker label, x notification type
 * name, y notification code name, z notification message; "..." is literal text and \n \r \t are
 * escapes. An object deallocation without a source file takes its location from the first
 * call-stack frame outside the release functions.
 * A bug of the original: strncat takes the most characters to add, not the buffer's size, so a long event runs over its end. */
char *igEventTracker::formatEvent(igEventData *eventData, char *buffer, int maxLen)
{
    int offset;
    int line;
    char function[256];
    char spec[128];
    char frameFormat[128];
    char text[256];
    char path[256];
    igEventData event(*eventData);
    if (maxLen != 0 && buffer != 0) {
        *buffer = 0;
    }
    if (eventData == 0) {
        return buffer;
    }
    /* The format: the event type's own, else the default for its kind of event. */
    const char *format = getEventFormat(eventData->getEventType());
    if (format == 0 || *format == 0) {
        switch (eventData->getEventType()) {
        case kMemoryAllocation:
        case kMemoryDetach:
        case kMemoryDeallocation:
        case kMemoryRead:
        case kMemoryWrite:
        case kObjectAllocation:
        case kObjectDetach:
        case kObjectDeallocation:
        case kObjectRead:
        case kObjectWrite:
        case kMemberRead:
        case kMemberWrite: {
            const char *memoryFormat = _defaultMemoryEventFormat;
            if (memoryFormat != 0 && *memoryFormat != 0) {
                format = memoryFormat;
            } else {
                format = kDefaultMemoryEventReportFormat;
            }
            break;
        }
        case kMarker:
            format = kDefaultMarkerEventReportFormat;
            break;
        case kNotification:
            format = kDefaultNotificationEventReportFormat;
            break;
        case kCustom:
        default:
            format = kDefaultCustomEventReportFormat;
            break;
        }
    }
    /* An object deallocation without a source file gets one from its call stack. */
    switch (event.getEventType()) {
    case kObjectDeallocation:
        if (event.getSourceFile() == 0 || *event.getSourceFile() == 0) {
            igCallStack frame = event.getCallStack();
            if (frame != 0) {
                while (*frame != 0) {
                    ConvertAddressToComponents(*frame, function, sizeof(function) - 1, offset, path, sizeof(path) - 1, line);
                    if (strstr(function, "igObject::internalRelease") == 0 && strstr(function, "igObject::release") == 0 &&
                        strstr(function, "::~igSmartPointer<") == 0) {
                        event.setCallStack(frame);
                        event.setSourceFile(path);
                        event.setLine(line);
                        break;
                    }
                    frame++;
                }
            }
        }
        break;
    }
    /* Each round takes one format character with its options, writes the field to `text` and adds that to the buffer. */
    while (*format != 0) {
        char field = *format;
        int length;
        spec[0] = 0;
        format++;
        frameFormat[0] = 0;
        /* The options: a slot number, then '...' into `spec` and ^...^ into `frameFormat`, in any order. */
        int slot = -1;
        if (*format >= '0' && *format <= '9') {
            slot = 0;
            while (*format >= '0' && *format <= '9') {
                slot = slot * 10 + (*format - '0');
                format++;
            }
        }
        if (field != '"') {
            while (*format == '\'' || *format == '^') {
                if (*format == '\'') {
                    length = 0;
                    format++;
                    while (*format && *format != '\'' && length < (int)sizeof(spec) - 1) {
                        if (*format == '\\') {
                            format++;
                            switch (*format) {
                            case 'n': spec[length++] = '\n'; break;
                            case 'r': spec[length++] = '\r'; break;
                            case 't': spec[length++] = '\t'; break;
                            }
                        } else {
                            spec[length++] = *format;
                        }
                        format++;
                    }
                    spec[length] = 0;
                    if (*format == '\'') {
                        format++;
                    }
                }
                if (*format == '^') {
                    length = 0;
                    format++;
                    while (*format && *format != '^' && length < (int)sizeof(frameFormat) - 1) {
                        if (*format == '\\') {
                            format++;
                            switch (*format) {
                            case 'n': frameFormat[length++] = '\n'; break;
                            case 'r': frameFormat[length++] = '\r'; break;
                            case 't': frameFormat[length++] = '\t'; break;
                            }
                        } else {
                            frameFormat[length++] = *format;
                        }
                        format++;
                    }
                    frameFormat[length] = 0;
                    if (*format == '^') {
                        format++;
                    }
                }
            }
        }
        text[0] = 0;
        switch (field) {
        case 'a':
            sprintf(text, formatOr(spec, "0x%08x"), event.getAddress());
            break;
        case 'c': {
            igCallStack frame = event.getCallStack();
            if (frame != 0) {
                while (*frame != 0) {
                    ConvertAddressToString(*frame, frameFormat, function, sizeof(function) - 1);
                    sprintf(text, formatOr(spec, "\n%s"), function);
                    strncat(buffer, text, maxLen);
                    if (maxLen != 0) {
                        buffer[maxLen - 1] = 0;
                    }
                    text[0] = 0;
                    /* The trace ends at main. */
                    if (strncmp(function, "main", 4) == 0 || strstr(function, " main") != 0) {
                        break;
                    }
                    frame++;
                }
            }
            break;
        }
        case 'd': {
            int end;
            if (slot != -1) {
                end = slot + 1;
            } else {
                slot = 0;
                end = event.getCount();
            }
            text[0] = 0;
            for (; slot < end; slot++) {
                switch (event.getType(slot)) {
                case igEventData::kInteger:
                    sprintf(text + strlen(text), formatOr(spec, "%d"), event.getInteger(slot));
                    break;
                case igEventData::kUnsignedInteger:
                    sprintf(text + strlen(text), formatOr(spec, "%u"), event.getUnsignedInteger(slot));
                    break;
                case igEventData::kString:
                    sprintf(text + strlen(text), formatOr(spec, "%s"),
                            event.getString(slot) != 0 ? event.getString(slot) : "");
                    break;
                case igEventData::kNoArg:
                    continue;
                default:
                    continue;
                }
                if (slot < end - 1) {
                    strcat(text, " ");
                }
            }
            break;
        }
        case 'e':
            sprintf(text, formatOr(spec, "%d"), event.getAlignment());
            break;
        case 'f':
            if (event.getSourceFile() != 0 && *event.getSourceFile() != 0) {
                const char *backslash = strrchr(event.getSourceFile(), '\\');
                const char *slash = strrchr(event.getSourceFile(), '/');
                const char *name;
                if (backslash != 0 && slash != 0) {
                    name = slash < backslash ? backslash : slash;
                } else {
                    name = backslash != 0 ? backslash : slash;
                }
                if (name != 0) {
                    name++;
                } else {
                    name = event.getSourceFile();
                }
                if (name != 0 && *name != 0) {
                    sprintf(text, formatOr(spec, "%s"), name);
                }
            }
            break;
        case 'g':
            if (event.getGroup() != 0 && *event.getGroup() != 0) {
                sprintf(text, formatOr(spec, "%s"), event.getGroup());
            }
            break;
        case 'i':
            sprintf(text, formatOr(spec, "%d"), event.getOrdinal());
            break;
        case 'j':
            if (event.getTag() != 0 && *event.getTag() != 0) {
                sprintf(text, formatOr(spec, "%s"), event.getTag());
            } else if (event.getCount() == kProfilerArguments) {
                igRuntimeProfilerData data;
                event.getRuntimeProfilerData(0, &data);
                if (data._uiUserData != 0) {
                    sprintf(text, formatOr(spec, "%d"), data._uiUserData);
                }
            }
            break;
        case 'k': {
            char kind;
            switch (event.getEventType()) {
            case kMemoryAllocation: kind = '+'; break;
            case kMemoryDetach: kind = '*'; break;
            case kMemoryDeallocation: kind = '-'; break;
            case kMemoryRead: kind = '<'; break;
            case kMemoryWrite: kind = '>'; break;
            case kObjectAllocation: kind = 'o'; break;
            case kObjectDetach: kind = 't'; break;
            case kObjectDeallocation: kind = 'd'; break;
            case kObjectRead: kind = 'r'; break;
            case kObjectWrite: kind = 'w'; break;
            case kMemberRead: kind = 'r'; break;
            case kMemberWrite: kind = 'w'; break;
            case kMarker: kind = 'm'; break;
            case kNotification: kind = 'n'; break;
            case kCustom:
            default: kind = 'c'; break;
            }
            sprintf(text, formatOr(spec, "%c"), kind);
            break;
        }
        case 'l':
            sprintf(text, formatOr(spec, "%d"), event.getLine());
            break;
        case 'm':
            if (event.getMemberName() != 0 && *event.getMemberName() != 0) {
                sprintf(text, formatOr(spec, "%s"), event.getMemberName());
            }
            break;
        case 'n':
            if (event.getAnnotation() != 0 && *event.getAnnotation() != 0) {
                sprintf(text, formatOr(spec, "%s"), event.getAnnotation());
            }
            break;
        case 'o':
            if (event.getClassName() != 0 && *event.getClassName() != 0) {
                sprintf(text, formatOr(spec, "%s"), event.getClassName());
            }
            break;
        case 'p':
            if (event.getSourceFile() != 0 && *event.getSourceFile() != 0) {
                sprintf(text, formatOr(spec, "%s"), event.getSourceFile());
            }
            break;
        case 'q':
            if (event.getPoolName() != 0 && *event.getPoolName() != 0) {
                sprintf(text, formatOr(spec, "%s"), event.getPoolName());
            }
            break;
        case 'r': {
            igCallStack frame = event.getCallStack();
            if (frame != 0) {
                while (*frame != 0) {
                    ConvertAddressToString(*frame, frameFormat, function, sizeof(function) - 1);
                    sprintf(text, formatOr(spec, "%s"), function);
                    frame++;
                    if (*frame != 0) {
                        if (spec[0] == 0) {
                            strcat(text, " ");
                        }
                    }
                    strncat(buffer, text, maxLen);
                    if (maxLen != 0) {
                        buffer[maxLen - 1] = 0;
                    }
                    text[0] = 0;
                    /* The trace ends at main. */
                    if (strncmp(function, "main", 4) == 0 || strstr(function, " main") != 0) {
                        break;
                    }
                }
            }
            break;
        }
        case 's':
            sprintf(text, formatOr(spec, "0x%06x"), event.getSize());
            break;
        case 't': {
            const char *name = getEventTypeName(event.getEventType());
            if (name == 0) {
                name = "(Unknown)";
            }
            sprintf(text, formatOr(spec, "%s"), name);
            break;
        }
        case 'u':
            if (event.getMarkerType() != 0) {
                const char *name = getMarkerTypeName(event.getMarkerType());
                if (name == 0) {
                    name = "(Unknown)";
                }
                sprintf(text, formatOr(spec, "%s"), name);
            }
            break;
        case 'v':
            if (event.getMarkerIndex() != 0) {
                sprintf(text, formatOr(spec, "%d"), event.getMarkerIndex());
            } else if (event.getCount() == kProfilerArguments) {
                igRuntimeProfilerData data;
                event.getRuntimeProfilerData(0, &data);
                sprintf(text, formatOr(spec, "%d"), data._uiID);
            }
            break;
        case 'w':
            if (event.getMarkerLabel() != 0) {
                sprintf(text, formatOr(spec, "%s"), event.getMarkerLabel());
            } else if (event.getCount() == kProfilerArguments) {
                igRuntimeProfilerData data;
                event.getRuntimeProfilerData(0, &data);
                sprintf(text, formatOr(spec, "%u"), data._uiTimeStamp);
            }
            break;
        case 'x':
            if (event.getNotificationType() != 0) {
                const char *name = getNotificationTypeName(event.getNotificationType());
                if (name == 0) {
                    name = "(Unknown)";
                }
                sprintf(text, formatOr(spec, "%s"), name);
            }
            break;
        case 'y':
            if (event.getNotificationCode() != 0) {
                const char *name = getNotificationCodeName(event.getNotificationCode());
                if (name != 0) {
                    sprintf(text, formatOr(spec, "%s"), name);
                } else {
                    sprintf(text, formatOr(spec, "%d"), event.getNotificationCode());
                }
            }
            break;
        case 'z':
            if (event.getNotificationMessage() != 0) {
                sprintf(text, formatOr(spec, "%s"), event.getNotificationMessage());
            }
            break;
        case '\\':
            switch (*format++) {
            case 'n': strcpy(text, "\n"); break;
            case 'r': strcpy(text, "\r"); break;
            case 't': strcpy(text, "\t"); break;
            }
            break;
        case '"': {
            int character;
            while (*format && (character = *format) != '"') {
                if (character == '\\') {
                    format++;
                    switch (*format) {
                    case 'n': strcat(text, "\n"); break;
                    case 'r': strcat(text, "\r"); break;
                    case 't': strcat(text, "\t"); break;
                    }
                } else {
                    sprintf(text + strlen(text), "%c", character);
                }
                format++;
            }
            if (*format == '"') {
                format++;
            }
            break;
        }
        default:
            sprintf(text, "%c", field);
            break;
        }
        strncat(buffer, text, maxLen);
    }
    strncat(buffer, "\n", maxLen);
    if (maxLen > 1) {
        buffer[maxLen - 2] = '\n';
    }
    if (maxLen != 0) {
        buffer[maxLen - 1] = 0;
    }
    return buffer;
}

const char *igEventTracker::getEventFormat(EventType type)
{
    if (type >= 0 && type < kEventTypeLast) {
        int offset = _eventFormatOffsets[type];
        if (offset != -1) {
            return _names->get(offset);
        }
    }
    return 0;
}

const char *igEventTracker::getEventTypeName(EventType type)
{
    if (type >= 0 && type < kEventTypeLast) {
        int offset = _eventTypeNameOffsets[type];
        if (offset != -1) {
            return _names->get(offset);
        }
    }
    return 0;
}

const char *igEventTracker::getMarkerTypeName(MarkerType type)
{
    if (type >= 0 && type < kMarkerTypeLast) {
        int offset = _markerTypeNameOffsets[type];
        if (offset != -1) {
            return _names->get(offset);
        }
    }
    return 0;
}

const char *igEventTracker::getNotificationTypeName(NotificationType type)
{
    if (type >= 0 && type < kNotificationTypeLast) {
        int offset = _notificationTypeNameOffsets[type];
        if (offset != -1) {
            return _names->get(offset);
        }
    }
    return 0;
}

const char *igEventTracker::getNotificationCodeName(int code)
{
    if (code >= 0 && code < kNotificationCodeLast) {
        int offset = _notificationCodeNameOffsets[code];
        if (offset != -1) {
            return _names->get(offset);
        }
    }
    return 0;
}

igResult igEventTracker::ConvertAddressToString(igCodeAddress address, const char *format, char *output, int maxLength)
{
    char symbolName[256];
    char sourceFileName[256];
    int symbolOffset;
    int sourceLine;
    igResult result = ConvertAddressToComponents(address, symbolName, sizeof(symbolName) - 1, symbolOffset, sourceFileName, sizeof(sourceFileName) - 1, sourceLine);
    _callStackTracer->FormatLocationString(address, symbolName, symbolOffset, sourceFileName, sourceLine, format, output, maxLength);
    return result;
}
}
}

int g_igEventTracker_addressLookups;
int g_igEventTracker_addressTracerLookups;
int g_igEventTracker_addressCacheHits;

namespace Gap {
namespace Core {
/* The location table answers for the addresses it holds; the tracer finds the others, which join the table. */
igResult igEventTracker::ConvertAddressToComponents(igCodeAddress address, char *symbolName, int symbolNameMaxLen,
                                                    int &symbolOffset, char *sourceFileName, int sourceFileNameMaxLen,
                                                    int &sourceLine)
{
    igResult result;
    if (_locations->isActive()) {
        result = _locations->find(address, symbolName, symbolNameMaxLen, symbolOffset, sourceFileName, sourceFileNameMaxLen, sourceLine);
        if (result == g_resultFailure && _callStackTracer->supportsSymbols()) {
            result = _callStackTracer->ConvertAddressToComponents(address, symbolName, symbolNameMaxLen, symbolOffset, sourceFileName,
                                                                  sourceFileNameMaxLen, sourceLine);
            _locations->append(address, symbolName, symbolOffset, sourceFileName, sourceLine);
            g_igEventTracker_addressTracerLookups++;
        } else {
            g_igEventTracker_addressCacheHits++;
        }
    } else {
        result = _callStackTracer->ConvertAddressToComponents(address, symbolName, symbolNameMaxLen, symbolOffset, sourceFileName,
                                                              sourceFileNameMaxLen, sourceLine);
        g_igEventTracker_addressTracerLookups++;
    }
    g_igEventTracker_addressLookups++;
    return result;
}

/* Prints the event at `offset` through the format buffer, 128 characters at a time. */
void igEventTracker::printEvent(int offset)
{
    igEventData eventData;
    if (getEvent(offset, &eventData) != g_resultSuccess) {
        return;
    }
    formatEvent(&eventData, _formatBuffer, sizeof(_formatBuffer) - 1);
    igScopeLock guard(_lock);
    int length = strlen(_formatBuffer);
    for (int i = 0; i < length; i += 128) {
        char saved = _formatBuffer[i + 128];
        _formatBuffer[i + 128] = 0;
        IG_PRINTF((_formatBuffer + i));
        _formatBuffer[i + 128] = saved;
    }
}

void igEventTracker::printAllEvents()
{
    int offset = 0;
    while (offset != -1) {
        printEvent(offset);
        offset = nextRecordOffset(offset);
    }
}

void igEventTracker::printOutstandingAllocations()
{
    int i;
    int count = _hashIndex->getCount();
    igEventData eventData;
    for (i = 0; i < count; i++) {
        int offset = _hashIndex->get(i);
        if (offset != -1 && getEvent(offset, &eventData) != g_resultFailure) {
            if (eventData.getEventType() != kMemoryDeallocation && eventData.getEventType() != kObjectDeallocation &&
                eventData.getEventType() != kMemoryDetach && eventData.getEventType() != kObjectDetach) {
                printEvent(offset);
            }
        }
    }
}

igResult igEventTracker::writeToFile(const char *fileName)
{
    bool wasBusy = isBusy();
    setBusy(true);
    if (!isLocationsPrimed()) {
        primeLocationTable();
    }
    igResult result;
    {
        igSmartPointer<igIGBFile> file = igIGBFile::_instantiateRefFromPool(getMemoryPool());
        file->setTemporaryMemoryPool(getMemoryPool());
        file->setObjectMemoryPool(getMemoryPool());
        file->setDataMemoryPool(getMemoryPool());
        file->_useMemoryPoolAssignmentsState = 1;
        file->addObject(this, kEventTrackerObjectName, igDirEntry::kLocal);
        result = file->writeFile(fileName);
    }
    setBusy(wasBusy);
    return result;
}

/* Looks every recorded address up once, so that the location table a file is written with holds them all. */
void igEventTracker::primeLocationTable()
{
    char symbolName[256];
    char sourceFileName[256];
    int count = _callStacks->getCount();
    int symbolOffset = 0;
    int sourceLine = 0;
    int i;
    bool wasBusy = isBusy();
    setBusy(true);
    igCallStack callStack = _callStacks->get(0);
    if (callStack != 0) {
        for (i = 0; i < count; i++) {
            while (*callStack != 0) {
                ConvertAddressToComponents(*callStack, symbolName, sizeof(symbolName) - 1, symbolOffset, sourceFileName, sizeof(sourceFileName) - 1, sourceLine);
                callStack++;
            }
            callStack++;
        }
        setLocationsPrimed(true);
        setBusy(wasBusy);
    }
}

void igEventTracker::preExitSetup()
{
    _callStackTracer->preExitSetup();
}

void igEventTracker::inExitSetup()
{
    _callStackTracer->inExitSetup();
}

void igEventTracker::userResetFields(bool resetPersistent)
{
    int i;
    _eventTag[0] = 0;
    _eventTag[sizeof(_eventTag) - 1] = 0;
    _eventClassName[0] = 0;
    _eventClassName[sizeof(_eventClassName) - 1] = 0;
    if (ArkCore != 0) {
        _eventTypeFilterFlags = ArkCore->getEventTrackerEventTypeFilter();
        _markerTypeFilterFlags = ArkCore->getEventTrackerMarkerTypeFilter();
        _notificationTypeFilterFlags = ArkCore->getEventTrackerNotificationTypeFilter();
        _notificationCodeFilterFlags = ArkCore->getEventTrackerNotificationCodeFilter();
    }
    _names->setCapacity(0x1000);
    _names->setHashCapacity(0x100);
    _names->activate();
    /* -1 everywhere: no name yet */
    memset(_eventFormatOffsets, 0xFF, sizeof(_eventFormatOffsets));
    memset(_eventTypeNameOffsets, 0xFF, sizeof(_eventTypeNameOffsets));
    memset(_markerTypeNameOffsets, 0xFF, sizeof(_markerTypeNameOffsets));
    memset(_notificationTypeNameOffsets, 0xFF, sizeof(_notificationTypeNameOffsets));
    memset(_notificationCodeNameOffsets, 0xFF, sizeof(_notificationCodeNameOffsets));
    for (i = 0; i < kEventTypeLast; i++) {
        _eventTypeNameOffsets[i] = _names->appendUnique(eventTypeNames[i]);
    }
    for (i = 0; i < kMarkerTypeLast; i++) {
        _markerTypeNameOffsets[i] = _names->appendUnique(markerTypeNames[i]);
    }
    for (i = 0; i < kNotificationTypeLast; i++) {
        _notificationTypeNameOffsets[i] = _names->appendUnique(notificationTypeNames[i]);
    }
    for (i = 0; i < kNotificationCodeLast; i++) {
        _notificationCodeNameOffsets[i] = _names->appendUnique(notificationCodeNames[i]);
    }
}

igEventData::igEventData()
{
    reset();
}

igEventData::igEventData(const igEventData &other)
{
    memcpy(this, &other, sizeof(igEventData));
}

igEventData::igEventData(igEventTracker::EventType eventType, igMemory *address, int size, int alignment, const char *group,
                         const char *className, const char *memberName, const char *annotation, const char *sourceFile,
                         unsigned int line, const char *poolName)
{
    reset();
    _eventType = eventType;
    _address = address;
    _size = size;
    _alignment = alignment;
    _group = group;
    _className = className;
    _memberName = memberName;
    _annotation = annotation;
    _sourceFile = sourceFile;
    _line = line;
    _poolName = poolName;
}

igEventData::igEventData(igEventTracker::MarkerType markerType, int markerIndex, const char *markerLabel, const char *group,
                         const char *className, const char *memberName, const char *annotation, const char *sourceFile,
                         unsigned int line)
{
    reset();
    _eventType = igEventTracker::kMarker;
    _markerType = markerType;
    _markerIndex = markerIndex;
    _markerLabel = markerLabel;
    _group = group;
    _className = className;
    _memberName = memberName;
    _annotation = annotation;
    _sourceFile = sourceFile;
    _line = line;
}

igEventData::~igEventData()
{
}

void igEventData::reset()
{
    memset(this, 0, sizeof(igEventData));
}

int igEventData::getCount() const
{
    for (int i = 0; i < kEventDataMaxArgs; i++) {
        if (!(_descriptor & (kEventDataTypeBitMask << (i * kEventDataTypeBits)))) {
            return i;
        }
    }
    return 0;
}

igEventData::EventArgType igEventData::getType(int index) const
{
    if (index < kEventDataMaxArgs) {
        return (EventArgType)((_descriptor >> (index * kEventDataTypeBits)) & kEventDataTypeBitMask);
    }
    return kNoArg;
}

int igEventData::getInteger(int index) const
{
    if (index < kEventDataMaxArgs) {
        return _arguments[index]._integerValue;
    }
    return -1;
}

void igEventData::setInteger(int index, int value)
{
    if (index < kEventDataMaxArgs) {
        int shift = index * kEventDataTypeBits;
        _descriptor = (kInteger << shift) | (_descriptor & ~(kEventDataTypeBitMask << shift));
        _arguments[index]._integerValue = value;
    }
}

unsigned int igEventData::getUnsignedInteger(int index) const
{
    if (index < kEventDataMaxArgs) {
        return _arguments[index]._unsignedIntegerValue;
    }
    return 0xFFFFFFFF;
}

void igEventData::setUnsignedInteger(int index, unsigned int value)
{
    if (index < kEventDataMaxArgs) {
        int shift = index * kEventDataTypeBits;
        _descriptor = (kUnsignedInteger << shift) | (_descriptor & ~(kEventDataTypeBitMask << shift));
        _arguments[index]._unsignedIntegerValue = value;
    }
}

const char *igEventData::getString(int index) const
{
    if (index < kEventDataMaxArgs) {
        return _arguments[index]._string;
    }
    return 0;
}

void igEventData::setString(int index, const char *value)
{
    if (index < kEventDataMaxArgs) {
        int shift = index * kEventDataTypeBits;
        _descriptor = (kString << shift) | (_descriptor & ~(kEventDataTypeBitMask << shift));
        _arguments[index]._string = value;
    }
}

void igEventData::getRuntimeProfilerData(int index, igRuntimeProfilerData *data)
{
    if (data != 0 && index < kEventDataMaxArgs) {
        data->_uiTimeStamp = getUnsignedInteger(index);
        data->_uiID = getUnsignedInteger(index + 1);
        data->_uiUserData = getUnsignedInteger(index + 2);
    }
}
}
}
