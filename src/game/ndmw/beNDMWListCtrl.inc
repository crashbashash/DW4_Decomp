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
    igMetaObject_RunStaticInit(arkRegisterInternal);
}

CallbackArray *beNDMWListCtrl::arkRegisterInternal()
{
    NdmwLibrary_MarkRegistered();
    return igMetaObject_RegisterClass(
        true,
        &_Meta,
        Gap::Bec::beNDMWWindowCtrl::arkRegisterInternal,
        Gap::Bec::beNDMWWindowCtrl::getClassMeta,
        (igMetaObjectCallback)getClassMetaSafe,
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
    static FieldFactory instFuncs[] = { (FieldFactory)Gap::Core::igIntMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igIntMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igIntMetaField::_instantiateFromPool };
    static const char *names[] = { "_nowPage", "_maxPage", "_cursor" };
    static igMetaField **enumStorage[] = { &k_nowPage, &k_maxPage, &k_cursor };
    static int offsets[] = { 84, 88, 92 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = igMetaObject_GetFieldCount(metaObject);

    igMetaObject_CreateFields(metaObject, instFuncs, 3);
    igMetaObject_NameFields(metaObject, names, enumStorage, offsets, start);
}
}
}

