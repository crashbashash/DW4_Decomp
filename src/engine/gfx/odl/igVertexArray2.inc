namespace Gap {
namespace Gfx {

igMetaObject *igVertexArray2::_Meta;
igMetaField *igVertexArray2::k_objList;
igMetaField *igVertexArray2::k_vertexStream;
igMetaField *igVertexArray2::k_internalBuffer;

igVertexArray2 *igVertexArray2::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (igVertexArray2 *)_Meta->createInstance(pool);
}

igMetaObject *igVertexArray2::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *igVertexArray2::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igVertexArray2::retrieveVTablePointer()
{
    igVertexArray2 temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igVertexArray2::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igVertexArray2::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igObjectList::arkRegister, igVertexStream::arkRegister, igObject::arkRegister, 0 };

    GfxLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igNamedObject::arkRegisterInternal,
        igNamedObject::getClassMeta,
        getClassMetaSafe,
        "igVertexArray2",
        sizeof(igVertexArray2),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void igVertexArray2::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool };
    static const char *names[] = { "_objList", "_vertexStream", "_internalBuffer" };
    static igMetaField **enumStorage[] = { &k_objList, &k_vertexStream, &k_internalBuffer };
    static int offsets[] = { 16, 20, 12 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 3);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 0);
        metaField->_metaObject = igObjectList::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 1);
        metaField->_metaObject = igVertexStream::getClassTypeLazy();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 2);
        metaField->_metaObject = igObject::getClassMeta();
        metaField->_persistent = 0;
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
    _Meta->_abstractProxy = igPsx2VertexArray2::getClassMetaSafe;
}
}
}
