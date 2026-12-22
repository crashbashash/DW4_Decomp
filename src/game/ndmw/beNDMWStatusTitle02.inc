namespace Gap {
namespace Bec {

igMetaObject *beNDMWStatusTitle02::_Meta;

beNDMWStatusTitle02 *beNDMWStatusTitle02::_instantiateFromPool(igMemoryPoolView *pool)
{
    arkRegister();
    return (beNDMWStatusTitle02 *)igMetaObject_CreateInstance(_Meta, pool);
}

igMetaObject *beNDMWStatusTitle02::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beNDMWStatusTitle02::retrieveVTablePointer()
{
    beNDMWStatusTitle02 temporary;
    return *(void **)(((char *)&temporary) + g_objectSystem->vtableProbeOffset);
}

void beNDMWStatusTitle02::arkRegister()
{
    igMetaObject_RunStaticInit(arkRegisterInternal);
}

CallbackArray *beNDMWStatusTitle02::arkRegisterInternal()
{
    NdmwLibrary_MarkRegistered();
    return igMetaObject_RegisterClass(
        false,
        &_Meta,
        Gap::Bec::beNDMWWindowTitle::arkRegisterInternal,
        Gap::Bec::beNDMWWindowTitle::getClassMeta,
        (igMetaObjectCallback)getClassMetaSafe,
        "beNDMWStatusTitle02",
        sizeof(beNDMWStatusTitle02),
        (igMetaObjectGetVTableFunction)retrieveVTablePointer,
        0,
        0,
        0
    );
}
}
}

