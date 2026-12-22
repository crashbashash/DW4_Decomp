namespace Gap {
namespace Sg {

igMetaObject *igOverrideAttrSet::_Meta;

igMetaObject *igOverrideAttrSet::getClassTypeLazy() {
    if (_Meta == 0) {
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    }
    return _Meta;
}

igMetaObject *igOverrideAttrSet::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igOverrideAttrSet::retrieveVTablePointer()
{
    igOverrideAttrSet temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igOverrideAttrSet::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igOverrideAttrSet::arkRegisterInternal()
{
    SceneGraphLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igAttrSet::arkRegisterInternal,
        igAttrSet::getClassMeta,
        getClassMetaSafe,
        "igOverrideAttrSet",
        sizeof(igOverrideAttrSet),
        retrieveVTablePointer,
        0,
        0,
        0
    );
}
}
}

