namespace Gap {
namespace Insight {

igMetaObject *igInsightPlugin::_Meta;

igMetaObject *igInsightPlugin::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void igInsightPlugin::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igInsightPlugin::arkRegisterInternal()
{
    InsightLibrary_MarkRegistered();
    return igArkRegister(
        true,
        &_Meta,
        igObject::arkRegisterInternal,
        igObject::getClassMeta,
        getClassMetaSafe,
        "igInsightPlugin",
        sizeof(igInsightPlugin),
        0,
        0,
        0,
        0
    );
}
}
}
