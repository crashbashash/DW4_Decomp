namespace Gap {
namespace Gfx {

igMetaObject *igExternalImageEntry::_Meta;

igMetaObject *igExternalImageEntry::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igExternalImageEntry::retrieveVTablePointer()
{
    igExternalImageEntry temporary;
    return *(void **)(((char *)&temporary) + g_objectSystem->vtableProbeOffset);
}

void igExternalImageEntry::arkRegister()
{
    igMetaObject_RunStaticInit(arkRegisterInternal);
}

CallbackArray *igExternalImageEntry::arkRegisterInternal()
{
    GfxLibrary_MarkRegistered();
    return igMetaObject_RegisterClass(
        false,
        &_Meta,
        Gap::Core::igExternalDirEntry::arkRegisterInternal,
        Gap::Core::igExternalDirEntry::getClassMeta,
        (igMetaObjectCallback)getClassMetaSafe,
        "igExternalImageEntry",
        sizeof(igExternalImageEntry),
        (igMetaObjectGetVTableFunction)retrieveVTablePointer,
        0,
        0,
        0
    );
}

igMetaObject *igDisableExt::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject_Create(Memory_GetAllocatorBySelector(kIGMemoryPoolHandleMetaData));
    return _Meta;
}
}
}

