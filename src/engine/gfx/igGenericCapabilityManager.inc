namespace Gap {
namespace Gfx {

igMetaObject *igGenericCapabilityManager::_Meta;

igGenericCapabilityManager *igGenericCapabilityManager::_instantiateFromPool(igMemoryPoolView *pool)
{
    arkRegister();
    return (igGenericCapabilityManager *)igMetaObject_CreateInstance(_Meta, pool);
}

igMetaObject *igGenericCapabilityManager::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igGenericCapabilityManager::retrieveVTablePointer()
{
    igGenericCapabilityManager temporary;
    return *(void **)(((char *)&temporary) + g_objectSystem->vtableProbeOffset);
}

void igGenericCapabilityManager::arkRegister()
{
    igMetaObject_RunStaticInit(arkRegisterInternal);
}

CallbackArray *igGenericCapabilityManager::arkRegisterInternal()
{
    GfxLibrary_MarkRegistered();
    return igMetaObject_RegisterClass(
        false,
        &_Meta,
        Gap::Gfx::igCapabilityManager::arkRegisterInternal,
        Gap::Gfx::igCapabilityManager::getClassMeta,
        (igMetaObjectCallback)getClassMetaSafe,
        "igGenericCapabilityManager",
        sizeof(igGenericCapabilityManager),
        (igMetaObjectGetVTableFunction)retrieveVTablePointer,
        0,
        0,
        0
    );
}
}
}

