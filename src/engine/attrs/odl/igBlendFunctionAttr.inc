namespace Gap {
namespace Attrs {

igMetaEnum *igBlendFunctionAttr::BLENDING_FUNCTION_ALPHA_PSX2_Meta;
igMetaEnum *igBlendFunctionAttr::BLENDING_FUNCTION_COLOR_PSX2_Meta;
igMetaObject *igBlendFunctionAttr::_Meta;
igMetaField *igBlendFunctionAttr::k_src;
igMetaField *igBlendFunctionAttr::k_dst;
igMetaField *igBlendFunctionAttr::k_eq;
igMetaField *igBlendFunctionAttr::k_blendEquationExt;
igMetaField *igBlendFunctionAttr::k_blendConstant;
igMetaField *igBlendFunctionAttr::k_blendStage;
igMetaField *igBlendFunctionAttr::k_blendConstantFloat;
igMetaField *igBlendFunctionAttr::k_blendA;
igMetaField *igBlendFunctionAttr::k_blendB;
igMetaField *igBlendFunctionAttr::k_blendC;
igMetaField *igBlendFunctionAttr::k_blendD;
}
}

static const char *g_igBlendFunctionAttr_alphaPsx2Names[] = {
    "IG_BLENDING_ALPHA_SOURCE",
    "IG_BLENDING_ALPHA_DESTINATION",
    "IG_BLENDING_ALPHA_FIX",
};

static int g_igBlendFunctionAttr_alphaPsx2Values[] = {
    0,
    1,
    2,
};

namespace Gap {
namespace Attrs {

igMetaEnum *igBlendFunctionAttr::getBLENDING_FUNCTION_ALPHA_PSX2MetaEnum() {
    if (BLENDING_FUNCTION_ALPHA_PSX2_Meta == 0) {
        BLENDING_FUNCTION_ALPHA_PSX2_Meta = igMetaEnum::createMetaEnum("BLENDING_FUNCTION_ALPHA_PSX2", g_igBlendFunctionAttr_alphaPsx2Names, g_igBlendFunctionAttr_alphaPsx2Values, 3);
    }
    return BLENDING_FUNCTION_ALPHA_PSX2_Meta;
}
}
}

static const char *g_igBlendFunctionAttr_colorPsx2Names[] = {
    "IG_BLENDING_COLOR_SOURCE",
    "IG_BLENDING_COLOR_DESTINATION",
    "IG_BLENDING_COLOR_ZERO",
};

static int g_igBlendFunctionAttr_colorPsx2Values[] = {
    0,
    1,
    2,
};

namespace Gap {
namespace Attrs {

igMetaEnum *igBlendFunctionAttr::getBLENDING_FUNCTION_COLOR_PSX2MetaEnum() {
    if (BLENDING_FUNCTION_COLOR_PSX2_Meta == 0) {
        BLENDING_FUNCTION_COLOR_PSX2_Meta = igMetaEnum::createMetaEnum("BLENDING_FUNCTION_COLOR_PSX2", g_igBlendFunctionAttr_colorPsx2Names, g_igBlendFunctionAttr_colorPsx2Values, 3);
    }
    return BLENDING_FUNCTION_COLOR_PSX2_Meta;
}

igBlendFunctionAttr *igBlendFunctionAttr::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (igBlendFunctionAttr *)_Meta->createInstance(pool);
}

igMetaObject *igBlendFunctionAttr::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *igBlendFunctionAttr::getClassTypeSafe()
{
    if (_Meta == 0 || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igBlendFunctionAttr::retrieveVTablePointer()
{
    igBlendFunctionAttr temporary;
    return *(void **)((char *)&temporary + ArkCore->getVTableOffset());
}

void igBlendFunctionAttr::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igBlendFunctionAttr::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igBlendEquationExt::arkRegister, 0 };

    _libIGAttrs_Init();
    return igArkRegister(
        false,
        &_Meta,
        igVisualAttribute::arkRegisterInternal,
        igVisualAttribute::getClassMeta,
        getClassMetaSafe,
        "igBlendFunctionAttr",
        sizeof(igBlendFunctionAttr),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}
}
}

namespace Gap {
namespace Attrs {

void igBlendFunctionAttr::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igEnumMetaField::_instantiateFromPool, (FieldFactory)igEnumMetaField::_instantiateFromPool, (FieldFactory)igEnumMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igUnsignedCharMetaField::_instantiateFromPool, (FieldFactory)igShortMetaField::_instantiateFromPool, (FieldFactory)igFloatMetaField::_instantiateFromPool, (FieldFactory)igEnumMetaField::_instantiateFromPool, (FieldFactory)igEnumMetaField::_instantiateFromPool, (FieldFactory)igEnumMetaField::_instantiateFromPool, (FieldFactory)igEnumMetaField::_instantiateFromPool };
    static const char *names[] = { "_src", "_dst", "_eq", "_blendEquationExt", "_blendConstant", "_blendStage", "_blendConstantFloat", "_blendA", "_blendB", "_blendC", "_blendD" };
    static igMetaField **enumStorage[] = { &k_src, &k_dst, &k_eq, &k_blendEquationExt, &k_blendConstant, &k_blendStage, &k_blendConstantFloat, &k_blendA, &k_blendB, &k_blendC, &k_blendD };
    static int offsets[] = { 12, 16, 20, 24, 28, 30, 32, 36, 40, 44, 48 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 11);
    {
        igEnumMetaField *metaField = (igEnumMetaField *)metaObject->getIndexedMetaField(start + 0);
        metaField->setDefault(4);
        metaField->_getMetaEnumFunction = IG_GFX_BLENDING_FUNCTION_GetMetaEnum;
    }
    {
        igEnumMetaField *metaField = (igEnumMetaField *)metaObject->getIndexedMetaField(start + 1);
        metaField->setDefault(5);
        metaField->_getMetaEnumFunction = IG_GFX_BLENDING_FUNCTION_GetMetaEnum;
    }
    {
        igEnumMetaField *metaField = (igEnumMetaField *)metaObject->getIndexedMetaField(start + 2);
        metaField->setDefault(0);
        metaField->_getMetaEnumFunction = igMetaEnum_GetEmpty;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 3);
        metaField->_metaObject = igBlendEquationExt::getClassTypeLazy();
        metaField->_deepCopyMethod = igMetaField::kCopyByReference;
        metaField->_shallowCopyMethod = igMetaField::kCopyByReference;
        metaField->_isAlikeShallowMethod = 3;
    }
    {
        igUnsignedCharMetaField *metaField = (igUnsignedCharMetaField *)metaObject->getIndexedMetaField(start + 4);
        metaField->setDefault(0);
    }
    {
        igShortMetaField *metaField = (igShortMetaField *)metaObject->getIndexedMetaField(start + 5);
        metaField->_invarianceFunction = igBlendFunctionAttr::synchronizeCachedUnitID;
    }
    {
        igFloatMetaField *metaField = (igFloatMetaField *)metaObject->getIndexedMetaField(start + 6);
        metaField->setDefault(0.0f);
        metaField->_persistent = 0;
        metaField->_invarianceFunction = igBlendFunctionAttr::constantChanged;
    }
    {
        igEnumMetaField *metaField = (igEnumMetaField *)metaObject->getIndexedMetaField(start + 7);
        metaField->setDefault(0);
        metaField->_getMetaEnumFunction = igBlendFunctionAttr::getBLENDING_FUNCTION_COLOR_PSX2MetaEnum;
    }
    {
        igEnumMetaField *metaField = (igEnumMetaField *)metaObject->getIndexedMetaField(start + 8);
        metaField->setDefault(2);
        metaField->_getMetaEnumFunction = igBlendFunctionAttr::getBLENDING_FUNCTION_COLOR_PSX2MetaEnum;
    }
    {
        igEnumMetaField *metaField = (igEnumMetaField *)metaObject->getIndexedMetaField(start + 9);
        metaField->setDefault(2);
        metaField->_getMetaEnumFunction = igBlendFunctionAttr::getBLENDING_FUNCTION_ALPHA_PSX2MetaEnum;
    }
    {
        igEnumMetaField *metaField = (igEnumMetaField *)metaObject->getIndexedMetaField(start + 10);
        metaField->setDefault(1);
        metaField->_getMetaEnumFunction = igBlendFunctionAttr::getBLENDING_FUNCTION_COLOR_PSX2MetaEnum;
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}
