namespace Gap {
namespace Opt {

igMetaObject *igIterateGraph::_Meta;
igMetaField *igIterateGraph::k_currentPath;
igMetaField *igIterateGraph::k_currentIndices;
igMetaField *igIterateGraph::k_actorSkinIterationState;

igIterateGraph *igIterateGraph::_instantiateFromPool(igMemoryPoolView *pool)
{
    arkRegister();
    return (igIterateGraph *)igMetaObject_CreateInstance(_Meta, pool);
}

igMetaObject *igIterateGraph::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject_Create(Memory_GetAllocatorBySelector(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *igIterateGraph::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igIterateGraph::retrieveVTablePointer()
{
    igIterateGraph temporary;
    return *(void **)(((char *)&temporary) + g_objectSystem->vtableProbeOffset);
}

void igIterateGraph::arkRegister()
{
    igMetaObject_RunStaticInit(arkRegisterInternal);
}

CallbackArray *igIterateGraph::arkRegisterInternal()
{
    static igMetaObjectCallback regFunctions[] = { Gap::Sg::igNonRefCountedNodeList::arkRegister, Gap::Core::igIntList::arkRegister, 0 };

    BaseLibrary_MarkRegistered();
    return igMetaObject_RegisterClass(
        false,
        &_Meta,
        Gap::Opt::igIterator::arkRegisterInternal,
        Gap::Opt::igIterator::getClassMeta,
        (igMetaObjectCallback)getClassMetaSafe,
        "igIterateGraph",
        sizeof(igIterateGraph),
        (igMetaObjectGetVTableFunction)retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void igIterateGraph::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igBoolMetaField::_instantiateFromPool };
    static const char *names[] = { "_currentPath", "_currentIndices", "_actorSkinIterationState" };
    static igMetaField **enumStorage[] = { &k_currentPath, &k_currentIndices, &k_actorSkinIterationState };
    static int offsets[] = { 12, 16, 8 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = igMetaObject_GetFieldCount(metaObject);

    igMetaObject_CreateFields(metaObject, instFuncs, 3);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 0);
        metaField->_metaObject = (int)Gap::Sg::igNonRefCountedNodeList::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 1);
        metaField->_metaObject = (int)Gap::Core::igIntList::getClassTypeLazy();
        metaField->_construct = 1;
    }
    igMetaObject_NameFields(metaObject, names, enumStorage, offsets, start);
}
}
}
