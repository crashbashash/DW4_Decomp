namespace Gap {
namespace Bec {

igMetaObject *beFontImageList::_Meta;

igMetaObject *beFontImageList::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *beFontImageList::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beFontImageList::retrieveVTablePointer()
{
    beFontImageList temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void beFontImageList::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beFontImageList::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { beFontImage::arkRegister, 0 };

    BecLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igObjectList::arkRegisterInternal,
        igObjectList::getClassMeta,
        getClassMetaSafe,
        "beFontImageList",
        sizeof(beFontImageList),
        retrieveVTablePointer,
        0,
        0,
        regFunctions
    );
}
}
}

