namespace Gap {
namespace Sg {

igMetaObject *igAnimationTrackList::_Meta;

igMetaObject *igAnimationTrackList::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *igAnimationTrackList::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igAnimationTrackList::retrieveVTablePointer()
{
    igAnimationTrackList temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igAnimationTrackList::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igAnimationTrackList::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igAnimationTrack::arkRegister, 0 };

    SceneGraphLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igObjectList::arkRegisterInternal,
        igObjectList::getClassMeta,
        getClassMetaSafe,
        "igAnimationTrackList",
        sizeof(igAnimationTrackList),
        retrieveVTablePointer,
        0,
        0,
        regFunctions
    );
}
}
}
