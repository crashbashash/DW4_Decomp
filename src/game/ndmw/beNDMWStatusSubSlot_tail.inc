namespace Gap {
namespace Bec {

igMetaObject *beNDMWStatusSubSlot::_Meta;

void beNDMWStatusSubSlot::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beNDMWStatusSubSlot::arkRegisterInternal()
{
    NdmwLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        beNDMWStatusCtrlBaseEquip::arkRegisterInternal,
        beNDMWStatusCtrlBaseEquip::getClassMeta,
        getClassMetaSafe,
        "beNDMWStatusSubSlot",
        sizeof(beNDMWStatusSubSlot),
        retrieveVTablePointer,
        0,
        0,
        0
    );
}
}
}

