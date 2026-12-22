namespace Gap {
namespace Bec {

igMetaObject *beNDMWMdlEnemyInfoWork::_Meta;

beNDMWMdlEnemyInfoWork *beNDMWMdlEnemyInfoWork::_instantiateFromPool(igMemoryPoolView *pool)
{
    arkRegister();
    return (beNDMWMdlEnemyInfoWork *)igMetaObject_CreateInstance(_Meta, pool);
}

igMetaObject *beNDMWMdlEnemyInfoWork::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beNDMWMdlEnemyInfoWork::retrieveVTablePointer()
{
    beNDMWMdlEnemyInfoWork temporary;
    return *(void **)(((char *)&temporary) + g_objectSystem->vtableProbeOffset);
}

void beNDMWMdlEnemyInfoWork::arkRegister()
{
    igMetaObject_RunStaticInit(arkRegisterInternal);
}

CallbackArray *beNDMWMdlEnemyInfoWork::arkRegisterInternal()
{
    NdmwLibrary_MarkRegistered();
    return igMetaObject_RegisterClass(
        false,
        &_Meta,
        Gap::Bec::beNDMWMdlPEBaseInfoWork::arkRegisterInternal,
        Gap::Bec::beNDMWMdlPEBaseInfoWork::getClassMeta,
        (igMetaObjectCallback)getClassMetaSafe,
        "beNDMWMdlEnemyInfoWork",
        sizeof(beNDMWMdlEnemyInfoWork),
        (igMetaObjectGetVTableFunction)retrieveVTablePointer,
        0,
        0,
        0
    );
}
}
}

