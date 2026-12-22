namespace Gap {
namespace Bec {

igMetaObject *beSvFileFindApi::_Meta;

beSvFileFindApi *beSvFileFindApi::_instantiateFromPool(igMemoryPoolView *pool)
{
    arkRegister();
    return (beSvFileFindApi *)igMetaObject_CreateInstance(_Meta, pool);
}

igMetaObject *beSvFileFindApi::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beSvFileFindApi::retrieveVTablePointer()
{
    beSvFileFindApi temporary;
    return *(void **)(((char *)&temporary) + g_objectSystem->vtableProbeOffset);
}

void beSvFileFindApi::arkRegister()
{
    igMetaObject_RunStaticInit(arkRegisterInternal);
}

CallbackArray *beSvFileFindApi::arkRegisterInternal()
{
    BecLibrary_MarkRegistered();
    return igMetaObject_RegisterClass(
        false,
        &_Meta,
        Gap::Bec::beSaveApi::arkRegisterInternal,
        Gap::Bec::beSaveApi::getClassMeta,
        (igMetaObjectCallback)getClassMetaSafe,
        "beSvFileFindApi",
        sizeof(beSvFileFindApi),
        (igMetaObjectGetVTableFunction)retrieveVTablePointer,
        0,
        0,
        0
    );
}
}
}

