namespace Gap {
namespace Bec {

igMetaObject *beNDMWWindowSelect::_Meta;
igMetaField *beNDMWWindowSelect::k_infoName;
igMetaField *beNDMWWindowSelect::k_selectMax;
igMetaField *beNDMWWindowSelect::k_offsetPos;
igMetaField *beNDMWWindowSelect::k_startPoint;
igMetaField *beNDMWWindowSelect::k_isNoCancel;
igMetaField *beNDMWWindowSelect::k_decideList;

igMetaObject *beNDMWWindowSelect::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void beNDMWWindowSelect::arkRegister()
{
    igMetaObject_RunStaticInit(arkRegisterInternal);
}

CallbackArray *beNDMWWindowSelect::arkRegisterInternal()
{
    static igMetaObjectCallback regFunctions[] = { Gap::Core::igBoolList::arkRegister, 0 };

    NdmwLibrary_MarkRegistered();
    return igMetaObject_RegisterClass(
        true,
        &_Meta,
        Gap::Bec::beNDMWWindow::arkRegisterInternal,
        Gap::Bec::beNDMWWindow::getClassMeta,
        (igMetaObjectCallback)getClassMetaSafe,
        "beNDMWWindowSelect",
        sizeof(beNDMWWindowSelect),
        0,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void beNDMWWindowSelect::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)Gap::Core::igStringMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igIntMetaField::_instantiateFromPool, (FieldFactory)Gap::Math::igVec3fMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igIntMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igBoolMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool };
    static const char *names[] = { "_infoName", "_selectMax", "_offsetPos", "_startPoint", "_isNoCancel", "_decideList" };
    static igMetaField **enumStorage[] = { &k_infoName, &k_selectMax, &k_offsetPos, &k_startPoint, &k_isNoCancel, &k_decideList };
    static int offsets[] = { 80, 84, 88, 100, 104, 108 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = igMetaObject_GetFieldCount(metaObject);

    igMetaObject_CreateFields(metaObject, instFuncs, 6);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 5);
        metaField->_metaObject = (int)Gap::Core::igBoolList::getClassTypeLazy();
    }
    igMetaObject_NameFields(metaObject, names, enumStorage, offsets, start);
}
}
}

