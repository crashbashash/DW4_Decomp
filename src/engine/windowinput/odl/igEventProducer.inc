namespace Gap {
namespace Display {

igMetaObject *igEventProducer::_Meta;

igMetaObject *igEventProducer::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void igEventProducer::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igEventProducer::arkRegisterInternal()
{
    WindowInputLibrary_MarkRegistered();
    return igArkRegister(
        true,
        &_Meta,
        igObject::arkRegisterInternal,
        igObject::getClassMeta,
        getClassMetaSafe,
        "igEventProducer",
        sizeof(igEventProducer),
        0,
        0,
        0,
        0
    );
}
}
}

