namespace Gap {
namespace Attrs {

igMetaObject *igStencilFunctionAttr::_Meta;
igMetaField *igStencilFunctionAttr::k_refVal;
igMetaField *igStencilFunctionAttr::k_func;
igMetaField *igStencilFunctionAttr::k_writeMask;
igMetaField *igStencilFunctionAttr::k_readMask;
igMetaField *igStencilFunctionAttr::k_stenFailOp;
igMetaField *igStencilFunctionAttr::k_stenPassZPassOp;
igMetaField *igStencilFunctionAttr::k_stenPassZFailOp;

igStencilFunctionAttr *igStencilFunctionAttr::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (igStencilFunctionAttr *)_Meta->createInstance(pool);
}

igMetaObject *igStencilFunctionAttr::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igStencilFunctionAttr::retrieveVTablePointer()
{
    igStencilFunctionAttr temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igStencilFunctionAttr::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igStencilFunctionAttr::arkRegisterInternal()
{
    AttrsLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igVisualAttribute::arkRegisterInternal,
        igVisualAttribute::getClassMeta,
        getClassMetaSafe,
        "igStencilFunctionAttr",
        sizeof(igStencilFunctionAttr),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        0
    );
}
}
}

namespace Gap {
namespace Attrs {

void igStencilFunctionAttr::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igUnsignedIntMetaField::_instantiateFromPool, (FieldFactory)igEnumMetaField::_instantiateFromPool, (FieldFactory)igUnsignedIntMetaField::_instantiateFromPool, (FieldFactory)igUnsignedIntMetaField::_instantiateFromPool, (FieldFactory)igEnumMetaField::_instantiateFromPool, (FieldFactory)igEnumMetaField::_instantiateFromPool, (FieldFactory)igEnumMetaField::_instantiateFromPool };
    static const char *names[] = { "_refVal", "_func", "_writeMask", "_readMask", "_stenFailOp", "_stenPassZPassOp", "_stenPassZFailOp" };
    static igMetaField **enumStorage[] = { &k_refVal, &k_func, &k_writeMask, &k_readMask, &k_stenFailOp, &k_stenPassZPassOp, &k_stenPassZFailOp };
    static int offsets[] = { 12, 16, 20, 24, 28, 32, 36 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 7);
    {
        igEnumMetaField *metaField = (igEnumMetaField *)metaObject->getIndexedMetaField(start + 1);
        metaField->setDefault(7);
        metaField->_getMetaEnumFunction = IG_GFX_STENCIL_FUNCTION_GetMetaEnum;
    }
    {
        igUnsignedIntMetaField *metaField = (igUnsignedIntMetaField *)metaObject->getIndexedMetaField(start + 2);
        metaField->setDefault(-1);
    }
    {
        igUnsignedIntMetaField *metaField = (igUnsignedIntMetaField *)metaObject->getIndexedMetaField(start + 3);
        metaField->setDefault(-1);
    }
    {
        igEnumMetaField *metaField = (igEnumMetaField *)metaObject->getIndexedMetaField(start + 4);
        metaField->setDefault(0);
        metaField->_getMetaEnumFunction = IG_GFX_STENCIL_OPERATION_GetMetaEnum;
    }
    {
        igEnumMetaField *metaField = (igEnumMetaField *)metaObject->getIndexedMetaField(start + 5);
        metaField->setDefault(0);
        metaField->_getMetaEnumFunction = IG_GFX_STENCIL_OPERATION_GetMetaEnum;
    }
    {
        igEnumMetaField *metaField = (igEnumMetaField *)metaObject->getIndexedMetaField(start + 6);
        metaField->setDefault(0);
        metaField->_getMetaEnumFunction = IG_GFX_STENCIL_OPERATION_GetMetaEnum;
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}
