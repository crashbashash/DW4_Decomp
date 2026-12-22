namespace Gap {
namespace Opt {

igMetaObject *igLockBase::_Meta;

igMetaObject *igLockBase::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void igLockBase::arkRegister()
{
    igMetaObject_RunStaticInit(arkRegisterInternal);
}

CallbackArray *igLockBase::arkRegisterInternal()
{
    BaseLibrary_MarkRegistered();
    return igMetaObject_RegisterClass(
        true,
        &_Meta,
        Gap::Opt::igInterfaced::arkRegisterInternal,
        Gap::Opt::igInterfaced::getClassMeta,
        (igMetaObjectCallback)getClassMetaSafe,
        "igLockBase",
        sizeof(igLockBase),
        0,
        0,
        0,
        0
    );
}
}
}

