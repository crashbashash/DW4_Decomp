namespace Gap {
namespace Bec {

igMetaObject *beNDMWMdlPEBase::_Meta;

igMetaObject *beNDMWMdlPEBase::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void beNDMWMdlPEBase::arkRegister()
{
    igMetaObject_RunStaticInit(arkRegisterInternal);
}

CallbackArray *beNDMWMdlPEBase::arkRegisterInternal()
{
    NdmwLibrary_MarkRegistered();
    return igMetaObject_RegisterClass(
        true,
        &_Meta,
        Gap::Bec::beModelCtrl::arkRegisterInternal,
        Gap::Bec::beModelCtrl::getClassMeta,
        (igMetaObjectCallback)getClassMetaSafe,
        "beNDMWMdlPEBase",
        sizeof(beNDMWMdlPEBase),
        0,
        0,
        0,
        0
    );
}
}
}

