namespace Gap {
namespace Math {

igMetaObject *igVolumeList::_Meta;

igVolumeList *igVolumeList::_instantiateFromPool(igMemoryPoolView *pool)
{
    arkRegister();
    return (igVolumeList *)igMetaObject_CreateInstance(_Meta, pool);
}

igMetaObject *igVolumeList::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject_Create(Memory_GetAllocatorBySelector(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *igVolumeList::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igVolumeList::retrieveVTablePointer()
{
    igVolumeList temporary;
    return *(void **)(((char *)&temporary) + g_objectSystem->vtableProbeOffset);
}

void igVolumeList::arkRegister()
{
    igMetaObject_RunStaticInit(arkRegisterInternal);
}

CallbackArray *igVolumeList::arkRegisterInternal()
{
    static igMetaObjectCallback regFunctions[] = { Gap::Math::igVolume::arkRegister, 0 };

    MathsLibrary_MarkRegistered();
    return igMetaObject_RegisterClass(
        false,
        &_Meta,
        Gap::Core::igObjectList::arkRegisterInternal,
        Gap::Core::igObjectList::getClassMeta,
        (igMetaObjectCallback)getClassMetaSafe,
        "igVolumeList",
        sizeof(igVolumeList),
        (igMetaObjectGetVTableFunction)retrieveVTablePointer,
        0,
        0,
        regFunctions
    );
}
}
}

