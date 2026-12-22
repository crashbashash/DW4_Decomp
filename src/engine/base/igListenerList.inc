namespace Gap {
namespace Opt {

igMetaObject *igListenerList::_Meta;

igMetaObject *igListenerList::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igListenerList::retrieveVTablePointer()
{
    igListenerList temporary;
    return *(void **)(((char *)&temporary) + g_objectSystem->vtableProbeOffset);
}

void igListenerList::arkRegister()
{
    igMetaObject_RunStaticInit(arkRegisterInternal);
}

CallbackArray *igListenerList::arkRegisterInternal()
{
    static igMetaObjectCallback regFunctions[] = { Gap::Opt::igListenerBase::arkRegister, 0 };

    BaseLibrary_MarkRegistered();
    return igMetaObject_RegisterClass(
        false,
        &_Meta,
        Gap::Core::igObjectList::arkRegisterInternal,
        Gap::Core::igObjectList::getClassMeta,
        (igMetaObjectCallback)getClassMetaSafe,
        "igListenerList",
        sizeof(igListenerList),
        (igMetaObjectGetVTableFunction)retrieveVTablePointer,
        0,
        0,
        regFunctions
    );
}
}
}

