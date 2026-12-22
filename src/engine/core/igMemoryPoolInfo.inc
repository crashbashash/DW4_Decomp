namespace Gap {
namespace Core {

igMetaObject *igMemoryPoolInfo::_Meta;
igMetaField *igMemoryPoolInfo::k_handleName;
igMetaField *igMemoryPoolInfo::k_aliasedTo;
igMetaField *igMemoryPoolInfo::k_size;
igMetaField *igMemoryPoolInfo::k_maxSize;
igMetaField *igMemoryPoolInfo::k_address;
igMetaField *igMemoryPoolInfo::k_class;
igMetaField *igMemoryPoolInfo::k_arenaType;
igMetaField *igMemoryPoolInfo::k_source;
igMetaField *igMemoryPoolInfo::k_scope;
igMetaField *igMemoryPoolInfo::k_debugOptions;
igMetaField *igMemoryPoolInfo::k_releaseOptions;
igMetaField *igMemoryPoolInfo::k_debugChecking;
igMetaField *igMemoryPoolInfo::k_releaseChecking;
igMetaField *igMemoryPoolInfo::k_debugMessages;
igMetaField *igMemoryPoolInfo::k_releaseMessages;
igMetaField *igMemoryPoolInfo::k_eventTrackerCapacity;

igMemoryPoolInfo *igMemoryPoolInfo::_instantiateFromPool(igMemoryPoolView *pool)
{
    arkRegister();
    return (igMemoryPoolInfo *)igMetaObject_CreateInstance(_Meta, pool);
}

igMetaObject *igMemoryPoolInfo::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igMemoryPoolInfo::retrieveVTablePointer()
{
    igMemoryPoolInfo temporary;
    return *(void **)(((char *)&temporary) + g_objectSystem->vtableProbeOffset);
}

void igMemoryPoolInfo::arkRegister()
{
    igMetaObject_RunStaticInit(arkRegisterInternal);
}

CallbackArray *igMemoryPoolInfo::arkRegisterInternal()
{
    CoreLibrary_MarkRegistered();
    return igMetaObject_RegisterClass(
        false,
        &_Meta,
        Gap::Core::igInfo::arkRegisterInternal,
        Gap::Core::igInfo::getClassMeta,
        (igMetaObjectCallback)getClassMetaSafe,
        "igMemoryPoolInfo",
        sizeof(igMemoryPoolInfo),
        (igMetaObjectGetVTableFunction)retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        0
    );
}

void igMemoryPoolInfo::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)Gap::Core::igStringMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igStringMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igIntMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igIntMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igIntMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igStringMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igStringMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igStringMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igStringMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igStringMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igStringMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igStringMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igStringMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igStringMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igStringMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igIntMetaField::_instantiateFromPool };
    static const char *names[] = { "_handleName", "_aliasedTo", "_size", "_maxSize", "_address", "_class", "_arenaType", "_source", "_scope", "_debugOptions", "_releaseOptions", "_debugChecking", "_releaseChecking", "_debugMessages", "_releaseMessages", "_eventTrackerCapacity" };
    static igMetaField **enumStorage[] = { &k_handleName, &k_aliasedTo, &k_size, &k_maxSize, &k_address, &k_class, &k_arenaType, &k_source, &k_scope, &k_debugOptions, &k_releaseOptions, &k_debugChecking, &k_releaseChecking, &k_debugMessages, &k_releaseMessages, &k_eventTrackerCapacity };
    static int offsets[] = { 20, 24, 28, 32, 36, 40, 44, 48, 52, 56, 60, 64, 68, 72, 76, 80 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = igMetaObject_GetFieldCount(metaObject);

    igMetaObject_CreateFields(metaObject, instFuncs, 16);
    igMetaObject_NameFields(metaObject, names, enumStorage, offsets, start);
}
}
}

