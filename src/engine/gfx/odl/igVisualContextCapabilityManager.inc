namespace Gap {
namespace Gfx {

igMetaObject *igVisualContextCapabilityManager::_Meta;
igMetaField *igVisualContextCapabilityManager::k_visualContext;
}
}

bool g_GfxLibrary_registered;

void GfxLibrary_MarkRegistered(void) {
    if (g_GfxLibrary_registered == 0) {
        g_GfxLibrary_registered = 1;
        igUserUCodeExt::arkRegister();
        igScissorExt::arkRegister();
        igPointSpriteExt::arkRegister();
        igMultiTextureExt::arkRegister();
        igLineWidthExt::arkRegister();
        igDisableExt::arkRegister();
        igDecalExt::arkRegister();
        igBlendEquationExt::arkRegister();
    }
}

namespace Gap {
namespace Gfx {

igVisualContextCapabilityManager *igVisualContextCapabilityManager::_instantiateFromPool(igMemoryPool *pool) {
    arkRegister();
    return (igVisualContextCapabilityManager *)_Meta->createInstance(pool);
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
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igVisualContextCapabilityManager::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igVisualContextCapabilityManager::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igVisualContext::arkRegister, 0 };

    GfxLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igCapabilityManager::arkRegisterInternal,
        igCapabilityManager::getClassMeta,
        getClassMetaSafe,
        "igVisualContextCapabilityManager",
        sizeof(igVisualContextCapabilityManager),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void igVisualContextCapabilityManager::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igObjectRefMetaField::_instantiateFromPool };
    static const char *names[] = { "_visualContext" };
    static igMetaField **enumStorage[] = { &k_visualContext };
    static int offsets[] = { 8 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 1);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 0);
        metaField->_metaObject = igVisualContext::getClassTypeLazy();
        metaField->_persistent = 0;
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}
