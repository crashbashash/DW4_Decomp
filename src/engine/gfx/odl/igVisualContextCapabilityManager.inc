namespace Gap {
namespace Gfx {

igMetaObject *igVisualContextCapabilityManager::_Meta;
igMetaField *igVisualContextCapabilityManager::k_visualContext;
}
}

unsigned char g_GfxLibrary_registered;

void GfxLibrary_MarkRegistered(void) {
    if (g_GfxLibrary_registered == 0) {
        g_GfxLibrary_registered = 1;
        Gap::Gfx::igUserUCodeExt::arkRegister();
        Gap::Gfx::igScissorExt::arkRegister();
        Gap::Gfx::igPointSpriteExt::arkRegister();
        Gap::Gfx::igMultiTextureExt::arkRegister();
        Gap::Gfx::igLineWidthExt::arkRegister();
        Gap::Gfx::igDisableExt::arkRegister();
        Gap::Gfx::igDecalExt::arkRegister();
        Gap::Gfx::igBlendEquationExt::arkRegister();
    }
}

namespace Gap {
namespace Gfx {

igVisualContextCapabilityManager *igVisualContextCapabilityManager::_instantiateFromPool(igMemoryPoolView *pool) {
    arkRegister();
    return (igVisualContextCapabilityManager *)igMetaObject_CreateInstance(_Meta, pool);
}

igMetaObject *igVisualContextCapabilityManager::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igVisualContextCapabilityManager::retrieveVTablePointer()
{
    igVisualContextCapabilityManager temporary;
    return *(void **)(((char *)&temporary) + g_objectSystem->vtableProbeOffset);
}

void igVisualContextCapabilityManager::arkRegister()
{
    igMetaObject_RunStaticInit(arkRegisterInternal);
}

CallbackArray *igVisualContextCapabilityManager::arkRegisterInternal()
{
    static igMetaObjectCallback regFunctions[] = { Gap::Gfx::igVisualContext::arkRegister, 0 };

    GfxLibrary_MarkRegistered();
    return igMetaObject_RegisterClass(
        false,
        &_Meta,
        Gap::Gfx::igCapabilityManager::arkRegisterInternal,
        Gap::Gfx::igCapabilityManager::getClassMeta,
        (igMetaObjectCallback)getClassMetaSafe,
        "igVisualContextCapabilityManager",
        sizeof(igVisualContextCapabilityManager),
        (igMetaObjectGetVTableFunction)retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void igVisualContextCapabilityManager::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool };
    static const char *names[] = { "_visualContext" };
    static igMetaField **enumStorage[] = { &k_visualContext };
    static int offsets[] = { 8 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = igMetaObject_GetFieldCount(metaObject);

    igMetaObject_CreateFields(metaObject, instFuncs, 1);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 0);
        metaField->_metaObject = (int)Gap::Gfx::igVisualContext::getClassTypeLazy();
        metaField->_persistent = 0;
    }
    igMetaObject_NameFields(metaObject, names, enumStorage, offsets, start);
}
}
}
