namespace Gap {
namespace Bec {

igMetaObject *beLuaDataObjectist::_Meta;

igMetaObject *beLuaDataObjectist::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beLuaDataObjectist::retrieveVTablePointer()
{
    beLuaDataObjectist temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void beLuaDataObjectist::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beLuaDataObjectist::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { beLuaDataObject::arkRegister, 0 };

    BecLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igObjectList::arkRegisterInternal,
        igObjectList::getClassMeta,
        getClassMetaSafe,
        "beLuaDataObjectist",
        sizeof(beLuaDataObjectist),
        retrieveVTablePointer,
        0,
        0,
        regFunctions
    );
}
}
}

