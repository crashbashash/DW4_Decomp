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
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igContextExt::arkRegisterInternal()
{
    CoreLibrary_MarkRegistered();
    return igArkRegister(
        true,
        &_Meta,
        igContext::arkRegisterInternal,
        igContext::getClassMeta,
        getClassMetaSafe,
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

