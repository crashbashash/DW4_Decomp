namespace Gap {
namespace Bec {

igMetaObject *beNDMWStatusTitle00::_Meta;

beNDMWStatusTitle00 *beNDMWStatusTitle00::_instantiateFromPool(igMemoryPoolView *pool)
{
    arkRegister();
    return (beNDMWStatusTitle00 *)igMetaObject_CreateInstance(_Meta, pool);
}

igMetaObject *beNDMWStatusTitle00::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beNDMWStatusTitle00::retrieveVTablePointer()
{
    beNDMWStatusTitle00 temporary;
    return *(void **)(((char *)&temporary) + g_objectSystem->vtableProbeOffset);
}

void beNDMWStatusTitle00::arkRegister()
{
    igMetaObject_RunStaticInit(arkRegisterInternal);
}

CallbackArray *beNDMWStatusTitle00::arkRegisterInternal()
{
    NdmwLibrary_MarkRegistered();
    return igMetaObject_RegisterClass(
        false,
        &_Meta,
        Gap::Bec::beNDMWWindowTitle::arkRegisterInternal,
        Gap::Bec::beNDMWWindowTitle::getClassMeta,
        (igMetaObjectCallback)getClassMetaSafe,
        "beNDMWStatusTitle00",
        sizeof(beNDMWStatusTitle00),
        (igMetaObjectGetVTableFunction)retrieveVTablePointer,
        0,
        0,
        0
    );
}
}
}

