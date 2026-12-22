namespace Gap {
namespace Gfx {

igMetaObject *igVertexArray::_Meta;
igMetaField *igVertexArray::k_vdata;
igMetaField *igVertexArray::k_numVerts;
igMetaField *igVertexArray::k_vtype;
igMetaField *igVertexArray::k_usageFlags;

igVertexArray *igVertexArray::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (igVertexArray *)_Meta->createInstance(pool);
}

igMetaObject *igVertexArray::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *igVertexArray::getClassTypeSafe()
{
    if (_Meta == 0 || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void igVertexArray::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igVertexArray::arkRegisterInternal()
{
    _libIGGfx_Init();
    return igArkRegister(
        true,
        &_Meta,
        igObject::arkRegisterInternal,
        igObject::getClassMeta,
        getClassMetaSafe,
        "igVertexArray",
        sizeof(igVertexArray),
        0,
        &arkRegisterInitialize,
        0,
        0
    );
}

void igVertexArray::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igMemoryRefMetaField::_instantiateFromPool, (FieldFactory)igUnsignedIntMetaField::_instantiateFromPool, (FieldFactory)igUnsignedIntMetaField::_instantiateFromPool, (FieldFactory)igUnsignedIntMetaField::_instantiateFromPool };
    static const char *names[] = { "_vdata", "_numVerts", "_vtype", "_usageFlags" };
    static igMetaField **enumStorage[] = { &k_vdata, &k_numVerts, &k_vtype, &k_usageFlags };
    static int offsets[] = { 8, 12, 16, 20 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 4);
    {
        igMemoryRefMetaField *metaField = (igMemoryRefMetaField *)metaObject->getIndexedMetaField(start + 0);
        metaField->_memType = igMemoryRefMetaField::getMetaField();
        metaField->_deepCopyMethod = igMetaField::kCopyByValue;
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
    _Meta->_abstractProxy = igPsx2VertexArray1_1::getClassMetaSafe;
}
}
}
