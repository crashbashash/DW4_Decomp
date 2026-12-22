int TEXTURE_FUNCTION_TYPE_GetMetaEnum(void) {
    if (g_igParticleFormat_textureFunctionTypeMetaEnum == 0) {
        g_igParticleFormat_textureFunctionTypeMetaEnum = (igMetaEnum *)Gap::Core::igMetaEnum::createMetaEnum("TEXTURE_FUNCTION_TYPE", g_igParticleFormat_textureFunctionTypeNames, g_igParticleFormat_textureFunctionTypeValues, 3);
    }
    return (int)g_igParticleFormat_textureFunctionTypeMetaEnum;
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
    igMetaObject_RunStaticInit(arkRegisterInternal);
}

CallbackArray *igMultiTextureExt::arkRegisterInternal()
{
    GfxLibrary_MarkRegistered();
    return igMetaObject_RegisterClass(
        true,
        &_Meta,
        Gap::Core::igContextExt::arkRegisterInternal,
        Gap::Core::igContextExt::getClassMeta,
        (igMetaObjectCallback)getClassMetaSafe,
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

    *(void (**)())&metaObject->_abstractProxy = (void (*)())Gap::Gfx::igPsx2MultiTextureExt::getClassMetaSafe;
}
}
}
