namespace Gap {
namespace Core {

igMetaObject *igStackMemoryPool::_Meta;
igMetaField *igStackMemoryPool::k_poolIndex;
igMetaField *igStackMemoryPool::k_alignment;
igMetaField *igStackMemoryPool::k_rawMemory;
igMetaField *igStackMemoryPool::k_totalSize;
igMetaField *igStackMemoryPool::k_elementSize;
igMetaField *igStackMemoryPool::k_stackPtr;
igMetaField *igStackMemoryPool::k_nextInt;
igMetaField *igStackMemoryPool::k_isActive;
igMetaField *igStackMemoryPool::k_isAlchemyMemory;
igMetaField *igStackMemoryPool::k_eventTracker;
igMetaEnum *igMallocMemoryPool::MessageLevel_Meta;

igStackMemoryPool *igStackMemoryPool::_instantiateFromPool(igMemoryPoolView *pool)
{
    arkRegister();
    return (igStackMemoryPool *)igMetaObject_CreateInstance(_Meta, pool);
}

igMetaObject *igStackMemoryPool::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igStackMemoryPool::retrieveVTablePointer()
{
    igStackMemoryPool temporary;
    return *(void **)(((char *)&temporary) + g_objectSystem->vtableProbeOffset);
}

void igStackMemoryPool::arkRegister()
{
    igMetaObject_RunStaticInit(arkRegisterInternal);
}

CallbackArray *igStackMemoryPool::arkRegisterInternal()
{
    static igMetaObjectCallback regFunctions[] = { igEventTracker_EnsureRegistered, 0 };

    CoreLibrary_MarkRegistered();
    return igMetaObject_RegisterClass(
        false,
        &_Meta,
        Gap::Core::igMemoryPool::arkRegisterInternal,
        Gap::Core::igMemoryPool::getClassMeta,
        (igMetaObjectCallback)getClassMetaSafe,
        "igStackMemoryPool",
        sizeof(igStackMemoryPool),
        (igMetaObjectGetVTableFunction)retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void igStackMemoryPool::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)Gap::Core::igIntMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igUnsignedShortMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igRawRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igUnsignedLongMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igUnsignedIntMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igUnsignedIntMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igUnsignedIntMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igBoolMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igBoolMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool };
    static const char *names[] = { "_poolIndex", "_alignment", "_rawMemory", "_totalSize", "_elementSize", "_stackPtr", "_nextInt", "_isActive", "_isAlchemyMemory", "_eventTracker" };
    static igMetaField **enumStorage[] = { &k_poolIndex, &k_alignment, &k_rawMemory, &k_totalSize, &k_elementSize, &k_stackPtr, &k_nextInt, &k_isActive, &k_isAlchemyMemory, &k_eventTracker };
    static int offsets[] = { 144, 112, 116, 120, 128, 132, 136, 140, 141, 148 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = igMetaObject_GetFieldCount(metaObject);

    igMetaObject_CreateFields(metaObject, instFuncs, 10);
    {
        igIntMetaField *metaField = (igIntMetaField *)igMetaObject_GetFieldAt(metaObject, start + 0);
        metaField->setDefault(-1);
    }
    {
        igUnsignedShortMetaField *metaField = (igUnsignedShortMetaField *)igMetaObject_GetFieldAt(metaObject, start + 1);
        metaField->setDefault(4);
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 9);
        metaField->_metaObject = (int)igEventTracker_GetOrCreateMetaObject();
    }
    igMetaObject_NameFields(metaObject, names, enumStorage, offsets, start);
}
}
}

