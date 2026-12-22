namespace Gap {
namespace Gfx {

igMetaObject *igVertexArray1_1::_Meta;
igMetaField *igVertexArray1_1::k_vertexFormat;
igMetaField *igVertexArray1_1::k_blendWeights;
igMetaField *igVertexArray1_1::k_blendIndices;
igMetaField *igVertexArray1_1::k_blendIndex;
igMetaField *igVertexArray1_1::k_pointSpriteSize;
igMetaField *igVertexArray1_1::k_memPool;

igVertexArray1_1 *igVertexArray1_1::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (igVertexArray1_1 *)_Meta->createInstance(pool);
}

igMetaObject *igVertexArray1_1::getClassTypeSafe()
{
    if (_Meta == 0 || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void igVertexArray1_1::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igVertexArray1_1::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igMemoryPool::arkRegister, 0 };

    _libIGGfx_Init();
    return igArkRegister(
        true,
        &_Meta,
        igVertexArray::arkRegisterInternal,
        igVertexArray::getClassMeta,
        getClassMetaSafe,
        "igVertexArray1_1",
        sizeof(igVertexArray1_1),
        0,
        &arkRegisterInitialize,
        igVertexArray1_1::arkRegisterUser,
        regFunctions
    );
}

void igVertexArray1_1::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igStructMetaField::_instantiateFromPool, (FieldFactory)igMemoryRefMetaField::_instantiateFromPool, (FieldFactory)igMemoryRefMetaField::_instantiateFromPool, (FieldFactory)igUnsignedIntMetaField::_instantiateFromPool, (FieldFactory)igMemoryRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool };
    static const char *names[] = { "_vertexFormat", "_blendWeights", "_blendIndices", "_blendIndex", "_pointSpriteSize", "_memPool" };
    static igMetaField **enumStorage[] = { &k_vertexFormat, &k_blendWeights, &k_blendIndices, &k_blendIndex, &k_pointSpriteSize, &k_memPool };
    static int offsets[] = { 28, 32, 36, 40, 44, 24 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 6);
    {
        igStructMetaField *metaField = (igStructMetaField *)metaObject->getIndexedMetaField(start + 0);
        metaField->_size = 4;
    }
    {
        igMemoryRefMetaField *metaField = (igMemoryRefMetaField *)metaObject->getIndexedMetaField(start + 1);
        metaField->_memType = igFloatMetaField::getMetaField();
        metaField->_destruct = 1;
        metaField->_releaseOnCopy = 1;
        metaField->_releaseOnReset = 1;
    }
    {
        igMemoryRefMetaField *metaField = (igMemoryRefMetaField *)metaObject->getIndexedMetaField(start + 2);
        metaField->_memType = igUnsignedCharMetaField::getMetaField();
        metaField->_destruct = 1;
        metaField->_releaseOnCopy = 1;
        metaField->_releaseOnReset = 1;
    }
    {
        igUnsignedIntMetaField *metaField = (igUnsignedIntMetaField *)metaObject->getIndexedMetaField(start + 3);
        metaField->_persistent = 0;
    }
    {
        igMemoryRefMetaField *metaField = (igMemoryRefMetaField *)metaObject->getIndexedMetaField(start + 4);
        metaField->_memType = igFloatMetaField::getMetaField();
        metaField->_destruct = 1;
        metaField->_releaseOnCopy = 1;
        metaField->_releaseOnReset = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 5);
        metaField->_metaObject = igMemoryPool::getClassTypeLazy();
        metaField->_resetMethod = igMetaField::kResetByNoReset;
        metaField->_persistent = 0;
        metaField->_deepCopyMethod = igMetaField::kCopyByReference;
        metaField->_shallowCopyMethod = igMetaField::kCopyByReference;
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
    _Meta->_abstractProxy = igPsx2VertexArray1_1::getClassMetaSafe;
}

void igVertexArray1_1::arkRegisterUser()
{
    userRegister();
}
}
}
