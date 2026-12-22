namespace Gap {
namespace Attrs {

igMetaEnum *igTextureCubeAttr::ApplyType_Meta;
igMetaObject *igTextureCubeAttr::_Meta;
igMetaField *igTextureCubeAttr::k_cubeImage;
igMetaField *igTextureCubeAttr::k_applyType;
igMetaField *igTextureCubeAttr::k_unused;
}
}

static const char *g_igTextureCubeAttr_applyTypeNames[] = {
    "NOT_SET",
    "CUBE_MAP",
    "SPHERE_MAP",
};

static int g_igTextureCubeAttr_applyTypeValues[] = {
    0,
    1,
    2,
};

namespace Gap {
namespace Attrs {

igMetaEnum *igTextureCubeAttr::getApplyTypeMetaEnum() {
    if (ApplyType_Meta == 0) {
        ApplyType_Meta = igMetaEnum::createMetaEnum("ApplyType", g_igTextureCubeAttr_applyTypeNames, g_igTextureCubeAttr_applyTypeValues, 3);
    }
    return ApplyType_Meta;
}

igMetaObject *igTextureCubeAttr::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *igTextureCubeAttr::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igTextureCubeAttr::retrieveVTablePointer()
{
    igTextureCubeAttr temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igTextureCubeAttr::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igTextureCubeAttr::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igImage::arkRegister, 0 };

    AttrsLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igTextureAttr::arkRegisterInternal,
        igTextureAttr::getClassMeta,
        getClassMetaSafe,
        "igTextureCubeAttr",
        sizeof(igTextureCubeAttr),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void igTextureCubeAttr::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igObjectRefArrayMetaField::_instantiateFromPool, (FieldFactory)igEnumMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool };
    static const char *names[] = { "_cubeImage", "_applyType", "_unused" };
    static igMetaField **enumStorage[] = { &k_cubeImage, &k_applyType, &k_unused };
    static int offsets[] = { 72, 96, 100 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 3);
    {
        igObjectRefArrayMetaField *metaField = (igObjectRefArrayMetaField *)metaObject->getIndexedMetaField(start + 0);
        metaField->_metaObject = igImage::getClassTypeLazy();
        metaField->_num = 6;
    }
    {
        igEnumMetaField *metaField = (igEnumMetaField *)metaObject->getIndexedMetaField(start + 1);
        metaField->setDefault(0);
        metaField->_getMetaEnumFunction = igTextureCubeAttr::getApplyTypeMetaEnum;
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}
