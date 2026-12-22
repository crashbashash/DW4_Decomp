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
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beNDMWWindowTitle::arkRegisterInternal()
{
    NdmwLibrary_MarkRegistered();
    return igArkRegister(
        true,
        &_Meta,
        beNDMWWindow::arkRegisterInternal,
        beNDMWWindow::getClassMeta,
        getClassMetaSafe,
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

