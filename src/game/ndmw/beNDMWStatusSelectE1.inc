namespace Gap {
namespace Bec {

igMetaObject *beNDMWStatusSelectE1::_Meta;

beNDMWStatusSelectE1 *beNDMWStatusSelectE1::_instantiateFromPool(igMemoryPoolView *pool)
{
    arkRegister();
    return (beNDMWStatusSelectE1 *)igMetaObject_CreateInstance(_Meta, pool);
}

igMetaObject *beNDMWStatusSelectE1::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beNDMWStatusSelectE1::retrieveVTablePointer()
{
    beNDMWStatusSelectE1 temporary;
    return *(void **)(((char *)&temporary) + g_objectSystem->vtableProbeOffset);
}

void beNDMWStatusSelectE1::arkRegister()
{
    igMetaObject_RunStaticInit(arkRegisterInternal);
}

CallbackArray *beNDMWStatusSelectE1::arkRegisterInternal()
{
    NdmwLibrary_MarkRegistered();
    return igMetaObject_RegisterClass(
        false,
        &_Meta,
        Gap::Bec::beNDMWWindowSelect::arkRegisterInternal,
        Gap::Bec::beNDMWWindowSelect::getClassMeta,
        (igMetaObjectCallback)getClassMetaSafe,
        "beNDMWStatusSelectE1",
        sizeof(beNDMWStatusSelectE1),
        (igMetaObjectGetVTableFunction)retrieveVTablePointer,
        0,
        0,
        0
    );
}
}
}

