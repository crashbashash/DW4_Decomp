namespace Gap {
namespace Bec {

igMetaObject *beNDMWStatusSelect00::_Meta;

beNDMWStatusSelect00 *beNDMWStatusSelect00::_instantiateFromPool(igMemoryPoolView *pool)
{
    arkRegister();
    return (beNDMWStatusSelect00 *)igMetaObject_CreateInstance(_Meta, pool);
}

igMetaObject *beNDMWStatusSelect00::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beNDMWStatusSelect00::retrieveVTablePointer()
{
    beNDMWStatusSelect00 temporary;
    return *(void **)(((char *)&temporary) + g_objectSystem->vtableProbeOffset);
}

void beNDMWStatusSelect00::arkRegister()
{
    igMetaObject_RunStaticInit(arkRegisterInternal);
}

CallbackArray *beNDMWStatusSelect00::arkRegisterInternal()
{
    NdmwLibrary_MarkRegistered();
    return igMetaObject_RegisterClass(
        false,
        &_Meta,
        Gap::Bec::beNDMWWindowSelect::arkRegisterInternal,
        Gap::Bec::beNDMWWindowSelect::getClassMeta,
        (igMetaObjectCallback)getClassMetaSafe,
        "beNDMWStatusSelect00",
        sizeof(beNDMWStatusSelect00),
        (igMetaObjectGetVTableFunction)retrieveVTablePointer,
        0,
        0,
        0
    );
}
}
}

