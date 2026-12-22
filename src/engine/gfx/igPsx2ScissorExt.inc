namespace Gap {
namespace Gfx {

igMetaObject *igPsx2ScissorExt::_Meta;
igMetaField *igPsx2ScissorExt::k_context;
igMetaField *igPsx2ScissorExt::k_scissorEnable;
igMetaField *igPsx2ScissorExt::k_scissorOrgX;
igMetaField *igPsx2ScissorExt::k_scissorOrgY;
igMetaField *igPsx2ScissorExt::k_scissorWidth;
igMetaField *igPsx2ScissorExt::k_scissorHeight;

void igScissorExt::arkRegisterInitialize()
{
    igMetaObject *metaObject = _Meta;	// cache in a local variable

    *(void (**)())&metaObject->_abstractProxy = (void (*)())Gap::Gfx::igPsx2ScissorExt::getClassMetaSafe;
}
}
}

