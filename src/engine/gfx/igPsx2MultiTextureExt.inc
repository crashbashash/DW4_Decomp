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

void igMultiTextureExt::arkRegisterInitialize()
{
    igMetaObject *metaObject = _Meta;	// cache in a local variable

    *(void (**)())&metaObject->_abstractProxy = (void (*)())Gap::Gfx::igPsx2MultiTextureExt::getClassMetaSafe;
}
}
}

