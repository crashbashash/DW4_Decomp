namespace Gap {
namespace Core {

igMetaObject *igContextExt::_Meta;

igMetaObject *igContextExt::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void igContextExt::arkRegister()
{
    igMetaObject_RunStaticInit(arkRegisterInternal);
}

CallbackArray *igContextExt::arkRegisterInternal()
{
    CoreLibrary_MarkRegistered();
    return igMetaObject_RegisterClass(
        true,
        &_Meta,
        Gap::Core::igContext::arkRegisterInternal,
        Gap::Core::igContext::getClassMeta,
        (igMetaObjectCallback)getClassMetaSafe,
        "igContextExt",
        sizeof(igContextExt),
        0,
        0,
        0,
        0
    );
}
}
}

