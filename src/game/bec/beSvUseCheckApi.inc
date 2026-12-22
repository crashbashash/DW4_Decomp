namespace Gap {
namespace Bec {

igMetaObject *beSvUseCheckApi::_Meta;

beSvUseCheckApi *beSvUseCheckApi::_instantiateFromPool(igMemoryPoolView *pool)
{
    arkRegister();
    return (beSvUseCheckApi *)igMetaObject_CreateInstance(_Meta, pool);
}

igMetaObject *beSvUseCheckApi::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beSvUseCheckApi::retrieveVTablePointer()
{
    beSvUseCheckApi temporary;
    return *(void **)(((char *)&temporary) + g_objectSystem->vtableProbeOffset);
}

void beSvUseCheckApi::arkRegister()
{
    igMetaObject_RunStaticInit(arkRegisterInternal);
}

CallbackArray *beSvUseCheckApi::arkRegisterInternal()
{
    BecLibrary_MarkRegistered();
    return igMetaObject_RegisterClass(
        false,
        &_Meta,
        Gap::Bec::beSaveApi::arkRegisterInternal,
        Gap::Bec::beSaveApi::getClassMeta,
        (igMetaObjectCallback)getClassMetaSafe,
        "beSvUseCheckApi",
        sizeof(beSvUseCheckApi),
        (igMetaObjectGetVTableFunction)retrieveVTablePointer,
        0,
        0,
        0
    );
}
}
}

