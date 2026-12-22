namespace Gap {
namespace Bec {

igMetaObject *beNDMWMdlPlayer2::_Meta;
igMetaField *beNDMWMdlPlayer2::k_padManager;

beNDMWMdlPlayer2 *beNDMWMdlPlayer2::_instantiateFromPool(igMemoryPoolView *pool)
{
    arkRegister();
    return (beNDMWMdlPlayer2 *)igMetaObject_CreateInstance(_Meta, pool);
}

igMetaObject *beNDMWMdlPlayer2::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject_Create(Memory_GetAllocatorBySelector(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *beNDMWMdlPlayer2::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beNDMWMdlPlayer2::retrieveVTablePointer()
{
    beNDMWMdlPlayer2 temporary;
    return *(void **)(((char *)&temporary) + g_objectSystem->vtableProbeOffset);
}

void beNDMWMdlPlayer2::arkRegister()
{
    igMetaObject_RunStaticInit(arkRegisterInternal);
}

CallbackArray *beNDMWMdlPlayer2::arkRegisterInternal()
{
    static igMetaObjectCallback regFunctions[] = { Gap::Bec::bePadManager::arkRegister, 0 };

    NdmwLibrary_MarkRegistered();
    return igMetaObject_RegisterClass(
        false,
        &_Meta,
        Gap::Bec::beModelCtrl::arkRegisterInternal,
        Gap::Bec::beModelCtrl::getClassMeta,
        (igMetaObjectCallback)getClassMetaSafe,
        "beNDMWMdlPlayer2",
        sizeof(beNDMWMdlPlayer2),
        (igMetaObjectGetVTableFunction)retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}
}
}

namespace Gap {
namespace Bec {

void beNDMWMdlPlayer2::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool };
    static const char *names[] = { "_padManager" };
    static igMetaField **enumStorage[] = { &k_padManager };
    static int offsets[] = { 44 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = igMetaObject_GetFieldCount(metaObject);

    igMetaObject_CreateFields(metaObject, instFuncs, 1);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 0);
        metaField->_metaObject = (int)Gap::Bec::bePadManager::getClassTypeLazy();
        metaField->_refCounted = 0;
    }
    igMetaObject_NameFields(metaObject, names, enumStorage, offsets, start);
}
}
}

