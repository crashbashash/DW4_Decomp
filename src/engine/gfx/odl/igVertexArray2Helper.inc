namespace Gap {
namespace Gfx {

igMetaObject *igVertexArray2Helper::_Meta;
igMetaField *igVertexArray2Helper::k_vertexArray;

igVertexArray2Helper *igVertexArray2Helper::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (igVertexArray2Helper *)_Meta->createInstance(pool);
}

igMetaObject *igVertexArray2Helper::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igVertexArray2Helper::retrieveVTablePointer()
{
    igVertexArray2Helper temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igVertexArray2Helper::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igVertexArray2Helper::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igVertexArray2::arkRegister, 0 };

    GfxLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igNamedObject::arkRegisterInternal,
        igNamedObject::getClassMeta,
        getClassMetaSafe,
        "igVertexArray2Helper",
        sizeof(igVertexArray2Helper),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void igVertexArray2Helper::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igObjectRefMetaField::_instantiateFromPool };
    static const char *names[] = { "_vertexArray" };
    static igMetaField **enumStorage[] = { &k_vertexArray };
    static int offsets[] = { 12 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 1);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 0);
        metaField->_metaObject = igVertexArray2::getClassTypeLazy();
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}
