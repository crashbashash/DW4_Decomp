namespace Gap {
namespace Sg {

igMetaObject *igAnimationModifierList::_Meta;

igMetaObject *igAnimationModifierList::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *igAnimationModifierList::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igAnimationModifierList::retrieveVTablePointer()
{
    igAnimationModifierList temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igAnimationModifierList::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igAnimationModifierList::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igAnimationModifier::arkRegister, 0 };

    SceneGraphLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igObjectList::arkRegisterInternal,
        igObjectList::getClassMeta,
        getClassMetaSafe,
        "igAnimationModifierList",
        sizeof(igAnimationModifierList),
        retrieveVTablePointer,
        0,
        0,
        regFunctions
    );
}
}
}
