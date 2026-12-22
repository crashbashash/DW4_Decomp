namespace Gap {
namespace Bec {

igMetaObject *beNDMWShopJunk::_Meta;
igMetaField *beNDMWShopJunk::k_junkMenu;
igMetaField *beNDMWShopJunk::k_totalGift;
igMetaField *beNDMWShopJunk::k_junkItemList;

void beNDMWShopJunk::arkRegister()
{
    igMetaObject_RunStaticInit(arkRegisterInternal);
}

CallbackArray *beNDMWShopJunk::arkRegisterInternal()
{
    static igMetaObjectCallback regFunctions[] = { Gap::Bec::beNDMWItemBaseList::arkRegister, 0 };

    NdmwLibrary_MarkRegistered();
    return igMetaObject_RegisterClass(
        false,
        &_Meta,
        Gap::Bec::beNDMWWindowCtrl::arkRegisterInternal,
        Gap::Bec::beNDMWWindowCtrl::getClassMeta,
        (igMetaObjectCallback)getClassMetaSafe,
        "beNDMWShopJunk",
        sizeof(beNDMWShopJunk),
        (igMetaObjectGetVTableFunction)retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}
}
}

