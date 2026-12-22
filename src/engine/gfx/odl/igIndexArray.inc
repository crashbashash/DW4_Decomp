namespace Gap {
namespace Gfx {

igMetaObject *igIndexArray::_Meta;
igMetaField *igIndexArray::k_indexData;
igMetaField *igIndexArray::k_numIndices;
igMetaField *igIndexArray::k_dataSize;
igMetaField *igIndexArray::k_usageFlags;
igMetaField *igIndexArray::k_memPool;

igMetaObject *igIndexArray::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *igIndexArray::getClassTypeSafe()
{
    if (_Meta == 0 || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void igIndexArray::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igIndexArray::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igMemoryPool::arkRegister, 0 };

    _libIGGfx_Init();
    return igArkRegister(
        true,
        &_Meta,
        igObject::arkRegisterInternal,
        igObject::getClassMeta,
        getClassMetaSafe,
        "igIndexArray",
        sizeof(igIndexArray),
        0,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void igIndexArray::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igMemoryRefMetaField::_instantiateFromPool, (FieldFactory)igUnsignedIntMetaField::_instantiateFromPool, (FieldFactory)igEnumMetaField::_instantiateFromPool, (FieldFactory)igUnsignedIntMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool };
    static const char *names[] = { "_indexData", "_numIndices", "_dataSize", "_usageFlags", "_memPool" };
    static igMetaField **enumStorage[] = { &k_indexData, &k_numIndices, &k_dataSize, &k_usageFlags, &k_memPool };
    static int offsets[] = { 12, 16, 20, 24, 8 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 5);
    {
        igMemoryRefMetaField *metaField = (igMemoryRefMetaField *)metaObject->getIndexedMetaField(start + 0);
        metaField->_memType = igUnsignedCharMetaField::getMetaField();
        metaField->_destruct = 1;
        metaField->_releaseOnCopy = 1;
        metaField->_releaseOnReset = 1;
    }
    {
        igEnumMetaField *metaField = (igEnumMetaField *)metaObject->getIndexedMetaField(start + 2);
        metaField->setDefault(0);
        metaField->_getMetaEnumFunction = IG_GFX_INDEX_DATA_SIZE_GetMetaEnum;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 4);
        metaField->_metaObject = igMemoryPool::getClassTypeLazy();
        metaField->_resetMethod = igMetaField::kResetByNoReset;
        metaField->_persistent = 0;
        metaField->_deepCopyMethod = igMetaField::kCopyByReference;
        metaField->_shallowCopyMethod = igMetaField::kCopyByReference;
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
    _Meta->_abstractProxy = igPsx2IndexArray::getClassMetaSafe;
}
}
}
