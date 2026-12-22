igMetaEnum *TEXTURE_FUNCTION_TYPE_GetMetaEnum(void) {
    if (g_igParticleFormat_textureFunctionTypeMetaEnum == 0) {
        g_igParticleFormat_textureFunctionTypeMetaEnum = igMetaEnum::createMetaEnum("TEXTURE_FUNCTION_TYPE", g_igParticleFormat_textureFunctionTypeNames, g_igParticleFormat_textureFunctionTypeValues, 3);
    }
    return g_igParticleFormat_textureFunctionTypeMetaEnum;
}

namespace Gap {
namespace Gfx {

igMetaObject *igMultiTextureExt::_Meta;

igMetaObject *igMultiTextureExt::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void igMultiTextureExt::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igMultiTextureExt::arkRegisterInternal()
{
    GfxLibrary_MarkRegistered();
    return igArkRegister(
        true,
        &_Meta,
        igContextExt::arkRegisterInternal,
        igContextExt::getClassMeta,
        getClassMetaSafe,
        "igMultiTextureExt",
        sizeof(igMultiTextureExt),
        0,
        &arkRegisterInitialize,
        0,
        0
    );
}

void igMultiTextureExt::arkRegisterInitialize()
{
    igMetaObject *metaObject = _Meta;	// cache in a local variable

    metaObject->_abstractProxy = igPsx2MultiTextureExt::getClassMetaSafe;
}
}
}
