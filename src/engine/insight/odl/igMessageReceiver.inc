namespace Gap {
namespace Insight {

igMetaObject *igMessageReceiver::_Meta;

igMetaObject *igMessageReceiver::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void igMessageReceiver::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igMessageReceiver::arkRegisterInternal()
{
    InsightLibrary_MarkRegistered();
    return igArkRegister(
        true,
        &_Meta,
        igObject::arkRegisterInternal,
        igObject::getClassMeta,
        getClassMetaSafe,
        "igMessageReceiver",
        sizeof(igMessageReceiver),
        0,
        0,
        0,
        0
    );
}
}
}
