namespace Gap {
namespace Opt {

igMetaObject *igIterator::_Meta;

igMetaObject *igIterator::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void igIterator::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igIterator::arkRegisterInternal()
{
    BaseLibrary_MarkRegistered();
    return igArkRegister(
        true,
        &_Meta,
        igObject::arkRegisterInternal,
        igObject::getClassMeta,
        getClassMetaSafe,
        "igIterator",
        sizeof(igIterator),
        0,
        0,
        0,
        0
    );
}
}
}
