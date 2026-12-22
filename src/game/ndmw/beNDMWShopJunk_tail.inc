namespace Gap {
namespace Bec {

igMetaObject *beNDMWShopJunk::_Meta;
igMetaField *beNDMWShopJunk::k_junkMenu;
igMetaField *beNDMWShopJunk::k_totalGift;
igMetaField *beNDMWShopJunk::k_junkItemList;

void beNDMWShopJunk::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beNDMWShopJunk::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { beNDMWItemBaseList::arkRegister, 0 };

    NdmwLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        beNDMWWindowCtrl::arkRegisterInternal,
        beNDMWWindowCtrl::getClassMeta,
        getClassMetaSafe,
        "beNDMWShopJunk",
        sizeof(beNDMWShopJunk),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}
}
}

