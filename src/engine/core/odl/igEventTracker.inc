namespace Gap {
namespace Core {

/* The original's linker left these four out, for nothing calls them. Their texts are in the game in this place, because
 * the tracker's own tables of names share them. */
igMetaEnum *igEventTracker::getNotificationCodeMetaEnum()
{
    static const char *names[] = { "kNotificationCodeAny", "kNotificationCodeUser", "kNotificationCodeLast" };
    static int values[] = { kNotificationCodeAny, kNotificationCodeUser, kNotificationCodeLast };
    if (NotificationCode_Meta == 0) {
        NotificationCode_Meta = igMetaEnum::createMetaEnum("NotificationCode", names, values, 3);
    }
    return NotificationCode_Meta;
}

igMetaEnum *igEventTracker::getNotificationTypeMetaEnum()
{
    static const char *names[] = { "kNotificationTypeAny", "kInformational", "kWarning", "kError", "kNotificationTypeUser", "kNotificationTypeLast" };
    static int values[] = { kNotificationTypeAny, kInformational, kWarning, kError, kNotificationTypeUser, kNotificationTypeLast };
    if (NotificationType_Meta == 0) {
        NotificationType_Meta = igMetaEnum::createMetaEnum("NotificationType", names, values, 6);
    }
    return NotificationType_Meta;
}

igMetaEnum *igEventTracker::getMarkerTypeMetaEnum()
{
    static const char *names[] = { "kMarkerTypeAny", "kSceneStart", "kSceneEnd", "kInputStart", "kInputEnd", "kUpdateStart", "kUpdateEnd", "kTraverseStart", "kTraverseEnd", "kDrawStart", "kDrawEnd", "kFunctionStart", "kFunctionEnd", "kSectionStart", "kSectionEnd", "kRuntimeProfiler", "kMarkerTypeUser", "kMarkerTypeLast" };
    static int values[] = { kMarkerTypeAny, kSceneStart, kSceneEnd, kInputStart, kInputEnd, kUpdateStart, kUpdateEnd, kTraverseStart, kTraverseEnd, kDrawStart, kDrawEnd, kFunctionStart, kFunctionEnd, kSectionStart, kSectionEnd, kRuntimeProfiler, kMarkerTypeUser, kMarkerTypeLast };
    if (MarkerType_Meta == 0) {
        MarkerType_Meta = igMetaEnum::createMetaEnum("MarkerType", names, values, 18);
    }
    return MarkerType_Meta;
}

igMetaEnum *igEventTracker::getEventTypeMetaEnum()
{
    static const char *names[] = { "kEventTypeAny", "kMemoryAllocation", "kMemoryDetach", "kMemoryDeallocation", "kMemoryRead", "kMemoryWrite", "kObjectAllocation", "kObjectDetach", "kObjectDeallocation", "kObjectRead", "kObjectWrite", "kMemberRead", "kMemberWrite", "kMarker", "kNotification", "kCustom", "kEventTypeLast" };
    static int values[] = { kEventTypeAny, kMemoryAllocation, kMemoryDetach, kMemoryDeallocation, kMemoryRead, kMemoryWrite, kObjectAllocation, kObjectDetach, kObjectDeallocation, kObjectRead, kObjectWrite, kMemberRead, kMemberWrite, kMarker, kNotification, kCustom, kEventTypeLast };
    if (EventType_Meta == 0) {
        EventType_Meta = igMetaEnum::createMetaEnum("EventType", names, values, 17);
    }
    return EventType_Meta;
}

igMetaObject *igEventTracker::_Meta;
igMetaField *igEventTracker::k_flags;
igMetaField *igEventTracker::k_eventTypeFilterFlags;
igMetaField *igEventTracker::k_memoryFieldFilterFlags;
igMetaField *igEventTracker::k_markerTypeFilterFlags;
igMetaField *igEventTracker::k_notificationTypeFilterFlags;
igMetaField *igEventTracker::k_notificationCodeFilterFlags;
igMetaField *igEventTracker::k_capacity;
igMetaField *igEventTracker::k_count;
igMetaField *igEventTracker::k_detachAllocationsCounter;
igMetaField *igEventTracker::k_names;
igMetaField *igEventTracker::k_groups;
igMetaField *igEventTracker::k_classNames;
igMetaField *igEventTracker::k_memberNames;
igMetaField *igEventTracker::k_annotations;
igMetaField *igEventTracker::k_sourceFileNames;
igMetaField *igEventTracker::k_callStacks;
igMetaField *igEventTracker::k_locations;
igMetaField *igEventTracker::k_eventRecords;
igMetaField *igEventTracker::k_hashIndex;
igMetaField *igEventTracker::k_codeReferenceAddress;
igMetaField *igEventTracker::k_callStackTracer;
igMetaField *igEventTracker::k_eventFormatOffsets;
igMetaField *igEventTracker::k_defaultMemoryEventFormat;
igMetaField *igEventTracker::k_eventTypeNameOffsets;
igMetaField *igEventTracker::k_markerTypeNameOffsets;
igMetaField *igEventTracker::k_notificationTypeNameOffsets;
igMetaField *igEventTracker::k_notificationCodeNameOffsets;
igMetaField *igEventTracker::k_formatBuffer;
igMetaField *igEventTracker::k_eventTag;
igMetaField *igEventTracker::k_eventTagOffset;
igMetaField *igEventTracker::k_eventClassName;
igMetaField *igEventTracker::k_eventClassNameOffset;
igMetaField *igEventTracker::k_lock;

igEventTracker *igEventTracker::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (igEventTracker *)_Meta->createInstance(pool);
}

igMetaObject *igEventTracker::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *igEventTracker::getClassTypeSafe()
{
    if (_Meta == 0 || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igEventTracker::retrieveVTablePointer()
{
    igEventTracker temporary;
    return *(void **)((char *)&temporary + ArkCore->getVTableOffset());
}

void igEventTracker::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igEventTracker::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igStringTable::arkRegister, igCallStackTable::arkRegister, igLocationTable::arkRegister, igCharListNoClean::arkRegister, igIntListNoClean::arkRegister, igCallStackTracer::arkRegister, igSemaphore::arkRegister, 0 };

    _libIGCore_Init();
    return igArkRegister(
        false,
        &_Meta,
        igObject::arkRegisterInternal,
        igObject::getClassMeta,
        getClassMetaSafe,
        "igEventTracker",
        sizeof(igEventTracker),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void igEventTracker::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igUnsignedIntMetaField::_instantiateFromPool, (FieldFactory)igUnsignedIntMetaField::_instantiateFromPool, (FieldFactory)igUnsignedIntMetaField::_instantiateFromPool, (FieldFactory)igUnsignedIntMetaField::_instantiateFromPool, (FieldFactory)igUnsignedIntMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igUnsignedIntMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igIntArrayMetaField::_instantiateFromPool, (FieldFactory)igStringMetaField::_instantiateFromPool, (FieldFactory)igIntArrayMetaField::_instantiateFromPool, (FieldFactory)igIntArrayMetaField::_instantiateFromPool, (FieldFactory)igIntArrayMetaField::_instantiateFromPool, (FieldFactory)igIntArrayMetaField::_instantiateFromPool, (FieldFactory)igCharArrayMetaField::_instantiateFromPool, (FieldFactory)igCharArrayMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igCharArrayMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool };
    static const char *names[] = { "_flags", "_eventTypeFilterFlags", "_memoryFieldFilterFlags", "_markerTypeFilterFlags", "_notificationTypeFilterFlags", "_notificationCodeFilterFlags", "_capacity", "_count", "_detachAllocationsCounter", "_names", "_groups", "_classNames", "_memberNames", "_annotations", "_sourceFileNames", "_callStacks", "_locations", "_eventRecords", "_hashIndex", "_codeReferenceAddress", "_callStackTracer", "_eventFormatOffsets", "_defaultMemoryEventFormat", "_eventTypeNameOffsets", "_markerTypeNameOffsets", "_notificationTypeNameOffsets", "_notificationCodeNameOffsets", "_formatBuffer", "_eventTag", "_eventTagOffset", "_eventClassName", "_eventClassNameOffset", "_lock" };
    static igMetaField **enumStorage[] = { &k_flags, &k_eventTypeFilterFlags, &k_memoryFieldFilterFlags, &k_markerTypeFilterFlags, &k_notificationTypeFilterFlags, &k_notificationCodeFilterFlags, &k_capacity, &k_count, &k_detachAllocationsCounter, &k_names, &k_groups, &k_classNames, &k_memberNames, &k_annotations, &k_sourceFileNames, &k_callStacks, &k_locations, &k_eventRecords, &k_hashIndex, &k_codeReferenceAddress, &k_callStackTracer, &k_eventFormatOffsets, &k_defaultMemoryEventFormat, &k_eventTypeNameOffsets, &k_markerTypeNameOffsets, &k_notificationTypeNameOffsets, &k_notificationCodeNameOffsets, &k_formatBuffer, &k_eventTag, &k_eventTagOffset, &k_eventClassName, &k_eventClassNameOffset, &k_lock };
    static int offsets[] = { 12, 16, 20, 24, 28, 32, 36, 40, 44, 48, 52, 56, 60, 64, 68, 72, 76, 80, 84, 88, 92, 96, 224, 228, 356, 484, 548, 804, 9000, 9256, 9260, 9516, 8 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 33);
    {
        igUnsignedIntMetaField *metaField = (igUnsignedIntMetaField *)metaObject->getIndexedMetaField(start + 1);
        metaField->setDefault(-1);
    }
    {
        igUnsignedIntMetaField *metaField = (igUnsignedIntMetaField *)metaObject->getIndexedMetaField(start + 2);
        metaField->setDefault(-1);
    }
    {
        igUnsignedIntMetaField *metaField = (igUnsignedIntMetaField *)metaObject->getIndexedMetaField(start + 3);
        metaField->setDefault(-1);
    }
    {
        igUnsignedIntMetaField *metaField = (igUnsignedIntMetaField *)metaObject->getIndexedMetaField(start + 4);
        metaField->setDefault(-1);
    }
    {
        igUnsignedIntMetaField *metaField = (igUnsignedIntMetaField *)metaObject->getIndexedMetaField(start + 5);
        metaField->setDefault(-1);
    }
    {
        igIntMetaField *metaField = (igIntMetaField *)metaObject->getIndexedMetaField(start + 8);
        metaField->_persistent = 0;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 9);
        metaField->_metaObject = igStringTable::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 10);
        metaField->_metaObject = igStringTable::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 11);
        metaField->_metaObject = igStringTable::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 12);
        metaField->_metaObject = igStringTable::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 13);
        metaField->_metaObject = igStringTable::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 14);
        metaField->_metaObject = igStringTable::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 15);
        metaField->_metaObject = igCallStackTable::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 16);
        metaField->_metaObject = igLocationTable::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 17);
        metaField->_metaObject = igCharListNoClean::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 18);
        metaField->_metaObject = igIntListNoClean::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 20);
        metaField->_metaObject = igCallStackTracer::getClassTypeLazy();
        metaField->_construct = 1;
        metaField->_persistent = 0;
    }
    {
        igIntArrayMetaField *metaField = (igIntArrayMetaField *)metaObject->getIndexedMetaField(start + 21);
        metaField->_num = 32;
    }
    {
        igStringMetaField *metaField = (igStringMetaField *)metaObject->getIndexedMetaField(start + 22);
        metaField->setDefault(0);
        metaField->_refCounted = 0;
        metaField->_persistent = 0;
    }
    {
        igIntArrayMetaField *metaField = (igIntArrayMetaField *)metaObject->getIndexedMetaField(start + 23);
        metaField->_num = 32;
    }
    {
        igIntArrayMetaField *metaField = (igIntArrayMetaField *)metaObject->getIndexedMetaField(start + 24);
        metaField->_num = 32;
    }
    {
        igIntArrayMetaField *metaField = (igIntArrayMetaField *)metaObject->getIndexedMetaField(start + 25);
        metaField->_num = 16;
    }
    {
        igIntArrayMetaField *metaField = (igIntArrayMetaField *)metaObject->getIndexedMetaField(start + 26);
        metaField->_num = 64;
    }
    {
        igCharArrayMetaField *metaField = (igCharArrayMetaField *)metaObject->getIndexedMetaField(start + 27);
        metaField->_num = 8196;
        metaField->_persistent = 0;
    }
    {
        igCharArrayMetaField *metaField = (igCharArrayMetaField *)metaObject->getIndexedMetaField(start + 28);
        metaField->_num = 256;
        metaField->_persistent = 0;
    }
    {
        igIntMetaField *metaField = (igIntMetaField *)metaObject->getIndexedMetaField(start + 29);
        metaField->setDefault(-1);
        metaField->_persistent = 0;
    }
    {
        igCharArrayMetaField *metaField = (igCharArrayMetaField *)metaObject->getIndexedMetaField(start + 30);
        metaField->_num = 256;
        metaField->_persistent = 0;
    }
    {
        igIntMetaField *metaField = (igIntMetaField *)metaObject->getIndexedMetaField(start + 31);
        metaField->setDefault(-1);
        metaField->_persistent = 0;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 32);
        metaField->_metaObject = igSemaphore::getClassTypeLazy();
        metaField->_persistent = 0;
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}
