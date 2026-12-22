namespace Gap {
namespace Core {

igMetaObject *igLibraryLoader::_Meta;

igMetaObject *igLibraryLoader::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *igLibraryLoader::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void igLibraryLoader::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igLibraryLoader::arkRegisterInternal()
{
    CoreLibrary_MarkRegistered();
    return igArkRegister(
        true,
        &_Meta,
        igObject::arkRegisterInternal,
        igObject::getClassMeta,
        getClassMetaSafe,
        "igLibraryLoader",
        sizeof(igLibraryLoader),
        0,
        0,
        0,
        0
    );
}
}
}

