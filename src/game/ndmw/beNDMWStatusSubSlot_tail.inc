namespace Gap {
namespace Bec {

igMetaObject *beNDMWStatusSubSlot::_Meta;

void beNDMWStatusSubSlot::arkRegister()
{
    igMetaObject_RunStaticInit(arkRegisterInternal);
}

CallbackArray *beNDMWStatusSubSlot::arkRegisterInternal()
{
    NdmwLibrary_MarkRegistered();
    return igMetaObject_RegisterClass(
        false,
        &_Meta,
        Gap::Bec::beNDMWStatusCtrlBaseEquip::arkRegisterInternal,
        Gap::Bec::beNDMWStatusCtrlBaseEquip::getClassMeta,
        (igMetaObjectCallback)getClassMetaSafe,
        "beNDMWStatusSubSlot",
        sizeof(beNDMWStatusSubSlot),
        (igMetaObjectGetVTableFunction)retrieveVTablePointer,
        0,
        0,
        0
    );
}
}
}

