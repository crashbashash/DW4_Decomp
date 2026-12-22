namespace Gap {
namespace Attrs {

igMetaObject *igTextureFunctionAttr::_Meta;
igMetaField *igTextureFunctionAttr::k_mode;
igMetaField *igTextureFunctionAttr::k_unitID;
igMetaField *igTextureFunctionAttr::k_arg0;
igMetaField *igTextureFunctionAttr::k_arg1;
igMetaField *igTextureFunctionAttr::k_type;
igMetaField *igTextureFunctionAttr::k_call_state;
igMetaField *igTextureFunctionAttr::k_functionType;

igTextureFunctionAttr *igTextureFunctionAttr::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (igTextureFunctionAttr *)_Meta->createInstance(pool);
}

igMetaObject *igTextureFunctionAttr::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *igTextureFunctionAttr::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igTextureFunctionAttr::retrieveVTablePointer()
{
    igTextureFunctionAttr temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igTextureFunctionAttr::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igTextureFunctionAttr::arkRegisterInternal()
{
    AttrsLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igVisualAttribute::arkRegisterInternal,
        igVisualAttribute::getClassMeta,
        getClassMetaSafe,
        "igTextureFunctionAttr",
        sizeof(igTextureFunctionAttr),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        arkRegisterUser,
        0
    );
}
}
}

namespace Gap {
namespace Attrs {

void igTextureFunctionAttr::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igEnumMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igEnumMetaField::_instantiateFromPool, (FieldFactory)igEnumMetaField::_instantiateFromPool, (FieldFactory)igEnumMetaField::_instantiateFromPool, (FieldFactory)igUnsignedCharMetaField::_instantiateFromPool, (FieldFactory)igEnumMetaField::_instantiateFromPool };
    static const char *names[] = { "_mode", "_unitID", "_arg0", "_arg1", "_type", "_call_state", "_functionType" };
    static igMetaField **enumStorage[] = { &k_mode, &k_unitID, &k_arg0, &k_arg1, &k_type, &k_call_state, &k_functionType };
    static int offsets[] = { 12, 16, 20, 24, 28, 32, 36 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 7);
    {
        igEnumMetaField *metaField = (igEnumMetaField *)metaObject->getIndexedMetaField(start + 0);
        metaField->setDefault(1);
        metaField->_getMetaEnumFunction = igMetaEnum_GetEmpty;
    }
    {
        igIntMetaField *metaField = (igIntMetaField *)metaObject->getIndexedMetaField(start + 1);
        metaField->_invarianceFunction = igTextureFunctionAttr::synchronizeCachedUnitID;
    }
    {
        igEnumMetaField *metaField = (igEnumMetaField *)metaObject->getIndexedMetaField(start + 2);
        metaField->_getMetaEnumFunction = TEXTURE_ARGUMENT_GetMetaEnum;
    }
    {
        igEnumMetaField *metaField = (igEnumMetaField *)metaObject->getIndexedMetaField(start + 3);
        metaField->_getMetaEnumFunction = TEXTURE_ARGUMENT_GetMetaEnum;
    }
    {
        igEnumMetaField *metaField = (igEnumMetaField *)metaObject->getIndexedMetaField(start + 4);
        metaField->_getMetaEnumFunction = TEXTURE_STAGE_TYPE_GetMetaEnum;
    }
    {
        igUnsignedCharMetaField *metaField = (igUnsignedCharMetaField *)metaObject->getIndexedMetaField(start + 5);
        metaField->setDefault(2);
    }
    {
        igEnumMetaField *metaField = (igEnumMetaField *)metaObject->getIndexedMetaField(start + 6);
        metaField->setDefault(0);
        metaField->_getMetaEnumFunction = TEXTURE_FUNCTION_TYPE_GetMetaEnum;
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}

void igTextureFunctionAttr::arkRegisterUser()
{
    userRegister();
}
}
}
