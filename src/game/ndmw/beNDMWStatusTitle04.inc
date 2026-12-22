namespace Gap {
namespace Bec {

igMetaObject *beNDMWStatusTitle04::_Meta;

beNDMWStatusTitle04 *beNDMWStatusTitle04::_instantiateFromPool(igMemoryPoolView *pool)
{
    arkRegister();
    return (beNDMWStatusTitle04 *)igMetaObject_CreateInstance(_Meta, pool);
}

igMetaObject *beNDMWStatusTitle04::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beNDMWStatusTitle04::retrieveVTablePointer()
{
    beNDMWStatusTitle04 temporary;
    return *(void **)(((char *)&temporary) + g_objectSystem->vtableProbeOffset);
}

void beNDMWStatusTitle04::arkRegister()
{
    igMetaObject_RunStaticInit(arkRegisterInternal);
}

CallbackArray *beNDMWStatusTitle04::arkRegisterInternal()
{
    NdmwLibrary_MarkRegistered();
    return igMetaObject_RegisterClass(
        false,
        &_Meta,
        Gap::Bec::beNDMWWindowTitle::arkRegisterInternal,
        Gap::Bec::beNDMWWindowTitle::getClassMeta,
        (igMetaObjectCallback)getClassMetaSafe,
        "beNDMWStatusTitle04",
        sizeof(beNDMWStatusTitle04),
        (igMetaObjectGetVTableFunction)retrieveVTablePointer,
        0,
        0,
        0
    );
}
}
}

