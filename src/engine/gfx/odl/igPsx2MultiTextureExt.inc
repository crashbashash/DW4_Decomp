namespace Gap {
namespace Gfx {

igMetaObject *igPsx2MultiTextureExt::_Meta;
igMetaField *igPsx2MultiTextureExt::k_context;
igMetaField *igPsx2MultiTextureExt::k_blendFunction;
igMetaField *igPsx2MultiTextureExt::k_blendingState;
igMetaField *igPsx2MultiTextureExt::k_blendA;
igMetaField *igPsx2MultiTextureExt::k_blendB;
igMetaField *igPsx2MultiTextureExt::k_blendC;
igMetaField *igPsx2MultiTextureExt::k_blendD;
igMetaField *igPsx2MultiTextureExt::k_blendFIX;
}
}

static const char *g_igPsx2MultiTextureExt_blendingFunctionAlphaPsx2Names[] = {
    "IG_MULTITEXTURE_BLENDING_ALPHA_SOURCE", "IG_MULTITEXTURE_BLENDING_ALPHA_DESTINATION", "IG_MULTITEXTURE_BLENDING_ALPHA_FIX",
};

static int g_igPsx2MultiTextureExt_blendingFunctionAlphaPsx2Values[] = {
    0, 1, 2,
};

namespace Gap {
namespace Gfx {

igMetaEnum *igPsx2MultiTextureExt::BLENDING_FUNCTION_ALPHA_PSX2_Meta;

igMetaEnum *igPsx2MultiTextureExt::getBLENDING_FUNCTION_ALPHA_PSX2MetaEnum()
{
    if (BLENDING_FUNCTION_ALPHA_PSX2_Meta == 0) {
        BLENDING_FUNCTION_ALPHA_PSX2_Meta = (igMetaEnum *)Gap::Core::igMetaEnum::createMetaEnum(
            "BLENDING_FUNCTION_ALPHA_PSX2", g_igPsx2MultiTextureExt_blendingFunctionAlphaPsx2Names, g_igPsx2MultiTextureExt_blendingFunctionAlphaPsx2Values, 3);
    }
    return BLENDING_FUNCTION_ALPHA_PSX2_Meta;
}
}
}

static const char *g_igPsx2MultiTextureExt_blendingFunctionColorPsx2Names[] = {
    "IG_MULTITEXTURE_BLENDING_COLOR_SOURCE", "IG_MULTITEXTURE_BLENDING_COLOR_DESTINATION", "IG_MULTITEXTURE_BLENDING_COLOR_ZERO",
};

static int g_igPsx2MultiTextureExt_blendingFunctionColorPsx2Values[] = {
    0, 1, 2,
};

namespace Gap {
namespace Gfx {

igMetaEnum *igPsx2MultiTextureExt::BLENDING_FUNCTION_COLOR_PSX2_Meta;

igMetaEnum *igPsx2MultiTextureExt::getBLENDING_FUNCTION_COLOR_PSX2MetaEnum()
{
    if (BLENDING_FUNCTION_COLOR_PSX2_Meta == 0) {
        BLENDING_FUNCTION_COLOR_PSX2_Meta = (igMetaEnum *)Gap::Core::igMetaEnum::createMetaEnum(
            "BLENDING_FUNCTION_COLOR_PSX2", g_igPsx2MultiTextureExt_blendingFunctionColorPsx2Names, g_igPsx2MultiTextureExt_blendingFunctionColorPsx2Values, 3);
    }
    return BLENDING_FUNCTION_COLOR_PSX2_Meta;
}
}
}

static const char *g_igPsx2MultiTextureExt_textureFunctionPsx2Names[] = {
    "IG_MULTITEXTURE_FUNCTION_REPLACE", "IG_MULTITEXTURE_FUNCTION_MODULATE_ALPHA", "IG_MULTITEXTURE_FUNCTION_ADD", "IG_MULTITEXTURE_FUNCTION_SUBTRACT",
    "IG_MULTITEXTURE_FUNCTION_DESTINATION_MINUS_SOURCE", "IG_MULTITEXTURE_FUNCTION_MODULATE_ALPHA_ADD_COLOR", "IG_MULTITEXTURE_FUNCTION_MODULATE_ALPHA_SUBTRACT", "IG_MULTITEXTURE_FUNCTION_MODULATE_ALPHA_DESTINATION_MINUS_SOURCE",
    "IG_MULTITEXTURE_FUNCTION_MODULATE_DESTINATION_ALPHA", "IG_MULTITEXTURE_FUNCTION_MODULATE_DESTINATION_ALPHA_ADD_COLOR", "IG_MULTITEXTURE_FUNCTION_MODULATE_DESTINATION_ALPHA_SUBTRACT", "IG_MULTITEXTURE_FUNCTION_MODULATE_DESTINATION_ALPHA_DESTINATION_MINUS_SOURCE",
};

static int g_igPsx2MultiTextureExt_textureFunctionPsx2Values[] = {
    0, 1, 2, 3, 4, 5, 6, 7,
    8, 9, 0xa, 0xb,
};

namespace Gap {
namespace Gfx {

igMetaEnum *igPsx2MultiTextureExt::TEXTURE_FUNCTION_PSX2_Meta;

igMetaEnum *igPsx2MultiTextureExt::getTEXTURE_FUNCTION_PSX2MetaEnum()
{
    if (TEXTURE_FUNCTION_PSX2_Meta == 0) {
        TEXTURE_FUNCTION_PSX2_Meta = (igMetaEnum *)Gap::Core::igMetaEnum::createMetaEnum(
            "TEXTURE_FUNCTION_PSX2", g_igPsx2MultiTextureExt_textureFunctionPsx2Names, g_igPsx2MultiTextureExt_textureFunctionPsx2Values, 12);
    }
    return TEXTURE_FUNCTION_PSX2_Meta;
}

igMetaObject *igPsx2MultiTextureExt::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igPsx2MultiTextureExt::retrieveVTablePointer()
{
    igPsx2MultiTextureExt temporary;
    return *(void **)(((char *)&temporary) + g_objectSystem->vtableProbeOffset);
}

void igPsx2MultiTextureExt::arkRegister()
{
    igMetaObject_RunStaticInit(arkRegisterInternal);
}

CallbackArray *igPsx2MultiTextureExt::arkRegisterInternal()
{
    static igMetaObjectCallback regFunctions[] = { Gap::Gfx::igPsx2VisualContext::arkRegister, 0 };

    GfxLibrary_MarkRegistered();
    return igMetaObject_RegisterClass(
        false,
        &_Meta,
        Gap::Gfx::igMultiTextureExt::arkRegisterInternal,
        Gap::Gfx::igMultiTextureExt::getClassMeta,
        (igMetaObjectCallback)getClassMetaSafe,
        "igPsx2MultiTextureExt",
        sizeof(igPsx2MultiTextureExt),
        (igMetaObjectGetVTableFunction)retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}
}
}

static int g_igPsx2MultiTextureExt_blendBDefault = 2;
static int g_igPsx2MultiTextureExt_blendCDefault = 2;
static int g_igPsx2MultiTextureExt_blendDDefault = 1;

namespace Gap {
namespace Gfx {

void igPsx2MultiTextureExt::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igEnumMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igBoolMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igEnumMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igEnumMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igEnumMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igEnumMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igUnsignedCharMetaField::_instantiateFromPool };
    static const char *names[] = { "_context", "_blendFunction", "_blendingState", "_blendA", "_blendB", "_blendC", "_blendD", "_blendFIX" };
    static igMetaField **enumStorage[] = { &k_context, &k_blendFunction, &k_blendingState, &k_blendA, &k_blendB, &k_blendC, &k_blendD, &k_blendFIX };
    static int offsets[] = { 20, 24, 28, 32, 36, 40, 44, 48 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = igMetaObject_GetFieldCount(metaObject);

    igMetaObject_CreateFields(metaObject, instFuncs, 8);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 0);
        metaField->_metaObject = (int)Gap::Gfx::igPsx2VisualContext::getClassTypeLazy();
        metaField->_refCounted = 0;
    }
    {
        igEnumMetaField *metaField = (igEnumMetaField *)igMetaObject_GetFieldAt(metaObject, start + 1);
        metaField->setDefault(0);
        *(void (**)())&metaField->_getMetaEnumFunction = (void (*)())Gap::Gfx::igPsx2MultiTextureExt::getTEXTURE_FUNCTION_PSX2MetaEnum;
    }
    {
        igEnumMetaField *metaField = (igEnumMetaField *)igMetaObject_GetFieldAt(metaObject, start + 3);
        metaField->setDefault(0);
        *(void (**)())&metaField->_getMetaEnumFunction = (void (*)())Gap::Gfx::igPsx2MultiTextureExt::getBLENDING_FUNCTION_COLOR_PSX2MetaEnum;
    }
    {
        igEnumMetaField *metaField = (igEnumMetaField *)igMetaObject_GetFieldAt(metaObject, start + 4);
        metaField->setDefault(2);
        *(void (**)())&metaField->_getMetaEnumFunction = (void (*)())Gap::Gfx::igPsx2MultiTextureExt::getBLENDING_FUNCTION_COLOR_PSX2MetaEnum;
    }
    {
        igEnumMetaField *metaField = (igEnumMetaField *)igMetaObject_GetFieldAt(metaObject, start + 5);
        metaField->setDefault(2);
        *(void (**)())&metaField->_getMetaEnumFunction = (void (*)())Gap::Gfx::igPsx2MultiTextureExt::getBLENDING_FUNCTION_ALPHA_PSX2MetaEnum;
    }
    {
        igEnumMetaField *metaField = (igEnumMetaField *)igMetaObject_GetFieldAt(metaObject, start + 6);
        metaField->setDefault(1);
        *(void (**)())&metaField->_getMetaEnumFunction = (void (*)())Gap::Gfx::igPsx2MultiTextureExt::getBLENDING_FUNCTION_COLOR_PSX2MetaEnum;
    }
    {
        igUnsignedCharMetaField *metaField = (igUnsignedCharMetaField *)igMetaObject_GetFieldAt(metaObject, start + 7);
        metaField->setDefault(128);
    }
    igMetaObject_NameFields(metaObject, names, enumStorage, offsets, start);
}
}
}
