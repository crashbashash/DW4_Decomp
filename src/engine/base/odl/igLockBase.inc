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
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igLockBase::arkRegisterInternal()
{
    BaseLibrary_MarkRegistered();
    return igArkRegister(
        true,
        &_Meta,
        igInterfaced::arkRegisterInternal,
        igInterfaced::getClassMeta,
        getClassMetaSafe,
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
