namespace Gap {
namespace Opt {

igMetaObject *igItemBase::_Meta;

igMetaObject *igItemBase::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void igItemBase::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igItemBase::arkRegisterInternal()
{
    BaseLibrary_MarkRegistered();
    return igArkRegister(
        true,
        &_Meta,
        igBase::arkRegisterInternal,
        igBase::getClassMeta,
        getClassMetaSafe,
        "igItemBase",
        sizeof(igItemBase),
        0,
        0,
        0,
        0
    );
}
}
}
