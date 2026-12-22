namespace Gap {
namespace Gfx {

igMetaObject *igClut::_Meta;
igMetaField *igClut::k_fmt;
igMetaField *igClut::k_numEntries;
igMetaField *igClut::k_stride;
igMetaField *igClut::k_pData;
igMetaField *igClut::k_clutSize;
igMetaField *igClut::k_clutDirty;
igMetaField *igClut::k_isAlphaScaled;

igClut *igClut::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (igClut *)_Meta->createInstance(pool);
}

igMetaObject *igClut::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *igClut::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igClut::retrieveVTablePointer()
{
    igClut temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igClut::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igClut::arkRegisterInternal()
{
    GfxLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igObject::arkRegisterInternal,
        igObject::getClassMeta,
        getClassMetaSafe,
        "igClut",
        sizeof(igClut),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        0
    );
}
}
}

namespace Gap {
namespace Gfx {

void igClut::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igEnumMetaField::_instantiateFromPool, (FieldFactory)igUnsignedIntMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igMemoryRefMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igBoolMetaField::_instantiateFromPool, (FieldFactory)igBoolMetaField::_instantiateFromPool };
    static const char *names[] = { "_fmt", "_numEntries", "_stride", "_pData", "_clutSize", "_clutDirty", "_isAlphaScaled" };
    static igMetaField **enumStorage[] = { &k_fmt, &k_numEntries, &k_stride, &k_pData, &k_clutSize, &k_clutDirty, &k_isAlphaScaled };
    static int offsets[] = { 8, 12, 16, 20, 24, 28, 29 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 7);
    {
        igEnumMetaField *metaField = (igEnumMetaField *)metaObject->getIndexedMetaField(start + 0);
        metaField->setDefault(-1);
        metaField->_getMetaEnumFunction = igMetaEnum_GetEmpty;
    }
    {
        igIntMetaField *metaField = (igIntMetaField *)metaObject->getIndexedMetaField(start + 2);
        metaField->setDefault(-1);
    }
    {
        igMemoryRefMetaField *metaField = (igMemoryRefMetaField *)metaObject->getIndexedMetaField(start + 3);
        metaField->_memType = igUnsignedCharMetaField::getMetaField();
    }
    {
        igIntMetaField *metaField = (igIntMetaField *)metaObject->getIndexedMetaField(start + 4);
        metaField->setDefault(-1);
    }
    {
        igBoolMetaField *metaField = (igBoolMetaField *)metaObject->getIndexedMetaField(start + 5);
        metaField->setDefault(1);
        metaField->_persistent = 0;
    }
    {
        igBoolMetaField *metaField = (igBoolMetaField *)metaObject->getIndexedMetaField(start + 6);
        metaField->_persistent = 0;
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
    _Meta->_abstractProxy = igPsx2Clut::getClassMetaSafe;
}
}
}
