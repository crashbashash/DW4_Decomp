namespace Gap {
namespace Audio {

igMetaObject *igPsx2AudioSourceList::_Meta;

igPsx2AudioSourceList *igPsx2AudioSourceList::_instantiateFromPool(igMemoryPoolView *pool)
{
    arkRegister();
    return (Gap::Audio::igPsx2AudioSourceList *)igMetaObject_CreateInstance(_Meta, pool);
}

igMetaObject *igPsx2AudioSourceList::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igPsx2AudioSourceList::retrieveVTablePointer()
{
    igPsx2AudioSourceList temporary;
    return *(void **)(((char *)&temporary) + g_objectSystem->vtableProbeOffset);
}

void igPsx2AudioSourceList::arkRegister()
{
    igMetaObject_RunStaticInit(arkRegisterInternal);
}

CallbackArray *igPsx2AudioSourceList::arkRegisterInternal()
{
    AudioLibrary_MarkRegistered();
    return igMetaObject_RegisterClass(
        false,
        &_Meta,
        Gap::Core::igDataList::arkRegisterInternal,
        Gap::Core::igDataList::getClassMeta,
        (igMetaObjectCallback)getClassMetaSafe,
        "igPsx2AudioSourceList",
        sizeof(igPsx2AudioSourceList),
        (igMetaObjectGetVTableFunction)retrieveVTablePointer,
        0,
        0,
        0
    );
}
}
}

