namespace Gap {
namespace Gfx {

igMetaObject *igPsx2DisableExt::_Meta;
igMetaField *igPsx2DisableExt::k_context;

void igDisableExt::arkRegisterInitialize()
{
    igMetaObject *metaObject = _Meta;	// cache in a local variable

    *(void (**)())&metaObject->_abstractProxy = (void (*)())Gap::Gfx::igPsx2DisableExt::getClassMetaSafe;
}
}
}

