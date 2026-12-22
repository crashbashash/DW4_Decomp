namespace Gap {
namespace Attrs {

igMetaObject *igAlphaFunctionAttr::_Meta;
igMetaField *igAlphaFunctionAttr::k_func;
igMetaField *igAlphaFunctionAttr::k_refValue;

igAlphaFunctionAttr *igAlphaFunctionAttr::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (igAlphaFunctionAttr *)_Meta->createInstance(pool);
}

igMetaObject *igAlphaFunctionAttr::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igAlphaFunctionAttr::retrieveVTablePointer()
{
    igAlphaFunctionAttr temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igAlphaFunctionAttr::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igAlphaFunctionAttr::arkRegisterInternal()
{
    AttrsLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igVisualAttribute::arkRegisterInternal,
        igVisualAttribute::getClassMeta,
        getClassMetaSafe,
        "igAlphaFunctionAttr",
        sizeof(igAlphaFunctionAttr),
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

void igAlphaFunctionAttr::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igEnumMetaField::_instantiateFromPool, (FieldFactory)igFloatMetaField::_instantiateFromPool };
    static const char *names[] = { "_func", "_refValue" };
    static igMetaField **enumStorage[] = { &k_func, &k_refValue };
    static int offsets[] = { 12, 16 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 2);
    {
        igEnumMetaField *metaField = (igEnumMetaField *)metaObject->getIndexedMetaField(start + 0);
        metaField->setDefault(6);
        metaField->_getMetaEnumFunction = IG_GFX_ALPHA_FUNCTION_GetMetaEnum;
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}
