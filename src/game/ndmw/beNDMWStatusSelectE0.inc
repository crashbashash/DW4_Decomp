namespace Gap {
namespace Bec {

igMetaObject *beNDMWStatusSelectE0::_Meta;

beNDMWStatusSelectE0 *beNDMWStatusSelectE0::_instantiateFromPool(igMemoryPoolView *pool)
{
    arkRegister();
    return (beNDMWStatusSelectE0 *)igMetaObject_CreateInstance(_Meta, pool);
}

igMetaObject *beNDMWStatusSelectE0::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beNDMWStatusSelectE0::retrieveVTablePointer()
{
    beNDMWStatusSelectE0 temporary;
    return *(void **)(((char *)&temporary) + g_objectSystem->vtableProbeOffset);
}

void beNDMWStatusSelectE0::arkRegister()
{
    igMetaObject_RunStaticInit(arkRegisterInternal);
}

CallbackArray *beNDMWStatusSelectE0::arkRegisterInternal()
{
    NdmwLibrary_MarkRegistered();
    return igMetaObject_RegisterClass(
        false,
        &_Meta,
        Gap::Bec::beNDMWWindowSelect::arkRegisterInternal,
        Gap::Bec::beNDMWWindowSelect::getClassMeta,
        (igMetaObjectCallback)getClassMetaSafe,
        "beNDMWStatusSelectE0",
        sizeof(beNDMWStatusSelectE0),
        (igMetaObjectGetVTableFunction)retrieveVTablePointer,
        0,
        0,
        0
    );
}
}
}

