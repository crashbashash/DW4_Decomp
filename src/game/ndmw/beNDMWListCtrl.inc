namespace Gap {
namespace Bec {

igMetaObject *beNDMWListCtrl::_Meta;
igMetaField *beNDMWListCtrl::k_nowPage;
igMetaField *beNDMWListCtrl::k_maxPage;
igMetaField *beNDMWListCtrl::k_cursor;

igMetaObject *beNDMWListCtrl::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void beNDMWListCtrl::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beNDMWListCtrl::arkRegisterInternal()
{
    NdmwLibrary_MarkRegistered();
    return igArkRegister(
        true,
        &_Meta,
        beNDMWWindowCtrl::arkRegisterInternal,
        beNDMWWindowCtrl::getClassMeta,
        getClassMetaSafe,
        "beNDMWListCtrl",
        sizeof(beNDMWListCtrl),
        0,
        &arkRegisterInitialize,
        0,
        0
    );
}

void beNDMWListCtrl::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool };
    static const char *names[] = { "_nowPage", "_maxPage", "_cursor" };
    static igMetaField **enumStorage[] = { &k_nowPage, &k_maxPage, &k_cursor };
    static int offsets[] = { 84, 88, 92 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 3);
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}

