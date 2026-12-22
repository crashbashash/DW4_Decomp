namespace Gap {
namespace Bec {

igMetaObject *beSvFormatApi::_Meta;

beSvFormatApi *beSvFormatApi::_instantiateFromPool(igMemoryPoolView *pool)
{
    arkRegister();
    return (beSvFormatApi *)igMetaObject_CreateInstance(_Meta, pool);
}

igMetaObject *beSvFormatApi::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beSvFormatApi::retrieveVTablePointer()
{
    beSvFormatApi temporary;
    return *(void **)(((char *)&temporary) + g_objectSystem->vtableProbeOffset);
}

void beSvFormatApi::arkRegister()
{
    igMetaObject_RunStaticInit(arkRegisterInternal);
}

CallbackArray *beSvFormatApi::arkRegisterInternal()
{
    BecLibrary_MarkRegistered();
    return igMetaObject_RegisterClass(
        false,
        &_Meta,
        Gap::Bec::beSaveApi::arkRegisterInternal,
        Gap::Bec::beSaveApi::getClassMeta,
        (igMetaObjectCallback)getClassMetaSafe,
        "beSvFormatApi",
        sizeof(beSvFormatApi),
        (igMetaObjectGetVTableFunction)retrieveVTablePointer,
        0,
        0,
        0
    );
}
}
}

