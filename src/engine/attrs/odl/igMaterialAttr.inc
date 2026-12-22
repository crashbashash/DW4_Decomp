namespace Gap {
namespace Attrs {

igMetaObject *igMaterialAttr::_Meta;
igMetaField *igMaterialAttr::k_shininess;
igMetaField *igMaterialAttr::k_diffuse;
igMetaField *igMaterialAttr::k_ambient;
igMetaField *igMaterialAttr::k_emission;
igMetaField *igMaterialAttr::k_specular;
igMetaField *igMaterialAttr::k_flags;

igMetaObject *igMaterialAttr::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igMaterialAttr::retrieveVTablePointer()
{
    igMaterialAttr temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igMaterialAttr::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igMaterialAttr::arkRegisterInternal()
{
    AttrsLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igVisualAttribute::arkRegisterInternal,
        igVisualAttribute::getClassMeta,
        getClassMetaSafe,
        "igMaterialAttr",
        sizeof(igMaterialAttr),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        0
    );
}

void igMaterialAttr::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igFloatMetaField::_instantiateFromPool, (FieldFactory)igVec4fMetaField::_instantiateFromPool, (FieldFactory)igVec4fMetaField::_instantiateFromPool, (FieldFactory)igVec4fMetaField::_instantiateFromPool, (FieldFactory)igVec4fMetaField::_instantiateFromPool, (FieldFactory)igUnsignedIntMetaField::_instantiateFromPool };
    static const char *names[] = { "_shininess", "_diffuse", "_ambient", "_emission", "_specular", "_flags" };
    static igMetaField **enumStorage[] = { &k_shininess, &k_diffuse, &k_ambient, &k_emission, &k_specular, &k_flags };
    static int offsets[] = { 12, 16, 32, 48, 64, 80 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 6);
    {
        igVec4fMetaField *metaField = (igVec4fMetaField *)metaObject->getIndexedMetaField(start + 1);
        metaField->setDefault(igVec4f(0.0f, 0.0f, 0.0f, 1.0f));
    }
    {
        igVec4fMetaField *metaField = (igVec4fMetaField *)metaObject->getIndexedMetaField(start + 2);
        metaField->setDefault(igVec4f(0.0f, 0.0f, 0.0f, 1.0f));
    }
    {
        igVec4fMetaField *metaField = (igVec4fMetaField *)metaObject->getIndexedMetaField(start + 3);
        metaField->setDefault(igVec4f(0.0f, 0.0f, 0.0f, 1.0f));
    }
    {
        igVec4fMetaField *metaField = (igVec4fMetaField *)metaObject->getIndexedMetaField(start + 4);
        metaField->setDefault(igVec4f(0.0f, 0.0f, 0.0f, 1.0f));
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}
