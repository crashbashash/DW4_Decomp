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
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beNDMWWindowSelect::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igBoolList::arkRegister, 0 };

    NdmwLibrary_MarkRegistered();
    return igArkRegister(
        true,
        &_Meta,
        beNDMWWindow::arkRegisterInternal,
        beNDMWWindow::getClassMeta,
        getClassMetaSafe,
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
    static FieldFactory instFuncs[] = { (FieldFactory)igStringMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igVec3fMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igBoolMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool };
    static const char *names[] = { "_infoName", "_selectMax", "_offsetPos", "_startPoint", "_isNoCancel", "_decideList" };
    static igMetaField **enumStorage[] = { &k_infoName, &k_selectMax, &k_offsetPos, &k_startPoint, &k_isNoCancel, &k_decideList };
    static int offsets[] = { 80, 84, 88, 100, 104, 108 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 6);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 5);
        metaField->_metaObject = igBoolList::getClassTypeLazy();
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}

