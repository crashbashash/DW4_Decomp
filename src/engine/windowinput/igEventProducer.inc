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
    igMetaObject_RunStaticInit(arkRegisterInternal);
}

CallbackArray *igEventProducer::arkRegisterInternal()
{
    WindowInputLibrary_MarkRegistered();
    return igMetaObject_RegisterClass(
        true,
        &_Meta,
        Gap::Core::igObject::arkRegisterInternal,
        Gap::Core::igObject::getClassMeta,
        (igMetaObjectCallback)getClassMetaSafe,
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

/* Retail's copy of igNonRefCountedObjectStack::getClassMeta, kept in this unit. */
igMetaObject *igNonRefCountedObjectStack_GetPublishedMetaObject(void) {
    return Gap::Utils::igNonRefCountedObjectStack::getClassMeta();
}

