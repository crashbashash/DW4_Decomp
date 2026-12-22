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
    igMetaObject_RunStaticInit(arkRegisterInternal);
}

CallbackArray *igItemBase::arkRegisterInternal()
{
    BaseLibrary_MarkRegistered();
    return igMetaObject_RegisterClass(
        true,
        &_Meta,
        Gap::Opt::igBase::arkRegisterInternal,
        Gap::Opt::igBase::getClassMeta,
        (igMetaObjectCallback)getClassMetaSafe,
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

