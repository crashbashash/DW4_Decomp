namespace Gap {
namespace Attrs {

igMetaObject *igClearAttr::_Meta;
igMetaField *igClearAttr::k_clearMode;
igMetaField *igClearAttr::k_color;
igMetaField *igClearAttr::k_accum;
igMetaField *igClearAttr::k_depth;
igMetaField *igClearAttr::k_stencil;
igMetaField *igClearAttr::k_colorPacked;
igMetaField *igClearAttr::k_depthF;

igClearAttr *igClearAttr::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (igClearAttr *)_Meta->createInstance(pool);
}

igMetaObject *igClearAttr::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igClearAttr::retrieveVTablePointer()
{
    igClearAttr temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igClearAttr::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igClearAttr::arkRegisterInternal()
{
    AttrsLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igVisualAttribute::arkRegisterInternal,
        igVisualAttribute::getClassMeta,
        getClassMetaSafe,
        "igClearAttr",
        sizeof(igClearAttr),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        0
    );
}

void igClearAttr::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igUnsignedIntMetaField::_instantiateFromPool, (FieldFactory)igVec4fMetaField::_instantiateFromPool, (FieldFactory)igVec4fMetaField::_instantiateFromPool, (FieldFactory)igDoubleMetaField::_instantiateFromPool, (FieldFactory)igUnsignedIntMetaField::_instantiateFromPool, (FieldFactory)igUnsignedIntMetaField::_instantiateFromPool, (FieldFactory)igFloatMetaField::_instantiateFromPool };
    static const char *names[] = { "_clearMode", "_color", "_accum", "_depth", "_stencil", "_colorPacked", "_depthF" };
    static igMetaField **enumStorage[] = { &k_clearMode, &k_color, &k_accum, &k_depth, &k_stencil, &k_colorPacked, &k_depthF };
    static int offsets[] = { 12, 16, 32, 48, 56, 60, 64 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 7);
    {
        igVec4fMetaField *metaField = (igVec4fMetaField *)metaObject->getIndexedMetaField(start + 1);
        metaField->setDefault(igVec4f(0.0f, 0.0f, 0.0f, 1.0f));
    }
    {
        igVec4fMetaField *metaField = (igVec4fMetaField *)metaObject->getIndexedMetaField(start + 2);
        metaField->setDefault(igVec4f(0.0f, 0.0f, 0.0f, 0.0f));
    }
    {
        igDoubleMetaField *metaField = (igDoubleMetaField *)metaObject->getIndexedMetaField(start + 3);
        metaField->setDefault(1.0);
    }
    {
        igUnsignedIntMetaField *metaField = (igUnsignedIntMetaField *)metaObject->getIndexedMetaField(start + 5);
        metaField->setDefault(-1);
        metaField->_persistent = 0;
    }
    {
        igFloatMetaField *metaField = (igFloatMetaField *)metaObject->getIndexedMetaField(start + 6);
        metaField->setDefault(1.0f);
        metaField->_persistent = 0;
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}
