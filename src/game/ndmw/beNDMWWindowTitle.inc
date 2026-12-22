namespace Gap {
namespace Bec {

igMetaObject *beNDMWWindowTitle::_Meta;

igMetaObject *beNDMWWindowTitle::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void beNDMWWindowTitle::arkRegister()
{
    igMetaObject_RunStaticInit(arkRegisterInternal);
}

CallbackArray *beNDMWWindowTitle::arkRegisterInternal()
{
    NdmwLibrary_MarkRegistered();
    return igMetaObject_RegisterClass(
        true,
        &_Meta,
        Gap::Bec::beNDMWWindow::arkRegisterInternal,
        Gap::Bec::beNDMWWindow::getClassMeta,
        (igMetaObjectCallback)getClassMetaSafe,
        "beNDMWWindowTitle",
        sizeof(beNDMWWindowTitle),
        0,
        0,
        0,
        0
    );
}
}
}

