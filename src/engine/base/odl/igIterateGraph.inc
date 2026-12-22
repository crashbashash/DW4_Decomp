namespace Gap {
namespace Opt {

igMetaObject *igIterateGraph::_Meta;
igMetaField *igIterateGraph::k_currentPath;
igMetaField *igIterateGraph::k_currentIndices;
igMetaField *igIterateGraph::k_actorSkinIterationState;

igIterateGraph *igIterateGraph::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (igIterateGraph *)_Meta->createInstance(pool);
}

igMetaObject *igIterateGraph::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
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
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igIterateGraph::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igIterateGraph::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igNonRefCountedNodeList::arkRegister, igIntList::arkRegister, 0 };

    BaseLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igIterator::arkRegisterInternal,
        igIterator::getClassMeta,
        getClassMetaSafe,
        "igIterateGraph",
        sizeof(igIterateGraph),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void igIterateGraph::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igBoolMetaField::_instantiateFromPool };
    static const char *names[] = { "_currentPath", "_currentIndices", "_actorSkinIterationState" };
    static igMetaField **enumStorage[] = { &k_currentPath, &k_currentIndices, &k_actorSkinIterationState };
    static int offsets[] = { 12, 16, 8 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 3);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 0);
        metaField->_metaObject = igNonRefCountedNodeList::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 1);
        metaField->_metaObject = igIntList::getClassTypeLazy();
        metaField->_construct = 1;
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}
