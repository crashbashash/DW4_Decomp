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
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beNDMWMdlPEBase::arkRegisterInternal()
{
    NdmwLibrary_MarkRegistered();
    return igArkRegister(
        true,
        &_Meta,
        beModelCtrl::arkRegisterInternal,
        beModelCtrl::getClassMeta,
        getClassMetaSafe,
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

