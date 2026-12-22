namespace Gap {
namespace Bec {

igMetaObject *beNDMWStatusCtrlFolder::_Meta;
igMetaField *beNDMWStatusCtrlFolder::k_folderMenu;

beNDMWStatusCtrlFolder *beNDMWStatusCtrlFolder::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (beNDMWStatusCtrlFolder *)_Meta->createInstance(pool);
}

igMetaObject *beNDMWStatusCtrlFolder::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beNDMWStatusCtrlFolder::retrieveVTablePointer()
{
    beNDMWStatusCtrlFolder temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void beNDMWStatusCtrlFolder::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beNDMWStatusCtrlFolder::arkRegisterInternal()
{
    NdmwLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        beNDMWWindowCtrl::arkRegisterInternal,
        beNDMWWindowCtrl::getClassMeta,
        getClassMetaSafe,
        "beNDMWStatusCtrlFolder",
        sizeof(beNDMWStatusCtrlFolder),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        0
    );
}

void beNDMWStatusCtrlFolder::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igIntMetaField::_instantiateFromPool };
    static const char *names[] = { "_folderMenu" };
    static igMetaField **enumStorage[] = { &k_folderMenu };
    static int offsets[] = { 84 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 1);
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}

